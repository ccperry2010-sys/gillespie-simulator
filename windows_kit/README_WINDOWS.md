# Gillespie / Next Reaction Simulator - Windows 11 build kit

This folder contains everything needed to create the two Windows
executables on a Windows 11 machine:

* `GillespieSim.exe`  - main GUI: pick an input file in the original
  `testdata.txt` format and run Gillespie / next-reaction simulations
  with averaged (mean +/- sigma) output and error-bar plots
* `ReactionBuilder.exe` - second GUI: type in *any* reaction sequence
  (species, reactions, rates) and simulate it the same way

PyInstaller cannot cross-compile, so the `.exe` files must be built ON
Windows. This kit makes that a copy-paste job.

## 1. Install Python (one time)

1. Download Python 3.10 or newer from https://www.python.org/downloads/
2. Run the installer and **check "Add python.exe to PATH"** on the
   first screen.
3. Verify: open *Terminal* (PowerShell) and type `python --version`.

## 2. Optional but recommended: matplotlib

The GUIs work without it (built-in canvas plotter), but matplotlib
gives nicer plots with a zoom toolbar:

```
pip install matplotlib pyinstaller
```

(`pyinstaller` is only needed for step 4.)

## 3. Run straight from source (no build needed)

Double-click:

* `run_gui.bat`       -> main simulator GUI
* `run_builder.bat`   -> reaction builder GUI

(You can also run the included `test_gillespie.py` to verify
everything:  `python test_gillespie.py`  should print
`ALL TESTS PASSED`.)

## 4. Build the Windows executables

Double-click:

* `build_exe.bat`           -> `dist\GillespieSim.exe`
* `build_builder_exe.bat`   -> `dist\ReactionBuilder.exe`

Each build takes a few minutes and needs internet-free local tools
only. The two specs are independent: rebuilding one never touches the
other executable.

The resulting `dist\GillespieSim.exe` / `dist\ReactionBuilder.exe` are
single-file apps - copy them anywhere; no Python install is needed on
the target machine.

## Notes

* Windows SmartScreen may warn about unsigned executables the first
  time; choose "More info" -> "Run anyway".
* Fractional stoichiometric coefficients (e.g. `0.5 A -> B`) are
  supported, exactly as in the macOS build.
* The species list can be edited in both GUIs (add / update / remove;
  removing a species also removes the reactions that use it).
