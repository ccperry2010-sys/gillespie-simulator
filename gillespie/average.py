"""Multi-run averaging.

Refactor of the ``Parse`` class in ``sdi/Parse.cpp`` (the
"averagetor"): it reads a results file that contains several
consecutive simulation cycles and computes the mean and standard
deviation of every species column across the cycles.

Output format (same columns as ``Parse::Output``)::

    time  temp  A  A_sigma  B  B_sigma ...

A new cycle is detected wherever the time column restarts at a
smaller value.  Lines that are not numeric data rows (e.g. header
lines) are skipped.
"""

from __future__ import annotations

from typing import List, Sequence, Tuple

Row = List[float]


def load_runs(path: str) -> Tuple[List[str], List[List[Row]]]:
    """Read a results file, returning ``(header, runs)``.

    Each run is a list of numeric rows ``[time, temp, X_1, ...]``.
    """
    header: List[str] = []
    runs: List[List[Row]] = []
    current: List[Row] = []
    last_time = None

    with open(path, "r", encoding="utf-8") as fh:
        for raw in fh:
            line = raw.strip()
            if not line:
                continue
            parts = line.split()
            try:
                row = [float(p) for p in parts]
            except ValueError:
                # non-numeric line: treat the first such line as header
                if not header:
                    header = parts
                continue
            if len(row) < 3:
                continue
            t = row[0]
            if last_time is not None and t < last_time:
                # time restarted -> new cycle
                runs.append(current)
                current = []
            current.append(row)
            last_time = t
    if current:
        runs.append(current)
    if not runs:
        raise ValueError(f"no data rows found in {path!r}")
    return header, runs


def average_runs(runs: List[List[Row]]) -> Tuple[List[Row], int]:
    """Average the runs column-wise.

    Returns ``(rows, ncols)`` where each row is
    ``[time, temp, X_1, X1_sigma, ...]`` (population standard
    deviation, matching ``Parse::MeanVar``).
    """
    ncols = len(runs[0][0])
    lengths = {len(r) for r in runs}
    if len(lengths) != 1:
        raise ValueError("runs have different numbers of output rows; "
                         "cannot average")
    for run in runs:
        for row in run:
            if len(row) != ncols:
                raise ValueError("inconsistent column counts in results file")
    n_cyc = len(runs)
    rows: List[Row] = []
    for i in range(len(runs[0])):
        time, temp = runs[0][i][0], runs[0][i][1]
        out = [time, temp]
        for c in range(2, ncols):
            vals = [run[i][c] for run in runs]
            mean = sum(vals) / n_cyc
            var = sum((v - mean) ** 2 for v in vals) / n_cyc  # population
            out.extend([mean, var ** 0.5])
        rows.append(out)
    return rows, ncols


def averaged_header(header: List[str], n_species: int) -> str:
    """Column names for the averaged file (as in ``Parse::Output``)."""
    if len(header) >= 2 + n_species:
        species = header[2:2 + n_species]
    else:
        species = [f"X{k + 1}" for k in range(n_species)]
    cols = header[:2] if header else ["time", "temp"]
    for name in species:
        cols += [name, f"{name}_sigma"]
    return "\t".join(cols)


def write_average(path: str, header: str, rows: Sequence[Sequence[float]],
                  n_species: int) -> None:
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(averaged_header(header.split() if isinstance(header, str)
                                 else header, n_species) + "\n")
        for row in rows:
            fh.write("\t".join(f"{v:.6g}" for v in row) + "\n")
