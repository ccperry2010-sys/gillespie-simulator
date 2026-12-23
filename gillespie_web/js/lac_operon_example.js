/* Built-in lac operon example for the browser app.
 *
 * 78 reaction channels and 68 species:
 *   - LacI repressor / allolactose inducer regulation of the operator (Op)
 *   - a 55-step CONSECUTIVE transcription elongation chain
 *     (T1 -> T2 -> ... -> T56) before mRNA release
 *   - translation of lacZ / lacY / lacA and lactose uptake/metabolism
 *
 * Stored as a script (not fetched) so the app works from file:// URLs.
 */
(function (global) {
  'use strict';
  global.GA = global.GA || {};
  global.GA.LAC_OPERON_EXAMPLE = `rxn_sp
78 68

initial_parm
100 0.25
end

initial_conditions
DNA	1
Op	1
LacI	20
ROp	0
RI	0
I	0
mRNA	0
LacZ	0
LacY	0
LacA	0
Lext	500
L	0
T1	0
T2	0
T3	0
T4	0
T5	0
T6	0
T7	0
T8	0
T9	0
T10	0
T11	0
T12	0
T13	0
T14	0
T15	0
T16	0
T17	0
T18	0
T19	0
T20	0
T21	0
T22	0
T23	0
T24	0
T25	0
T26	0
T27	0
T28	0
T29	0
T30	0
T31	0
T32	0
T33	0
T34	0
T35	0
T36	0
T37	0
T38	0
T39	0
T40	0
T41	0
T42	0
T43	0
T44	0
T45	0
T46	0
T47	0
T48	0
T49	0
T50	0
T51	0
T52	0
T53	0
T54	0
T55	0
T56	0
end

rate_constant
0.5
0.02
0.05
0.2
0.02
0.05
0.01
0.01
0.02
0.8
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
2.0
0.05
0.3
0.2
0.1
0.01
0.02
0.02
0.2
0.005
0.002
0.01
0.05
end

reaction
0 -> LacI
LacI -> 0
LacI + Op -> ROp
ROp -> LacI + Op
LacI + I -> RI
RI -> LacI + I
ROp + I -> RI + Op
RI -> 0
I -> 0
DNA + Op -> T1 + Op
T1 -> T2
T2 -> T3
T3 -> T4
T4 -> T5
T5 -> T6
T6 -> T7
T7 -> T8
T8 -> T9
T9 -> T10
T10 -> T11
T11 -> T12
T12 -> T13
T13 -> T14
T14 -> T15
T15 -> T16
T16 -> T17
T17 -> T18
T18 -> T19
T19 -> T20
T20 -> T21
T21 -> T22
T22 -> T23
T23 -> T24
T24 -> T25
T25 -> T26
T26 -> T27
T27 -> T28
T28 -> T29
T29 -> T30
T30 -> T31
T31 -> T32
T32 -> T33
T33 -> T34
T34 -> T35
T35 -> T36
T36 -> T37
T37 -> T38
T38 -> T39
T39 -> T40
T40 -> T41
T41 -> T42
T42 -> T43
T43 -> T44
T44 -> T45
T45 -> T46
T46 -> T47
T47 -> T48
T48 -> T49
T49 -> T50
T50 -> T51
T51 -> T52
T52 -> T53
T53 -> T54
T54 -> T55
T55 -> T56
T56 -> DNA + mRNA
mRNA -> 0
mRNA -> mRNA + LacZ
mRNA -> mRNA + LacY
mRNA -> mRNA + LacA
LacZ -> 0
LacY -> 0
LacA -> 0
0 -> Lext
Lext -> 0
LacY + Lext -> LacY + L
LacZ + L -> LacZ + I
L -> 0
end`;
})(typeof window !== 'undefined' ? window : globalThis);
