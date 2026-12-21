"""Input file parser.

Refactor of ``GetData`` in ``console.cpp`` / ``CSdiDoc::GetData`` in
``sdiDoc.cpp``.  The file format is the same as the original MFC
program::

    rxn_sp
    3 4                 # M reactions, N species

    initial_parm
    10 0.01             # t_max, output step  (step optional: t_max/100)

    initial_conditions
    A   1e2             # name  initial count   (N lines)
    ...
    end

    rate_constant
    1                   # k_j for each reaction (M values)
    end

    temp_parm           # OPTIONAL: T0  beta (linear temperature ramp)
    298 1

    v_constant          # OPTIONAL: mu Ea per reaction (Arrhenius rates)
    1 30

    reaction
    A -> B              # M reaction strings
    end

The ``end`` markers are optional; blank lines are ignored.
"""

from __future__ import annotations

import re
from typing import List

from .model import DEFAULT_TEMP, Network, Reaction, parse_reaction

_NUMBER = re.compile(r"^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$")


class InputError(Exception):
    """Raised when the input file is malformed."""


def _is_number(tok: str) -> bool:
    return bool(_NUMBER.match(tok))


class _Section:
    """Token collector that mimics the mixed ``>>``/``getline`` reads of
    the C++ parser: numbers may continue onto following lines until an
    ``end`` marker (or a non-numeric line) is met."""

    def __init__(self, lines: List[str], start: int, rest: str) -> None:
        self.lines = lines
        self.i = start          # index of the first unconsumed line
        self.rest = rest        # tokens remaining on the keyword line
        self.hit_end = False

    def take_numbers(self, count: int) -> List[float]:
        """Read up to ``count`` numbers."""
        out: List[float] = []
        toks = self.rest.split()
        while len(out) < count:
            if toks:
                tok = toks.pop(0)
            else:
                if self.i >= len(self.lines):
                    break
                line = self.lines[self.i]
                self.i += 1
                if line.strip().lower() == "end":
                    self.hit_end = True
                    break
                toks = line.split()
                if not toks:
                    continue
                if not _is_number(toks[0]):
                    self.hit_end = True  # non-numeric line stops the section
                    break
                tok = toks.pop(0)
            if not _is_number(tok):
                raise InputError(f"expected a number, found {tok!r}")
            out.append(float(tok))
        self.rest = " ".join(toks)
        return out

    def take_lines(self, count: int) -> List[str]:
        """Read ``count`` non-empty, non-keyword lines (reaction strings)."""
        out: List[str] = []
        keywords = ("rxn_sp", "initial_parm", "initial_conditions",
                    "rate_constant", "temp_parm", "v_constant", "reaction")
        while len(out) < count:
            if self.i >= len(self.lines):
                break
            line = self.lines[self.i]
            self.i += 1
            stripped = line.strip()
            if not stripped:
                continue
            if stripped.lower() == "end":
                self.hit_end = True
                break
            if any(k in stripped for k in keywords):
                break
            out.append(stripped)
        return out


