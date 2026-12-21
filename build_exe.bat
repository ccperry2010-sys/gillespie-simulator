@echo off
REM Build a standalone GUI executable (Windows).
REM Requires:  pip install pyinstaller
cd /d "%~dp0"
python -m PyInstaller --clean -y gillespie.spec
echo.
echo Executable written to dist\GillespieSim.exe
pause
