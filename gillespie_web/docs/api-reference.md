# Class and function reference

Every public API is attached to the global `GA` namespace. Internal helpers
are documented too, because they explain how the simulation works.

**Conventions**

* A *state vector* `x` is an array of numbers indexed by species position.
* A *side* is an array of `[speciesIndex, coefficient]` pairs; coefficients
  may be integers or fractions.
* *Rows* are arrays of already-formatted strings:
  `[time, temp, X1, ..., XN]`. Averaged rows are numbers:
  `[time, temp, X1, X1_sigma, ..., XN, XN_sigma]`.
* Python names use snake case; JavaScript uses camel case (`tMax`,
  `nReactions`, `rateConstant`, ...).

---

## `GA.RNG` — `js/rng.js`

### class `MT19937(seed?)`

Mersenne Twister generator compatible with CPython's `random.Random`.

| Parameter | Type | Description |
|-----------|------|-------------|
| `seed` | number/string/BigInt, optional | Integer seed (absolute value used, like Python). A non-integer string is FNV-hashed. If omitted, seeds from `crypto.getRandomValues`. |

Properties: `mt` (`Uint32Array(624)` state), `index` (next word position).

| Method | Returns | Description |
|--------|---------|-------------|
| `seed(value)` | `this` | Seed from an integer (or string fallback); splits `abs(value)` into 32-bit words and calls `initByArray`. |
| `initGenrand(s)` | void | Initialise the 624-word state from one 32-bit seed (standard MT19937 `init_genrand`). |
| `initByArray(key)` | void | Initialise from an array of 32-bit words, as Python does for integer seeds (key mixing plus `mt[0] = 0x80000000`). |
| `genrandUint32()` | number | Generate the next tempered unsigned 32-bit value; regenerates the state block every 624 calls. |
| `random()` | number | Uniform float in `[0, 1)` built from two 32-bit words with 53-bit precision — identical to Python's `random.random()`. |

---

## `GA.Model` — `js/model.js`

### class `Reaction(index, left, right, rate?, mu?, energy?, varT?, label?)`

One reaction channel (port of Python `Reaction` / `DrReaction`).

| Parameter | Default | Description |
|-----------|---------|-------------|
| `index` | required | Channel number, used by the dependency graph. |
| `left` | `[]` | Reactant side: `[[speciesIndex, coefficient], ...]`. |
| `right` | `[]` | Product side in the same form. |
| `rate` | `1.0` | Constant rate constant `k`. |
| `mu` | `null` | Arrhenius pre-exponential factor. |
| `energy` | `null` | Arrhenius activation energy `Ea`. |
| `varT` | `false` | When true, use `mu * exp(-Ea/T)` instead of `rate`. |
| `label` | `''` | Original reaction string, used in displays. |

Properties: `frac` (read-only in practice; `true` when any reactant coefficient is non-integer), plus all constructor arguments.

| Method | Returns | Description |
|--------|---------|-------------|
| `rateConstant(temp)` | number | Effective rate constant `k` at temperature `temp`; Arrhenius when `varT`, otherwise `rate`. |
| `_factor(xi, c)` | number | Single-reactant factor: `0` if `xi < c`; `xi^c` for fractional reactions; falling factorial `xi(xi-1).../c!` for integer `c`; `1` for `c = 0`. |
| `propensity(x, temp)` | number | `a_j = rateConstant(temp) * Π _factor(x[sp], c)` over the left side — the probability rate of this channel. |
| `affectsSpecies()` | `Set<number>` | Species indices on either side (species whose counts change when this reaction fires). |
| `dependsSpecies()` | `Set<number>` | Reactant species indices — reactions whose propensities depend on this firing. |
| `apply(x)` | boolean | Fire the reaction **in place** on `x`; returns `false` and changes nothing if a reactant has insufficient material. |
| `toString()` | string | The reaction label. |

### class `Network(species, counts, reactions, tMax, tStep, temp?, hrate?)`

Everything one simulation needs (port of Python `Network` / `DrData` / `TrData`).

| Parameter | Default | Description |
|-----------|---------|-------------|
| `species` | required | Ordered species names; defines output column order. |
| `counts` | required | Initial molecule counts (same order). |
| `reactions` | required | Array of `Reaction` objects. |
| `tMax` | required | Simulation horizon. |
| `tStep` | required | Output grid step. |
| `temp` | `298.0` | Initial temperature `T0` (`GA.Model.DEFAULT_TEMP`). |
| `hrate` | `0.0` | Linear heating rate `β`. |

Read-only properties: `nReactions`, `nSpecies`.

| Method | Returns | Description |
|--------|---------|-------------|
| `tempAt(t)` | number | Temperature of the ramp at time `t`: `temp + hrate * t`. |
| `propensities(x, temp)` | number[] | Propensity of every channel at state `x` and temperature `temp`. |
| `dependencyGraph()` | number[][] | For each reaction `μ`, the list `[μ, ...dependents]` where a dependent is a reaction whose reactants overlap `μ`'s affected species. Used by the next reaction method. |
| `header()` | string | Tab-separated output header: `time\ttemp\t<species...>`. |
| `copyCounts()` | number[] | Fresh copy of the initial counts (so each cycle starts from the same state). |

