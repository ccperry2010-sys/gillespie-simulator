# Algorithms

This document explains what the simulator computes. The code lives in
`js/model.js` (propensities), `js/ssa.js` (simulation algorithms),
`js/average.js` (statistics) and `js/rng.js` (random numbers).

## 1. The model

A reaction network consists of

* species `S1 ... SN` with molecule counts `x = (x1 ... xN)`,
* reaction channels `R1 ... RM`, each with a stoichiometric left side
  (reactants) and right side (products) and a rate constant `k_j`,
* a simulated time horizon `t_max`, an output grid step `Δt`, and an optional
  linear temperature ramp `T(t) = T0 + β t`.

A reaction is written as a string such as `A -> B`, `2*A + B -> C`,
`0.5 A -> B`, `0 -> A` (source) or `A -> 0` (sink). The parser turns each side
into a list of `(species index, coefficient)` pairs.

### 1.1 Propensity functions (`Reaction.propensity`)

The propensity `a_j(x, T)` is the probability per unit time that reaction `j`
fires. It is the rate constant times one factor per reactant:

```
a_j = k_j(T) * Π_reactants f(x_i, c_i)
```

**Integer coefficients — mass action.** For a reactant with order `c`, the
number of distinct unordered combinations of `c` molecules out of `x_i` is the
falling factorial divided by `c!`:

```
f(x, c) = x (x-1) ... (x-c+1) / c!      for integer c >= 1
f(x, c) = 1                              for c = 0 (zeroth order)
f(x, c) = 0                              when x < c (not enough material)
```

This is the standard stochastic mass-action factor. It also fixes a known bug
in the original C++ `calc_XN` for `c >= 3`.

**Fractional coefficients — power law.** If any reactant coefficient is not an
integer (e.g. `0.5 A -> B`), the whole reaction uses the generalised
power-law propensity:

```
f(x, c) = x^c        (only when x >= c, otherwise 0)
```

A coefficient of zero does not reduce the count: a reaction with an empty left
side has a constant propensity `a_j = k_j`.

**Temperature-dependent rates.** With a `v_constant` section, each rate
follows Arrhenius behaviour (`Reaction.rateConstant`):

```
k_j(T) = mu_j * exp(-Ea_j / T)
```

and `T` is the current temperature of the ramp, `T(t) = T0 + β t`. Without
`v_constant`, `k_j` is the constant from the `rate_constant` section.

### 1.2 State changes (`Reaction.apply`)

Firing a reaction subtracts each left-side coefficient from its species and
adds each right-side coefficient. The change is only applied when every
reactant has at least its coefficient available; otherwise the reaction is
impossible at that state.

## 2. Gillespie direct method (`gillespieDirectGen`)

Also called the stochastic simulation algorithm (SSA). At each step:

1. Evaluate all propensities `a_1 ... a_M` at the current state and temperature
   and compute the total propensity `A0 = Σ a_j`.
2. If `A0 <= 0`, the system is absorbed: the remaining output grid points are
   filled with the current state and the run ends. The original C++ divided by
   zero here; this port records the final state instead.
3. Draw the waiting time from the exponential distribution
   `τ = (1/A0) * ln(1/r1)`, with `r1` uniform in `(0, 1]`, and advance
   `t <- t + τ`.
4. Choose the reaction using a second uniform number `r2`: pick the smallest
   `j` for which the cumulative sum `Σ_{i<=j} a_i >= r2*A0` and `a_j > 0`.
5. Write the state *before* the reaction to every output grid point
   `t_out` passed by this event (states at `t = 0, Δt, 2Δt, ...`).
6. Apply the chosen reaction and repeat until `t_out > t_max`.

The vector of propensities is recomputed from scratch at every event, so the
cost per event is O(M). Progress is reported once per grid point.

## 3. Gibson–Bruck next reaction method (`nextReactionGen`)

The next reaction method avoids recomputing every propensity by maintaining a
**putative firing time** `τ_j` for every reaction and reusing random numbers
after a firing.

### 3.1 Dependency graph (`Network.dependencyGraph`)

