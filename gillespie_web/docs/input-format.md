# Input file format

The browser app accepts exactly the same plain-text format as the original
program (`testdata.txt`). Sections are introduced by a keyword line; all
sections except `rxn_sp` / `initial_parm` may be terminated by `end`. Blank
lines are ignored. Numbers may continue on following lines until `end` or a
non-numeric line.

## Complete example

```
rxn_sp
3 4

initial_parm
10 0.05
end

initial_conditions
A   100
B   0
C   0
D   0
end

rate_constant
1
2
3
end

reaction
A -> B
B -> C
C -> D
end
```

## Sections

### `rxn_sp`

`<#reactions> <#species>` — required; both must be positive integers. It sets
the expected number of reaction strings and species rows.

### `initial_parm`

`<t_max> [<output step>]` — required. `t_max` must be positive. If the step is
omitted it defaults to `t_max / 100`. The output grid is
`0, step, 2*step, ... <= t_max`. A step near `t_max` records only a couple of
points and will not resolve fast dynamics; `t_max / 200` is a good choice for a
smooth decay curve. The step can also be overridden in the app before running.

### `initial_conditions`

One `<name> <initial count>` row per species. The order here defines the
output column order. Names must match those used in reaction strings; counts
must be non-negative numbers (scientific notation such as `1e2` is accepted).

### `rate_constant`

One number per reaction, in the same order as the `reaction` section. Required
unless `v_constant` is present.

### `temp_parm` (optional)

`<T0> <heating rate>` — initial temperature and linear ramp `T(t) = T0 + β t`.
Both must be non-negative. Without this section the temperature is 298 K
(constant).

### `v_constant` (optional)

One `<mu> <Ea>` row per reaction. When present it replaces `rate_constant` and
each rate becomes Arrhenius:

```
k_j(T) = mu_j * exp(-Ea_j / T)
```

`mu` and `Ea` must be non-negative; the number of rows must equal the number of
reactions.

### `reaction`

One reaction string per line, in the same order as the rate constants. Each
string must contain `->`. Supported forms:

| Form | Meaning |
|------|---------|
| `A -> B` | first-order conversion |
| `2*A -> B2` / `2A -> B2` | second-order mass action |
| `A + B -> C` | bimolecular reaction |
| `0 -> A` / `-> A` | zeroth-order source (constant propensity) |
| `A -> 0` / `A ->` | sink |
| `0.5 A -> B` / `1.5B -> C` | fractional (power-law) propensity |
| `2*A + B -> C` | multiple reactants / products |

Reactant and product names must have been declared in `initial_conditions`.
Coefficients must be positive numbers; `*` is optional.

## Output files

Downloads are tab-separated with a header line
`time\ttemp\t<species names>`. One row is written per output grid point per
cycle; consecutive cycles are simply appended (time restarts at 0).

The averaged file has interleaved columns:

```
time	temp	A	A_sigma	B	B_sigma	...
```

where `sigma` is the population standard deviation across cycles.

## Validation errors

The parser reports precise messages, for example:

* `missing 'rxn_sp' section`
* `expected 3 reactions, found 2`
* `unknown species 'X' in reaction #0 left side (known species: A, B)`
* `initial_parm: t_max must be positive`

In the app these appear in the red banner and in the Log tab; no results are
produced until the input is corrected.
