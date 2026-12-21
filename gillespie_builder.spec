# -*- mode: python ; coding: utf-8 -*-
# PyInstaller spec for the Reaction Builder GUI (second executable).
#
# Build with:
#     pyinstaller gillespie_builder.spec
# (or run ./build_builder_exe.sh / build_builder_exe.bat)
#
# NOTE: this spec is independent of gillespie.spec, so rebuilding the
# Reaction Builder never touches dist/GillespieSim and vice versa.

a = Analysis(
    ['build_reactions.py'],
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
    cipher=None,
    noarchive=False,
)
pyz = PYZ(a.pure, a.zipped_data, cipher=None)

exe = EXE(
    pyz,
    a.scripts,
    a.binaries,
    a.zipfiles,
    a.datas,
    [],
    name='ReactionBuilder',
    debug=False,
    bootloader_ignore_signals=False,
    strip=False,
    upx=True,
    console=False,          # windowed GUI app
    icon=None,
)
