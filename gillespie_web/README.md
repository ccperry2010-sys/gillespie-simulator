# Gillespie / Next Reaction Simulator — browser edition

A **pure browser** version of the Gillespie simulator in the parent folder.
It runs by opening `index.html` — no Python, no server, no build step, no
third-party libraries or network access.

> The original project files were **not modified**. This is a separate folder.

## Run it

Double-click `index.html`, or open it in any modern browser (Chrome, Edge,
Firefox, Safari). Everything happens locally in the page.

## What it does

The full functionality of the Python program, ported to JavaScript:

* **Gillespie direct method** and **Gibson–Bruck next reaction method**
  (dependency graph + priority queue), including fractional stoichiometry,
  second-order mass action, Arrhenius rates (`v_constant`) and linear
  temperature ramps (`temp_parm`).
* Monte-Carlo **cycles** with a configurable seed, output step override and
  progress/cancel controls (the simulation runs asynchronously so the UI
  stays responsive).
* **Averaged results**: mean and population standard deviation of every
  species, with mean ± σ error bars on the plot.
* Two input modes:
  * paste the original `testdata.txt` format, or open a `.txt` file from disk;
  * an interactive **reaction builder** (species table, reaction lines, rate
    constants, t_max / step / cycles / seed), with a live preview of the
    generated input file and cascade removal of reactions when a species is
    removed.
* Four built-in examples in the **Input file** tab: decay chain
  (`A→B→C→D`), birth–death source/sink, second-order dimerization, and a
  **lac operon** model (`lac_operon.txt`, 78 reactions, 68 species) featuring
  LacI/inducer/operator regulation and a **55-step consecutive transcription
  elongation chain** `T1 → T2 → … → T56` before mRNA release.
* Interactive SVG plot: legend toggles, hover tooltip, and view modes
  *Auto (mean ± σ)*, *Mean ± σ*, *All cycles* and *Single cycle*.
* Results table, run statistics/log, and downloads of raw results, averaged
  results and the generated input file in the original tab-separated format.

## Why results match the Python program

`js/rng.js` is a faithful port of CPython's `random.Random` (MT19937),
including its 32-bit word seeding and 53-bit float conversion. The parser,
reaction model, propensity functions, simulation loops, output formatting and
averaging are all direct ports of the modules in `../gillespie/`.

For example, the decay-chain input with 10 cycles, seed 0, direct method and
step 0.05 produces byte-identical TSV output in both implementations. Both
algorithms, fractional coefficients, Arrhenius rates, temperature ramps and
averaging were cross-checked against the Python version.

## Files

| file | purpose |
|------|---------|
| `index.html` | single-page application |
| `css/styles.css` | layout and styling |
| `js/rng.js` | Python-compatible seeded MT19937 |
| `js/model.js` | reactions, propensities, dependency graph, parser helpers |
| `js/parser.js` | input-file parser (same format as `testdata.txt`) |
| `js/ssa.js` | direct method, next reaction method, async driver |
| `js/average.js` | multi-cycle mean/σ and TSV export |
| `js/chart.js` | dependency-free SVG plotting |
| `js/app.js` | UI wiring and examples |

Scripts are loaded as plain `<script>` tags (not ES modules) so the app also
works from a `file://` URL without a local web server.

## Documentation

Click **Help** in the app to open [docs/index.html](docs/index.html), a
formatted, self-contained reference that can be read in the browser. The
source documents are in `docs/`:

| file | contents |
|------|----------|
| [docs/algorithms.md](docs/algorithms.md) | Propensity functions, Gillespie direct method, Gibson–Bruck method, averaging, seeded RNG |
| [docs/architecture.md](docs/architecture.md) | Module layout, data flow, generator-based async execution, error handling |
| [docs/api-reference.md](docs/api-reference.md) | Every class, method and function, with parameters and return values |
| [docs/input-format.md](docs/input-format.md) | Full input-file specification and output format |
| [docs/README.md](docs/README.md) | Documentation index |