### `parseSide(text, index, where)`

Parse one side of a reaction string. Returns `[[speciesIndex, coefficient], ...]`.
Accepts `A`, `2*A`, `2A`, `0.5 A`, `1.5B`, empty strings and `0` (no species).
`index` maps species names to positions; `where` is used in error messages.
Throws `Error` for unknown species, malformed terms or non-positive coefficients.

### `parseReaction(text, index, idx)`

Parse `"A -> B"`-style text into a `Reaction`. Requires `->` (split on the
first occurrence), parses both sides with `parseSide`, and uses `idx` as the
channel number and `text` as the label.

---

## `GA.Parser` — `js/parser.js`

### class `InputError(message)`

Error raised for malformed input files; carries the same messages as the
Python parser (e.g. `"missing 'rxn_sp' section"`).

### class `Section(lines, start, rest)` (internal)

Token collector that mimics the original C++ parser's mixed `>>`/`getline`
reads. Created with the remaining lines, the current line index and any tokens
left on the keyword line.

| Method | Returns | Description |
|--------|---------|-------------|
| `takeNumbers(count)` | number[] | Read up to `count` numbers from the keyword line and following lines; stop at `end` or a non-numeric line. |
| `takeLines(count)` | string[] | Read up to `count` non-empty lines until `end` or another section keyword; used for species, rates and reaction strings. |

### `parseInput(text)`

Parse the full input file text into a `Network`. Recognised sections:
`rxn_sp`, `initial_parm`, `initial_conditions`, `rate_constant`, `temp_parm`,
`v_constant`, `reaction`. See [input-format.md](input-format.md).

Validates counts, positivity, unique section sizes, reaction syntax and
species names; builds `Reaction` objects with constant or Arrhenius rates.
Throws `InputError` on any problem. This is the only entry point used by the UI.

---

## `GA.SSA` — `js/ssa.js`

### `formatG(v, p = 6)`

Format a number like Python's `_fmt` / `%.6g`: integers below `1e15` become
plain integer strings; other values use 6 significant digits with Python-style
exponent notation (`1.2e-05`). Used for all output rows and tick labels.

### `row(tOut, temp, x)` (internal)

Build one formatted output row `[time, temp, X1, ..., XN]` from scalar time,
temperature and a state vector.

### `fillAbsorbed(rows, x, tOut, tMax, step, tempAt)` (internal)

Fill the remaining output grid with the current (absorbing) state; returns the
final grid time. Used when all propensities vanish or no reaction can fire
again.

### class `MinHeap` (internal)

Binary min-heap used by the next reaction method. Entries are `[time, index]`
pairs sorted by time, then index (matching Python tuple comparison), so stale
putative times can be discarded by lazy deletion.

| Method | Returns | Description |
|--------|---------|-------------|
| `size()` | number | Number of entries. |
| `_less(i, j)` | boolean | Compare entries at array positions `i` and `j`. |
| `push(time, index)` | void | Insert an entry and sift up. |
| `pop()` | `[time, index]` | Remove and return the smallest entry; sift down. |

### generator `gillespieDirectGen(net, rng)`

Gillespie direct method for **one cycle**. Yields a progress fraction at each
output grid point; its final `return` value is the cycle's array of output
rows. Steps: compute propensities → `A0` → draw `τ` and reaction index → record
passed grid points → apply reaction. Stops after `t_max` or when absorbed.

### generator `nextReactionGen(net, rng)`

Gibson–Bruck next reaction method for **one cycle** (same yield/return
protocol). Builds the dependency graph, seeds a `MinHeap` with a putative time
per reaction, pops the earliest event, reschedules the fired reaction with a
fresh random draw, and reschedules dependents by reusing the old random number
(`τ_new = t_in + (a_old/a_new)(τ_old - t_in)`). Stale heap entries are skipped.

### `pickAlgorithm(method)` (internal)

Resolve a method name to a generator: `direct`/`gillespie`/`ssa`/`0` →
`gillespieDirectGen`; `nrm`/`next`/`next_reaction`/`next-reaction`/`1` →
`nextReactionGen`. Throws on unknown names.

### `prepare(net, cycles, method, seed, step)` (internal)

Validate/apply the step override (`net.tStep = step`), choose the algorithm,
construct `new GA.RNG(seed)` and obtain the output header. Returns
`{ algo, rng, header, step }`.

### `runSimulationSync(net, cycles, method, seed, step)`

Run all cycles synchronously by draining the generator. Returns
`{ header, rows }`. Intended for tests and small runs.

### `async runSimulationAsync(net, cycles, method, seed, step, onProgress, shouldCancel)`

Run all cycles without blocking the UI.