For each reaction `μ`, the graph lists `μ` itself plus every reaction `j` whose
*reactant* species overlaps a species *affected* (consumed or produced) by
`μ`. Only those reactions can have their propensity changed when `μ` fires.

```
graph[μ] = [μ] ∪ { j : affects(μ) ∩ depends(j) ≠ ∅ }
```

### 3.2 Algorithm

1. Initialise: for each reaction draw `τ_j = -ln(1/r_j) / a_j`, or `∞` when
   `a_j = 0`. Store every `(τ_j, j)` in a min-heap.
2. Pop the entry with the smallest time. Discard stale entries (lazy deletion:
   an entry is stale when it no longer equals the authoritative `τ_j`).
3. If the minimum is `∞` or beyond `t_max`, fill the remaining output grid with
   the absorbing state and stop.
4. Record all grid points passed before `t_in = τ_μ`, then fire reaction `μ`.
5. Reschedule `μ` with a **fresh** random draw:
   `τ_μ = t_in + (-ln(1/r))/a_μ` (or `∞` when `a_μ = 0`).
6. For every dependent reaction `j` in `graph[μ][1:]`:
   * new `a_j <= 0` → `τ_j = ∞`;
   * old `a_j <= 0` → draw a fresh `τ_j = t_in + (-ln(1/r))/a_j`;
   * otherwise reuse the previous random number:
     `τ_j = t_in + (a_old / a_new) * (τ_j - t_in)`.
   Push the new `(τ_j, j)` onto the heap.
7. Repeat until the heap is exhausted or the grid is complete.

The random-number reuse in step 6 is the defining property of the method: it
preserves the correct exponential distribution without a new draw for every
dependent reaction. The heap gives O(log M) updates instead of recomputing all
M propensities. The two algorithms therefore produce *different* trajectories
for the same seed, but statistically equivalent ones.

## 4. Multiple cycles and averaging (`js/average.js`)

`runSimulationSync` / `runSimulationAsync` run `cycles` independent
realisations with one shared RNG stream (matching the original `MSeed` usage),
appending each run's output rows to one flat table.

`splitRuns` detects the start of a new cycle wherever the time column
decreases (returns to 0). `averageRuns` then computes, for every grid point and
every species column:

```
mean  = (1/C) Σ_c x_c                       (C = number of cycles)
sigma = sqrt( (1/C) Σ_c (x_c - mean)^2 )    (population standard deviation)
```

The division by `C` (not `C-1`) matches the original `Parse::MeanVar`. The
averaged file interleaves the columns as
`time, temp, A, A_sigma, B, B_sigma, ...`, and the plot draws the mean curves
with ±1 σ error bars (thinned to at most ~40 whiskers per series so dense
grids stay readable).

## 5. Random numbers (`js/rng.js`)

To make runs reproducible and comparable with the Python program, the browser
uses a port of CPython's `random.Random`:

* generator: MT19937, 624-word state, tempered output via shifts and masks;
* seeding: `abs(integer seed)` is split into 32-bit little-endian words and fed
  through `init_by_array` (seed `0` uses the single word `[0]`);
* output: two 32-bit words are combined into a 53-bit float:
  `(a * 2^26 + b) * 2^-53`, giving the same `random()` values as Python.

Both simulation algorithms call `rng.random()` in exactly the same order as
the Python code, so a given input file, method, seed and step produce identical
tab-separated output in both implementations. When no seed is provided, the
browser seeds from `crypto.getRandomValues` instead of OS entropy.

## 6. Output grid and absorbed systems

Both algorithms record the state on the fixed grid `t = 0, Δt, 2Δt, ...`
up to `t_max` (with a tiny floating-point tolerance). When all propensities
vanish — for example after every molecule has been consumed — the run is
*absorbed*: the remaining grid points are filled with the final state rather
than looping forever or dividing by zero.

If the chosen output step is much larger than the dynamics' timescale, only a
few points are written and the plot cannot resolve the motion. The app reports
the step used in the run statistics so this is easy to spot; a step such as
`t_max / 200` gives a smooth decay curve.
