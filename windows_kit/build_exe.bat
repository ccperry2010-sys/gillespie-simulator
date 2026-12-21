@echo off
REM Build the standalone GillespieSim.exe (Windows).
REM Tries the "py" launcher first, then "python".
cd /d "%~dp0"
where py >nul 2>&1
if not errorlevel 1 (
    set PYTHON=py
) else (
    set PYTHON=python
)
%PYTHON% -m PyInstaller --clean -y gillespie.spec
if errorlevel 1 (
    echo.
    echo Build FAILED. Most likely PyInstaller is missing - run:
    echo     %PYTHON% -m pip install pyinstaller
    echo (or run check_setup.bat for details)
    pause
    exit /b 1
)
echo.
echo Executable written to dist\GillespieSim.exe
pause
