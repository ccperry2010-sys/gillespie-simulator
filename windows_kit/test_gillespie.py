"""Smoke tests for the Gillespie / Next Reaction refactor.

Run with:  python3 test_gillespie.py
"""

import math
import random
import statistics
import sys

from gillespie.parser import parse_input, InputError
from gillespie.ssa import gillespie_direct, next_reaction, run_simulation
from gillespie.average import load_runs, average_runs

SAMPLE = """
rxn_sp
2 2

initial_parm
5 0.1
end

initial_conditions
A  100
B  0
end

rate_constant
1
0.5
end

reaction
A -> B
B -> A
end
"""


def test_parse():
    net = parse_input(SAMPLE)
    assert net.n_reactions == 2 and net.n_species == 2
    assert net.t_max == 5 and net.t_step == 0.1
    assert net.species == ["A", "B"]
    assert net.counts == [100.0, 0.0]
    assert [r.rate for r in net.reactions] == [1.0, 0.5]
    assert net.reactions[0].left == [(0, 1)]
    assert net.reactions[0].right == [(1, 1)]
    g = net.dependency_graph()
    # each reaction affects the other (A and B on both sides)
    assert g[0] == [0, 1] and g[1] == [1, 0]
    print("parse: OK")


def test_propensity():
    net = parse_input(SAMPLE)
    r2 = net.reactions[0]
    assert r2.propensity([10, 0], 298) == 10      # first order
    assert r2.propensity([0, 0], 298) == 0        # nothing to react
    # second order: x(x-1)/2
    r2.left = [(0, 2)]
    assert r2.propensity([10, 0], 298) == 45
    assert r2.propensity([1, 0], 298) == 0
    # third order: x(x-1)(x-2)/6
    r2.left = [(0, 3)]
    assert r2.propensity([10, 0], 298) == 120
    print("propensity: OK")


def _mean_final(path):
    _, runs = load_runs(path)
    avg, _ = average_runs(runs)
    return avg[-1]  # last time point


def test_algorithms_agree(tmp="test_results.txt"):
    import os
    from gillespie.ssa import write_output
    net = parse_input(SAMPLE)
    rows_out = []
    for method in ("direct", "nrm"):
        header, rows = run_simulation(net, cycles=300, method=method,
                                      seed=7)
        write_output(tmp, header, rows)
        rows_out.append(_mean_final(tmp))
    os.remove(tmp)
    # A/B <-> equilibrium ~ 2/3 of 100 A-equivalents each:
    # k1=1, k2=0.5 -> A_eq = 100*0.5/1.5 ~ 33.3, B_eq ~ 66.7
    direct, nrm = rows_out
    for da, na in zip(direct[2:], nrm[2:]):
        assert abs(da - na) < 6, f"methods disagree: {da} vs {na}"
    assert abs(direct[2] - 33.3) < 6, f"A_eq wrong: {direct[2]}"
    assert abs(direct[4] - 66.7) < 6, f"B_eq wrong: {direct[4]}"
    print("algorithms agree + equilibrium: OK")


def test_fractional_coefficients():
    frac = """
    rxn_sp
    1 2

    initial_parm
    4 0.1
    end

    initial_conditions
    A  100
    B  0
    end

    rate_constant
    1
    end

    reaction
    0.5 A -> B
    end
    """
    net = parse_input(frac)
    r = net.reactions[0]
    assert r.frac and r.left == [(0, 0.5)]
    # power-law propensity: k * x^0.5
    assert abs(r.propensity([100, 0], 298) - 10.0) < 1e-9
    assert r.propensity([0.2, 0], 298) == 0.0   # not enough material
    # firing consumes 0.5 molecules of A
    x = [1.0, 0.0]
    assert r.apply(x) and abs(x[0] - 0.5) < 1e-12 and x[1] == 1.0
    # exactly enough material (x == c = 0.5) can still fire once
    assert r.apply(x) and abs(x[0]) < 1e-12 and x[1] == 2.0
    assert not r.apply(x)   # 0 < 0.5 -> not enough material

    # run the stochastic simulation
    header, rows = run_simulation(net, cycles=200, method="direct", seed=5)
    # invariant A + 0.5*B = 100 holds exactly in every recorded state
    # (each firing consumes 0.5 A and produces 1 B)
    for row in rows:
        assert abs(float(row[2]) + 0.5 * float(row[3]) - 100.0) < 1e-6
    # final state of the last cycle: A has decayed
    # (mean-field dA/dt = -0.5*sqrt(A) gives A(4) ~= 81)
    a_end, b_end = float(rows[-1][2]), float(rows[-1][3])
    assert a_end < 85.0, a_end
    assert b_end > 30.0, b_end

    # parsing variants: 0.5*A, 2.5A
    net2 = parse_input(frac.replace("0.5 A -> B", "0.5*A + 2.5B -> C")
                       .replace("1 2", "1 3")
                       .replace("B  0", "B  0\nC  0"))
    assert net2.reactions[0].left == [(0, 0.5), (1, 2.5)]
    assert net2.reactions[0].frac
    print("fractional coefficients: OK")


def test_second_order_and_errors():
    sample2 = SAMPLE.replace("A -> B\nB -> A",
                             "2A -> B\nB -> A")
    net = parse_input(sample2)
    header, rows = run_simulation(net, cycles=20, method="nrm", seed=3)
    assert len(rows) == 20 * 51  # grid 0..5 step 0.1 -> 51 points/cycle
    for bad in (SAMPLE.replace("B  0", "B  0\nZ  0"),
                SAMPLE.replace("5 0.1", "-5 0.1"),
                SAMPLE.replace("A -> B", "A B")):
        try:
            parse_input(bad)
        except InputError:
            pass
        else:
            raise AssertionError(f"bad input not rejected: {bad!r}")
    print("second order + input validation: OK")


if __name__ == "__main__":
    test_parse()
    test_propensity()
    test_algorithms_agree()
    test_fractional_coefficients()
    test_second_order_and_errors()
    print("ALL TESTS PASSED")
