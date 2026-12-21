"""Reaction network model.

Python refactor of the MFC C++ classes ``Reaction`` (Reaction.cpp/h),
``DrReaction`` (DrReaction.cpp/h), ``DrData`` (DrData.cpp/h) and
``TrData`` (TrData.cpp/h).

A network holds the species names, the initial molecule counts, the
reactions and the run parameters (t_max, output step, temperature
ramp).  It provides the propensity calculation and the dependency
graph used by the Gibson-Bruck next reaction method.
"""

from __future__ import annotations

import math
from dataclasses import dataclass, field
from typing import Dict, List, Sequence, Tuple

# Type of one side of a reaction: list of (species index, stoichiometric
# coeff).  Coefficients may be fractional (e.g. 0.5).
StoichSide = List[Tuple[int, float]]

DEFAULT_TEMP = 298.0  # same default as DrReaction/TrData in the C++ code


@dataclass
class Reaction:
    """One reaction channel (refactor of ``Reaction`` / ``DrReaction``)."""

    index: int
    left: StoichSide = field(default_factory=list)
    right: StoichSide = field(default_factory=list)
    #: rate constant ("rate_constant" section) used when varT is False
    rate: float = 1.0
    #: Arrhenius pre-exponential factor ("v_constant" section)
    mu: float | None = None
    #: Arrhenius activation energy ("v_constant" section)
    energy: float | None = None
    #: True when the rate follows Arrhenius k = mu * exp(-Ea / T)
    varT: bool = False
    #: True when any reactant coefficient is non-integer (power-law
    #: propensity a = k * prod x^c instead of the combinatorial one)
    frac: bool = field(default=False, init=False)
    #: raw text of the reaction, for display
    label: str = ""

    def __post_init__(self) -> None:
        self.frac = any(c != int(c) for _, c in self.left)

    # ------------------------------------------------------------------
    def rate_constant(self, temp: float) -> float:
        """Rate constant at the given temperature."""
        if self.varT and self.mu is not None:
            return self.mu * math.exp(-self.energy / temp)  # same as GetData()
        return self.rate

    def propensity(self, x: Sequence[float], temp: float) -> float:
        """Propensity function a_j (refactor of ``Reaction::get_AM``).

        * Integer coefficients (mass-action): the combinatorial factor
          is the falling factorial  x (x-1) ... (x-c+1) / c!  (the C++
          ``calc_XN``; the loop there carried a known bug for c >= 3,
          the closed form used here is the standard, correct one).
        * Fractional coefficients (e.g. ``0.5 A -> B``): the power-law
          generalisation  a = k * prod x^c  is used.
        A coefficient of 0 (or an empty left side) contributes a factor
        of 1, i.e. a constant (zeroth order) propensity.
        """
        a = self.rate_constant(temp)
        for sp, coeff in self.left:
            if coeff == 0:
                continue
            a *= self._factor(x[sp], coeff)
        return a

    def _factor(self, xi: float, c: float) -> float:
        """Concentration factor of one reactant of order ``c``."""
        if xi < c:  # not enough material -> reaction impossible
            return 0.0
        if self.frac:
            return xi ** c
        num = 1.0
        for k in range(int(c)):
            num *= xi - k
        return num / math.factorial(int(c))

    def affects_species(self) -> set:
        """Species on either side (refactor of ``Reaction::add_set``)."""
        s = {sp for sp, _ in self.left}
        s.update(sp for sp, _ in self.right)
        return s

    def depends_species(self) -> set:
        """Reactant species only (refactor of ``Reaction::getDepends``)."""
        return {sp for sp, _ in self.left}

    def apply(self, x: List[float]) -> bool:
        """Fire the reaction on state vector ``x`` in place.

        Refactor of ``Reaction::change_X``: the state is only changed
        when every reactant species has enough material (count >= its
        stoichiometric coefficient), which also keeps fractional
        coefficients from driving a count negative.
        """
        if any(x[sp] < c for sp, c in self.left if c != 0):
            return False
        for sp, c in self.left:
            x[sp] -= 1 if c == 0 else c  # coeff 0 decrements by one, as in C++
        for sp, c in self.right:
            x[sp] += c
        return True

    def __str__(self) -> str:  # pragma: no cover - cosmetics
        return self.label or "reaction"


