"""Stochastic simulation algorithms.

Refactor of the ``ALGOL`` template classes in ``Algol7.h`` /
``Algol8.h``:

* :func:`gillespie_direct`  -- Gillespie direct method (``ALGOL::run``)
* :func:`next_reaction`     -- Gibson-Bruck next reaction method
  (``NextReaction::GB_run``), using a dependency graph and a priority
  queue of putative firing times.

Both functions sample the state on a fixed output grid
``t_out = 0, step, 2*step, ...`` and return one output row
``[time, temp, X_1, ..., X_N]`` per grid point, in the same
tab-separated layout the MFC program wrote.
"""

from __future__ import annotations

import heapq
import math
import random
from typing import Callable, List, Optional, Sequence

from .model import Network

INF = float("inf")

ProgressFn = Optional[Callable[[float], bool]]
# progress(fraction) -> False asks the simulation to stop early


def _fmt(v: float) -> str:
    """Output formatting with more precision than the C++ '%.4g'."""
    if v == int(v) and abs(v) < 1e15:
        return str(int(v))
    return f"{v:.6g}"


def _row(t_out: float, temp: float, x: Sequence[float]) -> List[str]:
    return [_fmt(t_out), _fmt(temp)] + [_fmt(v) for v in x]


def _grid_until(t_max: float, step: float):
    """Yield the output grid points t_out = 0, step, 2*step ... <= t_max."""
    t = 0.0
    eps = 1e-12 * max(1.0, abs(t_max))
    while t <= t_max + eps:
        yield t
        t += step


def _fill_absorbed(rows: List[List[str]], x, t_out, t_max, step, temp_at):
    """System has no more reactions: record the absorbing state."""
    eps = 1e-12 * max(1.0, abs(t_max))
    while t_out <= t_max + eps:
        rows.append(_row(t_out, temp_at(t_out), x))
        t_out += step
    return t_out


# ======================================================================
# Gillespie direct method
# ======================================================================
def gillespie_direct(net: Network, rng: random.Random,
                     progress: ProgressFn = None) -> List[List[str]]:
    """Gillespie direct method (SSA).

    Refactor of ``ALGOL<T>::run``: at every step the total propensity
    ``A0`` is computed, the waiting time is drawn as
    ``tau = (1/A0) ln(1/r1)`` and the reaction is chosen with a second
    uniform number ``A02 = r2 * A0`` (the cumulative ``Loop`` scan).
    """
    rows: List[List[str]] = []
    x = net.copy_counts()
    temp_at = net.temp_at
    eps = 1e-12 * max(1.0, abs(net.t_max))
    t_out = 0.0
    t = 0.0

    while t_out <= net.t_max + eps:
        if progress is not None and not progress(t_out / net.t_max):
            break
        a = net.propensities(x, temp_at(max(t, t_out)))
        a0 = sum(a)
        if a0 <= 0.0:
            # all propensities vanished: absorbing state (the C++ version
            # would divide by zero here -- we record the final state)
            t_out = _fill_absorbed(rows, x, t_out, net.t_max, net.t_step,
                                   temp_at)
            break
        # waiting time: tau = (1/A0) * ln(1/r1), r1 in (0, 1]
        t += (-math.log(1.0 - rng.random())) / a0
        # select reaction from the cumulative distribution (Loop())
        target = rng.random() * a0
        mu = len(a) - 1
        cum = 0.0
        for i, ai in enumerate(a):
            cum += ai
            if cum >= target and ai > 0.0:
                mu = i
                break
        # record every grid point this reaction fires after (state
        # *before* the reaction is applied), like the original Display()
        while t_out < t and t_out <= net.t_max + eps:
            rows.append(_row(t_out, temp_at(t_out), x))
            t_out += net.t_step
        net.reactions[mu].apply(x)
    else:
        return rows

    # progress asked to cancel: keep what we have
    return rows


