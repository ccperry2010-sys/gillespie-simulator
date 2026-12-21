#!/usr/bin/env python3
"""Entry point for the Gillespie / Next Reaction simulator.

* ``python run_gillespie.py``                     -> start the GUI
* ``python run_gillespie.py run in.txt out.txt``  -> command line run
* ``python run_gillespie.py average r.txt a.txt`` -> average results

This file is also the PyInstaller target for building a standalone
executable (see README.md).
"""

import sys

from gillespie.cli import main

if __name__ == "__main__":
    sys.exit(main())
