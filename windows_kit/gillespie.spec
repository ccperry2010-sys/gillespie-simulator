# -*- mode: python ; coding: utf-8 -*-
# PyInstaller spec for the Gillespie / Next Reaction simulator GUI.
#
# Build the standalone executable with:
#     pyinstaller gillespie.spec
# (or simply run ./build_exe.sh / build_exe.bat)

import sys

block_cipher = None

a = Analysis(
    ['run_gillespie.py'],
    pathex=['.'],
    binaries=[],
    datas=[],
    hiddenimports=[],
    hookspath=[],
    runtime_hooks=[],
    excludes=[
        # trim the bundle: no test/IPython machinery is needed
        'tkinter.test', 'test', 'unittest', 'pydoc_data',
        'IPython', 'pytest', 'setuptools', 'pip',
        # GUI toolkits other than Tk are not needed
        'PyQt5', 'PyQt6', 'PySide2', 'PySide6', 'gtk', 'wx',
        'matplotlib.backends.backend_qt5agg',
        'matplotlib.backends.backend_gtk3agg',
        'matplotlib.backends.backend_wxagg',
        'matplotlib.backends.backend_webagg',
        # heavy test/data subpackages
        'matplotlib.tests', 'matplotlib.testing',
        'numpy.f2py', 'numpy.distutils', 'numpy.tests',
        'scipy', 'pandas', 'PIL',
    ],
    win_no_prefer_redirects=False,
    win_private_assemblies=False,
    cipher=block_cipher,
    noarchive=False,
)
pyz = PYZ(a.pure, a.zipped_data, cipher=block_cipher)

exe = EXE(
    pyz,
    a.scripts,
    a.binaries,
    a.zipfiles,
    a.datas,
    [],
    name='GillespieSim',
    debug=False,
    bootloader_ignore_signals=False,
    strip=False,
    upx=True,
    console=False,          # windowed GUI app
    icon=None,
)
