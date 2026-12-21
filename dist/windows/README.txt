Gillespie / Next Reaction Simulator - Windows 11 executables
============================================================

GillespieSim.exe    - main GUI: pick an input file (testdata.txt format),
                      run Gillespie direct / Gibson-Bruck next reaction
                      simulations, averaged (mean +/- sigma) output and
                      error-bar plots
ReactionBuilder.exe - second GUI: type in any reaction sequence
                      (species, reactions, rates) and simulate it

Usage: double-click either .exe on Windows 11 (no Python needed).
Windows SmartScreen may ask "More info" -> "Run anyway" the first time.

Features: fractional coefficients (e.g. 0.5 A -> B), editable species
list (add / update / remove with reaction cascade), Browse buttons for
input/output paths, averaged files (<output>_avg.txt), CLI mode:
  GillespieSim.exe run input.txt output.txt --cycles 100 --average
