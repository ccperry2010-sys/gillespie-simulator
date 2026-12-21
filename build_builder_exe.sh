#!/bin/sh
# Build the Reaction Builder standalone executable (macOS / Linux).
# Requires:  pip install pyinstaller
# Does NOT touch dist/GillespieSim.
set -e
cd "$(dirname "$0")"
python3 -m PyInstaller --clean -y gillespie_builder.spec
echo
echo "Executable written to dist/ReactionBuilder"
