@echo off
REM Build the standalone ReactionBuilder.exe (Windows).
REM Tries the "py" launcher first, then "python".
REM Does NOT touch dist\GillespieSim.exe.
cd /d "%~dp0"
where py >nul 2>&1
if not errorlevel 1 (
    set PYTHON=py
) else (
    set PYTHON=python
)
%PYTHON% -m PyInstaller --clean -y gillespie_builder.spec
if errorlevel 1 (
    echo.
    echo Build FAILED. Most likely PyInstaller is missing - run:
    echo     %PYTHON% -m pip install pyinstaller
    echo (or run check_setup.bat for details)
    pause
    exit /b 1
)
echo.
echo Executable written to dist\ReactionBuilder.exe
pause
