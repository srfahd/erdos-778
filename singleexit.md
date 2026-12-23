# One early move in the core

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Start after the blue edge $uv$ in the [sixteen-link positions](rowlimit.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider **313 and 215**, one in each of the two stars. Keep the labels of that proof. A row is the pair of links $uz,vz$ for one core leaf $z$.

**Proposition.** Alice can win if, on her first eight turns after $uv$, Bob answers every opening of a fresh row by its mate, except that he may once play any free core edge instead. He may choose the turn and the edge adaptively. All later play is unrestricted. In particular Bob cannot split seven rows and decide on the eighth whether to play in the core.

Alice opens each row once, in any order, choosing four of her eight links at each of $u,v$. These choices can all be prescribed before the first move. The hypotheses keep each new row free until its opening. Both outside vertices start at $-2$ and have four red links each, so their final scores are at least $-2$ whatever happens to an unplayed link.

Without the exception the core is unchanged. With the exception there is a row $q$ whose first link is red and whose other link is still free. Add one to the current score of $q$ and retain a single free move adding one or minus one at $q$ according to its color. Both outside scores already have the required lower bound. Every other row cancels at its core leaf. Include Bob's chosen blue edge in the core. In either case Alice plays next.

The [reader](singleexit.cpp) applies the two [red objectives](rowlimit.md#red-objectives) with threshold four or six. It allows up to three unrestricted rounds before Alice commits after a red move. At each step the single, if present, is a legal move on either turn. In the [margin reader](replay15.cpp) this move is recognized by the opposite parity of the score and the remaining ordinary degree, since final scores are even. The same test applies to the margins because all lower bounds are even. Contracting a pair keeps the parity of the number of singles, with two identical incidences split off as usual.

Run with assertions enabled in the repository root.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 singleexit.cpp -o "$work/check"
"$work/check"
```

The columns count positions first verified by allowing the indicated number of extra rounds. Each total includes the case without any exception.

| Case | Zero | One | Two | Three | Total | Fixed replies |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 313 | 219 | 0 | 6 | 0 | 225 | 818,197 |
| 215 | 216 | 19 | 0 | 6 | 241 | 2,943,498 |

The [earlier obstruction](rowlimit.md) allows arbitrary link replies while forbidding every early move in the core. The two results do not address strategies that combine both freedoms.
