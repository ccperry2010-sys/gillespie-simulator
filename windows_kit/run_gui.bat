@echo off
REM Run the Gillespie / Next Reaction simulator GUI straight from source.
REM Tries the "py" launcher first (standard on Windows), then "python".
cd /d "%~dp0"
where py >nul 2>&1
if not errorlevel 1 (
    py run_gillespie.py
) else (
    python run_gillespie.py
)
if errorlevel 1 (
    echo.
    echo Failed to start. Run check_setup.bat for details.
    pause
)