| Parameter | Description |
|-----------|-------------|
| `net` | A parsed `Network`. |
| `cycles` | Number of Monte-Carlo realisations. |
| `method` | `"direct"` or `"nrm"` (aliases accepted by `pickAlgorithm`). |
| `seed` | Integer seed shared across cycles. |
| `step` | Optional output step override (`null`/`''` keeps the file's step). |
| `onProgress(fraction)` | Called roughly every 30 ms with overall progress in `[0, 1]`. |
| `shouldCancel()` | Called at every yield; returning `true` stops the run. |

Returns a `Promise` resolving to `{ header, rows }`. Completed cycles are kept
if the run is cancelled; the current partial cycle is discarded.

---

## `GA.Average` — `js/average.js`

### `splitRuns(rows)`

Split the flat output table into per-cycle runs by detecting a decrease in the
time column. Returns `runs[]`, where each run is an array of numeric rows.

### `averageRuns(runs)`

Compute column-wise mean and population standard deviation over cycles.
Requires all runs to have the same number of rows and columns. Returns
`{ rows, ncols }`; each output row is
`[time, temp, mean1, sigma1, mean2, sigma2, ...]`.

### `averagedHeader(header, nSpecies)`

Build the averaged TSV header `time\ttemp\tA\tA_sigma\t...` from the raw header
(or a fallback `X1...XN` when the raw header is short).

### `rowsToText(header, rows, numeric)`

Serialise a header plus rows to tab-separated text ending in a newline. When
`numeric` is true, values are formatted with `GA.SSA.formatG`; otherwise rows
are assumed to be pre-formatted strings. Used by the download buttons.

---

## `GA.Chart` — `js/chart.js`

### `render(container, options)`

Render an interactive SVG chart into a DOM element and return an internal
state object (legend visibility lives there).

| Option | Type | Description |
|--------|------|-------------|
| `series` | array | `{ name, color, x, y, sigma?, width?, opacity? }` objects; `x`/`y`/`sigma` are equal-length numeric arrays. |
| `showSigma` | boolean | Draw ±σ whiskers (thinned to ~40 per series). |
| `xLabel`, `yLabel` | string | Axis titles (defaults: `time`, `molecule count`). |

Features: grid and ticks, axes, polylines, error bars, clickable legend that
toggles series, nearest-sample hover crosshair with a tooltip, and automatic
re-render on container resize (`ResizeObserver`). Negative y padding is
clamped to zero when all plotted means are non-negative.

### `clear(container)`

Remove the chart and observers, restoring the "Run a simulation to see the
trajectories." placeholder.

### `PALETTE`

Array of ten CSS colour strings used as the default series colours.

Internal helpers: `svgEl(tag, attrs, text)` creates an SVG-namespaced element;
`tickText(v)` formats an axis tick with `formatG(v, 4)`.

---

## `app.js` — private UI functions (inside an IIFE)

These are not exported; they implement the two GUIs from the original
`gillespie/gui.py` and `gillespie/builder.py`.

| Function | Description |
|----------|-------------|
| `log(text, cls?)` | Append a timestamped line to the Log tab (`cls` adds `ok`/`err` colouring). |
| `setStatus(text)` / `setProgress(frac)` | Update the status line and progress bar (`setProgress._last` remembers the last value for cancellation). |
| `showError(text)` / `clearError()` | Show/hide the fixed error banner. |
| `download(filename, text)` | Create a Blob URL and trigger a `.txt` download. |
| `setRunning(running, mode)` | Disable run buttons, enable Cancel, change button labels. |
| `isNum(v)` | Strict numeric check used for form validation. |
| `initTabs()` | Wire the Setup and Results tab groups. |
| `loadExample(key)` | Fill the input textarea with `decay`, `birthdeath` or `dimer`. |
| `initInputMode()` | Wire example selector, file picker and file-mode buttons. |
| `renderSpecies()` | Rebuild the builder species table; clicking a row selects it. |
| `addSpecies()` | Add or update a species (name + numeric count). |
| `removeSpecies()` | Remove the selected species and cascade-remove reactions referencing it (with their rates). |
| `reactionLines()` | Split the builder reaction textarea into non-empty lines. |
| `generateBuilderInput()` | Validate builder fields and generate the input file text; throws on errors. |
| `updatePreview()` | Refresh the reaction count hint and generated-input preview. |
| `initBuilderMode()` | Wire builder inputs, species buttons and preview updates. |
| `readParams(mode)` | Read method, cycles, seed, step and results name from the active form. |
| `validateParams(p)` | Check cycles/seed/step values. |
| `startRun(mode)` | Cancel a running job, or parse input and start an asynchronous run. |
| `onDone(result, net, params, seconds, cancelled, inputText)` | Store results, update downloads, populate cycle selector, render plot/stats/table and switch to the Plot tab. |
| `switchResult(name)` | Switch the Results sub-tabs. |
| `populateCycles(count)` | Fill the single-cycle selector with one option per cycle. |
| `renderPlot()` | Build series from averaged or raw data for the selected view mode and call `GA.Chart.render`. |
| `renderStats()` | Fill the statistics cards (reactions, species, t_max, step, method, cycles, seed, rows, time). |
| `renderDataTable()` | Render up to 200 rows of averaged or single-cycle data with a note. |
| `initDownloads()` | Wire Results, Averages and input-file downloads. |

The `state` object stores `running`, `cancel`, `last`, `mode`,
`selectedSpecies` and `species`; `state.last` is the single source of truth for
all result views after a run.
