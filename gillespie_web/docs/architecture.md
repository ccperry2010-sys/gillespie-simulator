# Code design and structure

## 1. Design goals

* **Self-contained browser app.** Opening `index.html` from disk must be
  enough: no server, no package manager, no network requests.
* **Faithful port.** The algorithms, parser, output formatting and RNG mirror
  the Python modules in `../gillespie/` so results are identical for the same
  seed.
* **Clear separation.** Numerical code never touches the DOM; the UI never
  implements simulation logic.
* **Responsive UI.** Long Monte-Carlo runs must not freeze the page.

## 2. File layout

```
gillespie_web/
├── index.html              single-page application, script load order
├── css/styles.css          all styling (responsive two-column layout)
├── js/
│   ├── rng.js              seeded MT19937 compatible with Python
│   ├── model.js            Reaction / Network classes, reaction parsing
│   ├── parser.js           input file parser
│   ├── ssa.js              simulation algorithms, generators, drivers
│   ├── average.js          cycle splitting, mean/sigma, TSV export
│   ├── chart.js            dependency-free SVG plotting
│   └── app.js              UI wiring, examples, downloads, run orchestration
├── README.md               short user guide
└── docs/                   this documentation
```

## 3. Module loading and namespace

Scripts are loaded as **classic scripts** in dependency order at the bottom of
`index.html`:

```
rng.js → model.js → parser.js → ssa.js → average.js → chart.js → app.js
```

ES modules were avoided because browsers block module imports and web workers
from `file://` URLs. Each file is an IIFE that attaches its public API to one
global namespace object:

```js
window.GA = window.GA || {};
window.GA.SSA = { ... };
```

Public namespaces:

| Namespace | Defined in | Responsibility |
|-----------|-----------|----------------|
| `GA.RNG` | `rng.js` | `MT19937` seeded random generator |
| `GA.Model` | `model.js` | `Reaction`, `Network`, reaction string parsing |
| `GA.Parser` | `parser.js` | `parseInput`, `InputError` |
| `GA.SSA` | `ssa.js` | algorithm generators and run drivers |
| `GA.Average` | `average.js` | averaging and TSV export |
| `GA.Chart` | `chart.js` | SVG chart rendering |

`app.js` is the only module that reads or writes the DOM.

## 4. Data flow

```
  input textarea / file ──┐
                          ├─→ GA.Parser.parseInput(text) ─→ Network
  builder fields ─────────┘                                   │
                                                              │
                              ┌───────────────────────────────┘
                              ▼
              GA.SSA.runSimulationAsync(net, cycles, method,
                        seed, step, onProgress, shouldCancel)
                              │  { header, rows }
                              ▼
                    GA.Average.splitRuns(rows)
                              │  runs[]
                              ▼
                    GA.Average.averageRuns(runs)  (cycles > 1)
                       ┌──────┴───────┐
                       ▼              ▼
                GA.Chart.render     rowsToText ─→ Blob download
                (plot tab)          (Results / Averages .txt)
```

`Network` is a mutable value object: `runSimulationAsync` applies a step
override by assigning `net.tStep`, exactly as the Python driver does. Row data
is always an array of string arrays (already formatted numbers) until the
averaging stage converts it to floats.

## 5. Simulation execution model

`gillespieDirectGen` and `nextReactionGen` are **generator functions**. Each
`yield` returns a progress fraction (0..1) at an output grid point, and the
generator's final `return` value is the list of output rows for one cycle.
This design separates simulation from scheduling:

* `runSimulationSync` drains the generators in a plain loop (used for tests
  and small runs);
* `runSimulationAsync` drives them from an `async` loop, updating progress and
  yielding to the event loop with `setTimeout(..., 0)` roughly every 30 ms.
  A `shouldCancel()` callback is checked on every yield, so Cancel stops the
  current cycle promptly and keeps the cycles already completed.

Because the progress callback is a normal function, the simulation code has no
dependency on `requestAnimationFrame`, workers or timers being available.

## 6. UI structure (`app.js`)

The page has two independent control modes and three result views:

* **Setup tabs:** `Input file` (paste/open an input file, examples selector,
  run parameters) and `Reaction builder` (species table, reaction lines,
  rates, t_max/step/cycles/seed, live generated-input preview).
* **Result tabs:** `Plot`, `Data`, `Log`.

State is held in one private `state` object:

```js
{
  running, cancel, last, mode, selectedSpecies, species
}
```

`state.last` stores `{ result, net, params, runs, avg, inputText, seconds }`
after a run; it is the single source for plotting, statistics, the data table
and downloads.

Key UI functions (see `api-reference.md` for details):

| Function | Role |
|----------|------|
| `startRun(mode)` | Read controls, parse input, start (or cancel) a run |
| `onDone(...)` | Store results, update downloads/tabs, render outputs |
| `renderPlot()` | Build series arrays from averaged or single-cycle data |
| `generateBuilderInput()` | Validate builder fields and emit the input file text |
| `renderSpecies()` / `addSpecies()` / `removeSpecies()` | Species table editing |
| `initDownloads()` | Wire the three Blob downloads |

## 7. Error handling

* Parser problems raise `GA.Parser.InputError` (or a normal `Error` from
  reaction parsing) with the same messages as the Python program.
* `startRun` catches validation/parse errors and shows them in a fixed banner
  plus the log tab, rather than an alert or a broken page.
* Errors inside the asynchronous run are caught in the `try/catch` around
  `runSimulationAsync` and also reported in the banner and log.
* Averaging failures (for example unequal cycle lengths) are logged as errors
  but leave the raw results intact.

## 8. Plotting (`chart.js`)

`GA.Chart.render(container, options)` creates an SVG with viewBox coordinates
chosen from the container size, draws grid/ticks/axes, ±σ error bars and
polylines, then adds an HTML legend and tooltip. Legend clicks toggle a
series; mousemove over the transparent overlay finds the nearest sample index
by binary search and shows a crosshair with values. A `ResizeObserver`
re-renders on layout changes. `GA.Chart.clear` restores the empty-state
message.

## 9. Relationship to the original Python program

| Python module | JavaScript module |
|---------------|-------------------|
| `gillespie/model.py` | `js/model.js` |
| `gillespie/parser.py` | `js/parser.py` |
| `gillespie/ssa.py` | `js/ssa.py` |
| `gillespie/average.py` | `js/average.js` |
| `gillespie/gui.py`, `gillespie/builder.py` | `js/app.js` + `index.html` |
| Python `random.Random` | `js/rng.js` |
| matplotlib / Tk canvas | `js/chart.js` |

Python attribute names use snake case (`t_max`, `n_species`); the JavaScript
port uses camel case (`tMax`, `nSpecies`) to match local style. Everything else
— formulas, control flow, formatting and seeding — is intentionally identical.
