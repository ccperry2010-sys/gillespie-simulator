@echo off
REM Check what is missing on this Windows machine.
cd /d "%~dp0"
echo === GillespieSim Windows setup check ===
echo.

echo [1/4] Looking for Python...
where py >nul 2>&1
if not errorlevel 1 (
    echo   FOUND: py launcher
    py --version
    set PYTHON=py
    goto :pip
)
where python >nul 2>&1
if not errorlevel 1 (
    echo   FOUND: python
    python --version
    set PYTHON=python
    goto :pip
)
echo   *** NOT FOUND ***
echo   Python is not installed or not on PATH.
echo   Fix: install from https://www.python.org/downloads/
echo   and CHECK "Add python.exe to PATH" in the installer.
echo.
pause
exit /b 1

:pip
echo.
echo [2/4] Checking pip...
%PYTHON% -m pip --version >nul 2>&1
if errorlevel 1 (
    echo   *** pip not available - reinstall Python with pip enabled ***
    pause
    exit /b 1
) else (
    echo   FOUND
)

echo.
echo [3/4] Checking PyInstaller (needed only to build the .exe files)...
%PYTHON% -m PyInstaller --version >nul 2>&1
if errorlevel 1 (
    echo   NOT FOUND - to build the executables run:
    echo       %PYTHON% -m pip install pyinstaller
) else (
    echo   FOUND
)

echo.
echo [4/4] Checking matplotlib (optional, nicer plots)...
%PYTHON% -c "import matplotlib" >nul 2>&1
if errorlevel 1 (
    echo   not installed - optional. To add it run:
    echo       %PYTHON% -m pip install matplotlib
) else (
    echo   FOUND
)

echo.
echo Setup check finished.
pause
