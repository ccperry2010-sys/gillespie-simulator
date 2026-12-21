# v1.0.0 — Browser and Windows editions

First public release of the Gillespie / Next Reaction simulator.

## Downloads

| Asset | Use |
|-------|-----|
| `gillespie-web-v1.0.0.zip` | Pure-browser application — unzip and open `index.html`. No Python, server or installation required. Includes the built-in Help documentation. |
| `gillespie-windows-v1.0.0.zip` | Windows 11 executables `GillespieSim.exe` and `ReactionBuilder.exe` (no Python needed), plus a short README and an example input file. |
| `gillespie-source-v1.0.0.zip` | Python source, browser source, docs and build scripts. |
| `SHA256SUMS.txt` | SHA-256 checksums for the three archives. |

## Features

* Gillespie direct method and Gibson–Bruck next reaction method
* Original `testdata.txt` input format, fractional stoichiometry, second-order
  mass action, Arrhenius rates and temperature ramps
* Monte-Carlo cycles with seeded, reproducible results
* Mean ± sigma averaging with error-bar plots
* Interactive browser UI with an input-file editor, reaction builder, SVG
  plots, data table, log and TSV downloads
* Windows GUIs: main simulator and interactive reaction builder

The JavaScript port uses a Python-compatible seeded random generator, so the
browser edition produces byte-identical output to the Python program for the
same input, method, seed and output step.

See the repository README and `gillespie_web/docs/` for full documentation.