_FACTORIAL = [math.factorial(i) for i in range(16)]


class Network:
    """Container for everything one simulation run needs.

    Refactor of ``DrData`` / ``TrData``.
    """

    def __init__(
        self,
        species: List[str],
        counts: List[float],
        reactions: List[Reaction],
        t_max: float,
        t_step: float,
        temp: float = DEFAULT_TEMP,
        hrate: float = 0.0,
    ) -> None:
        self.species = species
        self.counts = counts
        self.reactions = reactions
        self.t_max = t_max
        self.t_step = t_step
        self.temp = temp      # current (initial) temperature T0
        self.hrate = hrate    # heating rate beta

    # ------------------------------------------------------------------
    @property
    def n_reactions(self) -> int:
        return len(self.reactions)

    @property
    def n_species(self) -> int:
        return len(self.species)

    def temp_at(self, t: float) -> float:
        """Temperature of the (optional) linear ramp at time t."""
        return self.temp + self.hrate * t

    def propensities(self, x: Sequence[float], temp: float) -> List[float]:
        """Refactor of ``TrData::add_AM``."""
        return [r.propensity(x, temp) for r in self.reactions]

    def dependency_graph(self) -> List[List[int]]:
        """Refactor of ``TrData::add_set`` / ``NextReaction::Build``.

        ``graph[mu]`` lists every reaction whose *reactant* species
        overlaps the *affected* (reactant or product) species of
        ``mu``.  The fired reaction itself is always the first entry,
        exactly like the C++ code.
        """
        graph: List[List[int]] = []
        affects = [r.affects_species() for r in self.reactions]
        depends = [r.depends_species() for r in self.reactions]
        for mu in range(self.n_reactions):
            edges = [mu]
            for j in range(self.n_reactions):
                if j != mu and affects[mu] & depends[j]:
                    edges.append(j)
            graph.append(edges)
        return graph

    # ------------------------------------------------------------------
    def header(self) -> str:
        """Output header (refactor of ``DrData::names``)."""
        return "\t".join(["time", "temp"] + self.species)

    def copy_counts(self) -> List[float]:
        return list(self.counts)


def parse_side(text: str, index: Dict[str, int], where: str) -> StoichSide:
    """Parse one side of a reaction string, e.g. ``"2*A + B"``.

    Refactor of ``Reaction::parseRxn``.  Supports ``A``, ``2*A``,
    ``2A`` and fractional ``0.5*A`` / ``0.5A`` / ``1.5 B`` notations;
    an empty side or ``0`` denotes no species.
    """
    import re

    side: StoichSide = []
    text = text.strip()
    if not text or text == "0":
        return side
    num = r"(?:\d+(?:\.\d*)?|\.\d+)"
    for term in text.split("+"):
        term = term.strip()
        if not term or term == "0":
            continue
        m = re.fullmatch(
            rf"(?:({num})\s*\*\s*)?(?:({num})\s*)?([A-Za-z_]\w*)", term)
        if not m:
            raise ValueError(f"cannot parse term {term!r} in {where}")
        mult_s, prefix_s, name = m.groups()
        coeff = float(mult_s or prefix_s or 1)
        if coeff == int(coeff):
            coeff = int(coeff)  # keep exact integers for mass action
        if name not in index:
            raise ValueError(f"unknown species {name!r} in {where} "
                             f"(known species: {', '.join(index)})")
        if coeff <= 0:
            raise ValueError(f"non-positive stoichiometry {coeff} in {where}")
        side.append((index[name], coeff))
    return side


def parse_reaction(text: str, index: Dict[str, int], idx: int) -> Reaction:
    """Parse ``"A -> B"`` style strings (refactor of ``Reaction::parse``)."""
    if "->" not in text:
        raise ValueError(f"reaction #{idx} {text!r} is missing '->'")
    left_s, right_s = text.split("->", 1)
    left = parse_side(left_s, index, f"reaction #{idx} left side")
    right = parse_side(right_s, index, f"reaction #{idx} right side")
    return Reaction(index=idx, left=left, right=right, label=text.strip())
