# Documentation index

This folder documents the browser edition of the Gillespie simulator in the
parent directory. It describes the algorithms, the code design and every
class/function in the JavaScript source.

| Document | Contents |
|----------|----------|
| [algorithms.md](algorithms.md) | The mathematics: propensity functions, Gillespie direct method, Gibson–Bruck next reaction method, averaging, and the seeded RNG. |
| [architecture.md](architecture.md) | Code structure, module responsibilities, data flow, async execution and error handling. |
| [api-reference.md](api-reference.md) | Class and function reference for every module, with parameters and return values. |
| [input-format.md](input-format.md) | Specification of the plain-text input file format (identical to the original program). |
| [index.html](index.html) | A formatted, self-contained help page you can open directly in a browser (linked as **Help** in the app). |

## Start here

* **Users:** open [index.html](index.html) in a browser, or read
  [input-format.md](input-format.md) for the file syntax.
* **Developers:** read [architecture.md](architecture.md), then
  [api-reference.md](api-reference.md); the mathematical background is in
  [algorithms.md](algorithms.md).

All simulation code is a direct JavaScript port of the Python modules in
`../gillespie/`, with the same seeded random number generator, so results are
reproducible and match the original program exactly.
