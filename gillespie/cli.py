"""Command line interface.

Refactor of the ``console.cpp`` entry point of the original MFC
project.  Examples::

    # classic Gillespie direct method, 10 runs, averaged output
    python run_gillespie.py run testdata.txt results.txt \
        --method direct --cycles 10 --seed 42 --average

    # Gibson-Bruck next reaction method
    python run_gillespie.py run testdata.txt results.txt --method nrm

    # average an existing results file
    python run_gillespie.py average results.txt results_avg.txt

Running with no arguments starts the GUI.
"""

from __future__ import annotations

import argparse
import os
import sys
import time

from .average import average_runs, load_runs, write_average
from .parser import InputError, parse_input_file
from .ssa import run_simulation, write_output


def _do_run(args) -> int:
    try:
        net = parse_input_file(args.input)
    except (InputError, OSError, ValueError) as exc:
        print(f"error: input file: {exc}", file=sys.stderr)
        return 2

    print(f"reactions   : {net.n_reactions}")
    print(f"species     : {', '.join(net.species)}")
    print(f"t_max / step: {net.t_max:g} / {net.t_step:g}")
    if net.t_step > net.t_max / 20:
        print(f"warning: the output step ({net.t_step:g}) is coarse and "
              f"will not resolve the dynamics; use --step (e.g. "
              f"--step {net.t_max / 200:g}) for a smooth decay curve")
    print(f"method      : {args.method}")
    print(f"cycles      : {args.cycles}")
    print(f"seed        : {args.seed}")

    last = {"t": 0.0}

    def progress(frac: float) -> bool:
        pct = int(frac * 100)
        if pct >= last["t"] + 5:
            last["t"] = pct
            print(f"  ... {pct}%")
        return True

    started = time.time()
    header, rows = run_simulation(net, cycles=args.cycles,
                                  method=args.method, seed=args.seed,
                                  step=args.step, progress=progress)
    write_output(args.output, header, rows)
    print(f"wrote {len(rows)} rows to {args.output} "
          f"({time.time() - started:.2f}s)")

    if args.average:
        out = args.average if isinstance(args.average, str) \
            else _default_avg_path(args.output)
        try:
            _, runs = load_runs(args.output)
            avg, _ = average_runs(runs)
            write_average(out, header, avg, net.n_species)
            print(f"wrote averaged results to {out}")
        except (OSError, ValueError) as exc:
            print(f"error: averaging failed: {exc}", file=sys.stderr)
            return 3
    return 0


def _default_avg_path(output: str) -> str:
    root, ext = os.path.splitext(output)
    return root + "_avg" + (ext or ".txt")


def _do_average(args) -> int:
    try:
        header, runs = load_runs(args.input)
        avg, ncols = average_runs(runs)
        write_average(args.output, header, avg, ncols - 2)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    print(f"averaged {len(runs)} cycles -> {args.output}")
    return 0


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        prog="run_gillespie",
        description="Stochastic simulation of chemical reaction networks "
                    "(Gillespie direct method and Gibson-Bruck next "
                    "reaction method). Refactored from the original MFC "
                    "C++ program. Run without arguments to start the GUI.")
    sub = parser.add_subparsers(dest="command")

    p_run = sub.add_parser("run", help="run a simulation from an input file")
    p_run.add_argument("input", help="input file (e.g. testdata.txt)")
    p_run.add_argument("output", help="results file (tab separated)")
    p_run.add_argument("--method", default="direct",
                       choices=["direct", "nrm"],
                       help="direct = Gillespie direct method, "
                            "nrm = Gibson-Bruck next reaction method "
                            "(default: direct)")
    p_run.add_argument("--cycles", type=int, default=1,
                       help="number of Monte-Carlo runs (default 1)")
    p_run.add_argument("--seed", type=int, default=0,
                       help="random seed (default 0)")
    p_run.add_argument("--step", type=float, default=None, metavar="DT",
                       help="override the output time step from the "
                            "input file (e.g. --step 0.05 for a smooth "
                            "decay curve)")
    p_run.add_argument("--average", nargs="?", const=True, default=None,
                       metavar="FILE",
                       help="also write cycle-averaged results "
                            "(default name: <output>_avg.txt)")

    p_avg = sub.add_parser("average",
                           help="average an existing results file")
    p_avg.add_argument("input", help="results file with one or more cycles")
    p_avg.add_argument("output", help="averaged output file")

    args = parser.parse_args(argv)
    if args.command == "run":
        return _do_run(args)
    if args.command == "average":
        return _do_average(args)
    # no subcommand -> start the GUI
    from .gui import run_gui
    return run_gui()


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
