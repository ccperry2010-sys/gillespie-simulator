# Gillespie / Next Reaction Simulator (Python)

A Python refactor of the original MFC C++ program (`gui_old/`): a
stochastic simulator for chemical reaction networks implementing

* the **Gillespie direct method** (`ALGOL::run` in `Algol7.h`), and
* the **Gibson–Bruck next reaction method** (`NextReaction::GB_run` in
  `Algol8.h`, with dependency graph + priority queue),

driven by the same plain-text input file format (`testdata.txt`), with a
Tkinter GUI replacing the MFC property-sheet dialogs and a command line
interface replacing `console.cpp`.

## Layout

| path | refactors |
|------|-----------|
| `gillespie/parser.py` | `GetData()` in `console.cpp` / `sdiDoc.cpp` |
| `gillespie/model.py`  | `Reaction`, `DrReaction`, `DrData`, `TrData` |
| `gillespie/ssa.py`    | `ALGOL::run`, `NextReaction::GB_run`, `OnRun` driver loop |
| `gillespie/average.py`| the "averagetor" (`sdi/Parse.cpp`) |
| `gillespie/cli.py`    | `console.cpp` `_tmain` |
| `gillespie/gui.py`    | MFC dialogs, progress bar and plot view |
| `gillespie/builder.py`| *new*: interactive reaction-builder GUI |
| `run_gillespie.py`    | launcher (GUI by default, CLI via subcommands) |
| `build_reactions.py`  | launcher for the Reaction Builder GUI |

## Requirements

* Python 3.9+ (stdlib only — Tkinter ships with Python)
* optional: `matplotlib` for the enhanced plot (the GUI has a built-in
  pure-Tkinter plotter, so no extra packages need to be installed)
* optional: `pyinstaller` to build a standalone executable

## Command line usage

```sh
# start the GUI
python run_gillespie.py

# Gillespie direct method, 200 Monte-Carlo runs, averaged output
python run_gillespie.py run testdata.txt results.txt \
    --method direct --cycles 200 --seed 42 --average

# Gibson-Bruck next reaction method
python run_gillespie.py run testdata.txt results.txt --method nrm

# override the output time step from the input file (smooth decay curve)
python run_gillespie.py run testdata.txt results.txt --step 0.05 --cycles 200

# average an existing results file (mean +/- sigma over cycles)
python run_gillespie.py average results.txt results_avg.txt
```

> **Note on the output step:** `initial_parm` holds `<t_max> <step>`.
> With the original `testdata.txt` (t_max=10, step=10) only two points
> per run are written (t=0 and t=10) — the simulation still decays
> exponentially, but the file/plot cannot show it.  Use `--step 0.05`
> (or the *Output step* field in the GUI) to resolve the first-order
> decay; a warning is printed when the step is too coarse.

Results files are tab-separated, one row per output grid point per
cycle, with the header `time  temp  <species names>`.  Averaged files
add a `<name>_sigma` column next to every species, exactly like the
original `Parse::Output`.

## Input file format (unchanged)

```
rxn_sp               # then: <#reactions> <#species>
3 4

initial_parm         # then: <t_max> <output step>
10 0.05

initial_conditions   # N rows:  name  initial count
A   1e2
B   0
C   0
D   0
end

rate_constant        # M rate constants, one per reaction
1
2
3
end

temp_parm            # OPTIONAL: <T0> <heating rate> (linear ramp)
298 1

v_constant           # OPTIONAL: M rows "<mu> <Ea>"; k = mu*exp(-Ea/T)
1 30

reaction             # M reaction strings ("2*A + B -> C" also works)
A -> B
B -> C
C -> D
end
```

* every section except `rxn_sp`/`initial_parm` is terminated by an
  optional `end` line; blank lines are ignored,
* the species order in `initial_conditions` defines the output column
  order,
* reactions may be zeroth order (`0 -> A` / `-> A`), first order
  (`A -> B`) or second order (`2A -> B2`, `A + B -> C`),
* **fractional coefficients** are accepted, e.g. `0.5 A -> B`,
  `0.5*A + 2.5B -> C` (also written `0.5A`); reactions with any
  non-integer reactant coefficient use the power-law propensity
  `a = k * prod x^c` (the standard generalisation of mass action) and
  a species only fires when its count covers all coefficients,
* with `v_constant` the rates are Arrhenius: `k = mu * exp(-Ea/T)`
  (same formula as the original `GetData`), optionally with a
  temperature ramp from `temp_parm`.

## GUI

The GUI window lets you
* edit the species list (add / update / remove species, with initial
  counts) on the **Species** tab; removing a species also drops the
  reactions that use it,

1. pick the input and output files,
2. choose the algorithm (Gillespie direct / next reaction), number of
   Monte-Carlo cycles and the random seed,
3. run the simulation in a background thread with a progress bar,
4. get the results automatically: the raw trajectories are written to
   the output file and, for multi-cycle runs, the **averaged results
   (mean and standard deviation of every species)** are written to
   `<output>_avg.txt` with `time  temp  A  A_sigma  B  B_sigma ...`
   columns,
5. inspect the plot tab, which shows the averaged mean of every
   species **with error bars (+/- one standard deviation)** (uses
   matplotlib when available, or the built-in Tkinter plotter
   otherwise) and the run log.

## Building a standalone executable

Two independent executables can be built (each spec is separate, so
rebuilding one never touches the other):

```sh
pip install pyinstaller          # matplotlib optional, not required

./build_exe.sh                   # -> dist/GillespieSim    (input-file GUI)
./build_builder_exe.sh           # -> dist/ReactionBuilder (reaction builder)
```

Windows: `build_exe.bat` / `build_builder_exe.bat`.

Ready-made Windows executables (built under Wine, no Python needed on
the target PC) are also available: `dist/windows/GillespieSim.exe` and
`dist/windows/ReactionBuilder.exe`, packaged as
`GillespieSim_Windows_exes.zip`.

## Reaction Builder (input any reaction sequence)

`dist/ReactionBuilder` (or `python3 build_reactions.py`) opens a
second GUI where you type the network interactively:

* **Species table** - add any species name with its initial count,
* **Reactions** - one per line: `A -> B`, `2*A + B -> C`, `2A -> B2`,
  fractional `0.5 A -> B`, `0 -> A` (source), `A -> 0` (sink),
* removing a species also removes the reactions (and rates) that
  reference it,
* **Rate constants** - one per reaction line (comma or space
  separated),
* **Simulation parameters** - t_max, output step, cycles, seed and
  the algorithm (Gillespie direct / next reaction).

Clicking *Write input & Run* generates an input file in the original
format (default `my_reactions.txt`, so the setup stays reproducible),
validates it with the same parser, runs the simulation and writes the
raw results plus the averaged file (mean +/- sigma) and plots the
averaged curves with error bars - just like the main GUI.

## Notes on the refactor

Faithful to the original algorithms, with these deliberate fixes:

* propensity for order ≥ 3 uses the correct falling factorial
  `x(x-1).../(c!)` (the C++ `calc_XN` had a marked bug for c ≥ 3),
* a vanishing total propensity (absorbed system) terminates the run
  and fills the remaining output grid instead of dividing by zero,
* the next reaction method uses lazy heap deletion (equivalent to the
  C++ priority queue update, simpler and O(log n) per event),
* both algorithms record the state *as of* each grid time (the C++
  versions were inconsistent between the two methods),
* unknown species / malformed sections in the input file raise clear
  error messages instead of crashing or silently looping.
