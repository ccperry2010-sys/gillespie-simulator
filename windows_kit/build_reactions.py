#!/usr/bin/env python3
"""Entry point for the Reaction Builder GUI.

Lets the user type in any reaction sequence (species, initial counts,
rates, reaction strings) and simulates it - no hand-written input
file needed (one is generated automatically for reproducibility).

* ``python3 build_reactions.py``  -> start the builder GUI

This file is the PyInstaller target for the standalone executable
(see gillespie_builder.spec / build_builder_exe.sh).
"""

import sys

from gillespie.builder import run_builder

if __name__ == "__main__":
    sys.exit(run_builder())