# ======================================================================
# Gibson-Bruck next reaction method
# ======================================================================
def next_reaction(net: Network, rng: random.Random,
                  progress: ProgressFn = None) -> List[List[str]]:
    """Next reaction method (Gibson & Bruck, 2000).

    Refactor of ``NextReaction<T>::GB_run``:

    1. build the dependency graph,
    2. draw a putative firing time for every reaction and insert it in
       a priority queue,
    3. pop the minimum, fire that reaction,
    4. recompute the propensity of the fired reaction (new random
       draw) and of every dependent reaction (reusing the old random
       draw: ``t_new = t_in + (a_old/a_new) (t_old - t_in)``, or a fresh
       draw when the reaction was previously at zero propensity),
    5. repeat until the output grid is exhausted.

    Stale heap entries are filtered with lazy deletion.
    """
    rows: List[List[str]] = []
    x = net.copy_counts()
    temp_at = net.temp_at
    eps = 1e-12 * max(1.0, abs(net.t_max))
    t_out = 0.0

    graph = net.dependency_graph()
    temp = temp_at(0.0)
    a = net.propensities(x, temp)
    tput: List[float] = []          # authoritative putative time per rxn
    heap: List[tuple] = []          # (time, index) entries, possibly stale
    for j, aj in enumerate(a):
        tput.append((-math.log(1.0 - rng.random()) / aj) if aj > 0 else INF)
        heap.append((tput[j], j))
    heapq.heapify(heap)

    cancelled = False
    while heap:
        if progress is not None:
            frac = min(1.0, t_out / net.t_max) if net.t_max > 0 else 1.0
            if not progress(frac):
                cancelled = True
                break
        t_in, mu = heapq.heappop(heap)
        if tput[mu] != t_in:        # stale entry
            continue
        if t_in == INF or t_in > net.t_max + eps:
            t_out = _fill_absorbed(rows, x, t_out, net.t_max, net.t_step,
                                   temp_at)
            break

        # record every grid point passed before this reaction fires
        while t_out < t_in and t_out <= net.t_max + eps:
            rows.append(_row(t_out, temp_at(t_out), x))
            t_out += net.t_step
            temp = temp_at(t_out)

        # 4. fire the reaction and reschedule it (new random draw)
        net.reactions[mu].apply(x)
        a_old = a[mu]
        a[mu] = net.reactions[mu].propensity(x, temp)
        tput[mu] = (t_in + (-math.log(1.0 - rng.random())) / a[mu]) \
            if a[mu] > 0 else INF
        heapq.heappush(heap, (tput[mu], mu))

        # 5. every reaction downstream of the fired one
        for j in graph[mu][1:]:
            a_old = a[j]
            a[j] = net.reactions[j].propensity(x, temp)
            if a[j] <= 0:
                tput[j] = INF
            elif a_old <= 0:
                # previously impossible: draw a fresh putative time
                tput[j] = t_in + (-math.log(1.0 - rng.random())) / a[j]
            else:
                # reuse the old random number (key NRM property)
                tput[j] = t_in + (a_old / a[j]) * (tput[j] - t_in)
            heapq.heappush(heap, (tput[j], j))
    else:
        # heap exhausted (all putative times infinite): fill the grid
        t_out = _fill_absorbed(rows, x, t_out, net.t_max, net.t_step, temp_at)

    return rows


# ======================================================================
# driver: multiple cycles -> output file
# ======================================================================
def run_simulation(net: Network, cycles: int, method: str = "direct",
                   seed: int = 0, progress: ProgressFn = None,
                   step: float | None = None):
    """Run ``cycles`` realisations, refactoring the loop in
    ``CSdiView::OnRun``.

    ``step`` optionally overrides the output time step from the input
    file (useful when the file's step is too coarse to resolve the
    dynamics).

    Returns ``(header, rows)`` where rows contains every cycle's block
    appended one after the other.  A single RNG stream is shared
    across cycles, like the original ``TRAND.MSeed(pseed)`` usage.
    """
    if step is not None:
        if step <= 0:
            raise ValueError("output step must be positive")
        net.t_step = step
    method = method.strip().lower()
    if method in ("direct", "gillespie", "ssa", "0"):
        algo = gillespie_direct
    elif method in ("nrm", "next", "next_reaction", "next-reaction", "1"):
        algo = next_reaction
    else:
        raise ValueError(f"unknown method {method!r} "
                         f"(use 'direct' or 'nrm')")
    rng = random.Random(seed)
    header = net.header()
    rows: List[List[str]] = []
    share = 1.0 / max(1, cycles)
    for cyc in range(cycles):
        state = {"frac": 0.0}

        def prog(frac: float) -> bool:
            if progress is None:
                return True
            return progress((cyc + frac) * share)

        rows.extend(algo(net, rng, prog))
    return header, rows


def write_output(path: str, header: str, rows: List[List[str]]) -> None:
    with open(path, "w", encoding="utf-8") as fh:
        fh.write("\t".join(header.split()) + "\n")
        for row in rows:
            fh.write("\t".join(row) + "\n")
