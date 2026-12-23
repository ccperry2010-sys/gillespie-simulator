# v1.0.1 — Lac operon example added

Updates the browser, source and Windows packages with a new built-in lac operon reaction network.

## What's new

* **Lac operon example** (`lac_operon.txt`, also selectable in the browser app's *Input file* tab): 78 reactions, 68 species, including LacI repressor / allolactose inducer regulation of the operator `Op`, translation of `LacZ`, `LacY`, `LacA`, lactose uptake/metabolism, and a **55-step consecutive transcription elongation chain**
  `DNA + Op -> T1 + Op`, `T1 -> T2 -> ... -> T55 -> T56`, `T56 -> DNA + mRNA`.
* Suggested settings: `t_max = 100`, output step `0.25`, 5–20 cycles.
* Updated in-app Help, README and GitHub wiki documentation.

## Downloads

| Asset | Use |
|-------|-----|
| `gillespie-web-v1.0.1.zip` | Pure-browser application — unzip and open `index.html`. No Python, server or installation required; includes the built-in Help documentation and all four examples. |
| `gillespie-windows-v1.0.1.zip` | Windows 11 executables `GillespieSim.exe` and `ReactionBuilder.exe` (no Python needed), README, `testdata.txt` and `lac_operon.txt`. |
| `gillespie-source-v1.0.1.zip` | Python source, browser source, docs, build scripts and example input files. |
| `SHA256SUMS.txt` | SHA-256 checksums for the three archives. |

The Windows executables are unchanged from v1.0.0; this release repackages them with the lac operon example input file for convenience.

## Earlier release

See [v1.0.0](https://github.com/ccperry2010-sys/gillespie-simulator/releases/tag/v1.0.0) for the original release notes. Theory and algorithm documentation are in the [wiki](https://github.com/ccperry2010-sys/gillespie-simulator/wiki).
