@echo off
REM Build the Reaction Builder standalone executable (Windows).
REM Requires:  pip install pyinstaller
REM Does NOT touch dist\GillespieSim.exe.
cd /d "%~dp0"
python -m PyInstaller --clean -y gillespie_builder.spec
echo.
echo Executable written to dist\ReactionBuilder.exe
pause
