#!/bin/sh
# Build a standalone GUI executable (macOS / Linux).
# Requires:  pip install pyinstaller
set -e
cd "$(dirname "$0")"
python3 -m PyInstaller --clean -y gillespie.spec
echo
echo "Executable written to dist/GillespieSim (macOS: dist/GillespieSim.app style bundle folder)"