def parse_input(text: str) -> Network:
    """Parse the input file *text* into a :class:`Network`."""
    lines = text.splitlines()
    n_rxn = n_sp = None
    t_max = t_step = None
    species: List[str] = []
    counts: List[float] = []
    rates: List[float] = []
    reactions_txt: List[str] = []
    temp: float | None = None
    hrate: float = 0.0
    arrhenius: List[tuple] = []

    i = 0
    while i < len(lines):
        line = lines[i]
        i += 1
        if "rxn_sp" in line:
            sec = _Section(lines, i, line.split("rxn_sp", 1)[1])
            vals = sec.take_numbers(2)
            i = sec.i
            if len(vals) < 2:
                raise InputError("rxn_sp needs two integers: "
                                 "<#reactions> <#species>")
            n_rxn, n_sp = int(vals[0]), int(vals[1])
            if n_rxn <= 0 or n_sp <= 0:
                raise InputError("rxn_sp: reaction and species counts "
                                 "must be positive")
        elif "initial_parm" in line:
            sec = _Section(lines, i, line.split("initial_parm", 1)[1])
            vals = sec.take_numbers(2)
            i = sec.i
            if not vals:
                raise InputError("initial_parm needs <t_max> [step]")
            t_max = vals[0]
            t_step = vals[1] if len(vals) > 1 else t_max / 100.0
            if t_max <= 0:
                raise InputError("initial_parm: t_max must be positive")
            if t_step <= 0:
                raise InputError("initial_parm: step must be positive")
        elif "initial_conditions" in line:
            sec = _Section(lines, i, line.split("initial_conditions", 1)[1])
            i = sec.i
            pairs = sec.take_lines(10 ** 6)  # until 'end'
            for row in pairs:
                parts = row.split()
                if len(parts) < 2 or not _is_number(parts[1]):
                    raise InputError(
                        f"initial_conditions: expected 'name value', "
                        f"found {row!r}")
                species.append(parts[0])
                counts.append(float(parts[1]))
                if counts[-1] < 0:
                    raise InputError("initial_conditions: counts must be "
                                     "non-negative")
            i = sec.i
        elif "rate_constant" in line:
            sec = _Section(lines, i, line.split("rate_constant", 1)[1])
            rates = sec.take_numbers(10 ** 6)
            i = sec.i
        elif "temp_parm" in line:
            sec = _Section(lines, i, line.split("temp_parm", 1)[1])
            vals = sec.take_numbers(2)
            i = sec.i
            if len(vals) < 2:
                raise InputError("temp_parm needs <T0> <heating rate>")
            temp, hrate = vals
            if temp < 0:
                raise InputError("temp_parm: T0 must be non-negative")
            if hrate < 0:
                raise InputError("temp_parm: heating rate must be "
                                 "non-negative")
        elif "v_constant" in line:
            sec = _Section(lines, i, line.split("v_constant", 1)[1])
            i = sec.i
            rows = sec.take_lines(10 ** 6)
            for row in rows:
                parts = row.split()
                if len(parts) < 2 or not _is_number(parts[0]) \
                        or not _is_number(parts[1]):
                    raise InputError(f"v_constant: expected 'mu Ea', "
                                     f"found {row!r}")
                v, ea = float(parts[0]), float(parts[1])
                if v < 0 or ea < 0:
                    raise InputError("v_constant: mu and Ea must be "
                                     "non-negative")
                arrhenius.append((v, ea))
        elif "reaction" in line:
            sec = _Section(lines, i, line.split("reaction", 1)[1])
            reactions_txt = sec.take_lines(10 ** 6)
            i = sec.i
        # anything else (blank lines, 'end', comments) is skipped

    # ---- validation (same checks as the C++ MatrixEx exceptions) -------
    if n_rxn is None:
        raise InputError("missing 'rxn_sp' section")
    if t_max is None:
        raise InputError("missing 'initial_parm' section")
    if not species:
        raise InputError("missing 'initial_conditions' section")
    if not reactions_txt:
        raise InputError("missing 'reaction' section")
    if len(species) != n_sp:
        raise InputError(f"expected {n_sp} species in initial_conditions, "
                         f"found {len(species)}")
    if len(reactions_txt) != n_rxn:
        raise InputError(f"expected {n_rxn} reactions, found "
                         f"{len(reactions_txt)}")

    use_arrhenius = bool(arrhenius)
    if use_arrhenius and len(arrhenius) != n_rxn:
        raise InputError(f"expected {n_rxn} (mu Ea) rows in v_constant, "
                         f"found {len(arrhenius)}")
    if not use_arrhenius:
        if not rates:
            raise InputError("missing 'rate_constant' section")
        if len(rates) != n_rxn:
            raise InputError(f"expected {n_rxn} rate constants, found "
                             f"{len(rates)}")

    index = {name: k for k, name in enumerate(species)}
    reactions: List[Reaction] = []
    for k, txt in enumerate(reactions_txt):
        try:
            rxn = parse_reaction(txt, index, k)
        except ValueError as exc:
            raise InputError(str(exc)) from exc
        if use_arrhenius:
            v, ea = arrhenius[k]
            rxn.varT = True
            rxn.mu, rxn.energy = v, ea
            rxn.rate = v * (2.718281828459045 ** (-ea / (temp or DEFAULT_TEMP)))
        else:
            rxn.rate = rates[k]
        reactions.append(rxn)

    return Network(
        species=species,
        counts=counts,
        reactions=reactions,
        t_max=t_max,
        t_step=t_step,
        temp=temp if temp is not None else DEFAULT_TEMP,
        hrate=hrate,
    )


def parse_input_file(path: str) -> Network:
    with open(path, "r", encoding="utf-8") as fh:
        return parse_input(fh.read())
