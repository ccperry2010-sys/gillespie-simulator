@echo off
REM Run the Reaction Builder GUI straight from source.
REM Tries the "py" launcher first (standard on Windows), then "python".
cd /d "%~dp0"
where py >nul 2>&1
if not errorlevel 1 (
    py build_reactions.py
) else (
    python build_reactions.py
)
if errorlevel 1 (
    echo.
    echo Failed to start. Run check_setup.bat for details.
    pause
)
