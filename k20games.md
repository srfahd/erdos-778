# Finite games used in the proof for twenty

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

[The proof](win20.md) reduces $K_{20}$ to a marked sixteen, then through games on fourteen and twelve. The Python tables check moves and reductions on these boards. [The full check](check20.sh) verifies **254 input positions** by game search or certificate replay, counting each input once, including separate records that may be isomorphic. All have Alice next. They comprise one on eight vertices, 15 on nine and 238 on ten. The largest has 44 moves left.

Up to relabeling, each game uses a clique on labels starting at 0, with the indicated edges missing. Alice and Bob alternate claiming one free edge until none remain. Read a string of edge labels in successive pairs. Write $S_j$ for the edges $01,02,\ldots,0j$. Slashes separate alternatives.

## Eighteen score comparisons

A red move adds one at each endpoint and blue subtracts one. Bob requires $\max d+\min d\le0$. Initial scores below include all missing edges, with unlisted entries zero. The first game uses eight vertices and the others ten.

| Inputs | Missing edges and initial scores | Free moves |
| --- | --- | ---: |
| [Marked eight](certificates/degree/P8.blue.gz) | None. Add two at 0 | 28 |
| [Q and four H games](win16.md) | Q removes 01. H removes 01/02/12/23. Add one at each missing-edge endpoint and in H also add $2,-2$ at 0,1 | 44 |
| [S, F, P, R](win16.md) | S,F remove $S_3$ and start at $(1,1,-1,1),(3,-1,-1,1)$. P,R remove 010213 and start at $(2,0,1,-1),(2,0,-1,1)$ | 42 |
| [Seven cases](doublecenter.md) $T_k$ | For $2\le k\le8$ remove 01 and both spokes from 0,1 to each label 2 through $k+1$. Start at $(3,-1)$ for even $k$, $(2,0)$ for odd $k$ | $44-2k$ |
| [Final C](checkcenters.sh) | Remove 0102031214. Start at $(1,-1,0,1,1)$ | 40 |

## 236 fixed degree requirements

Bob needs at least three new blue incidences at every vertex unless specified. In the last column a list of labels means each needs two instead. The order is ten unless the row says nine.

| Inputs | Missing edges or construction | Free moves | Exceptions |
| --- | --- | ---: | --- |
| [4 C](make16.cpp) | 010212/010213/030412/010203 | 42 | None |
| [8 on nine](center14.cpp) | $S_3$ plus 04/12/23/13/14/24/34/45 | 32 | 012 |
| [2 four](center14.cpp) | $S_4$ plus 1213/1234 | 39 | 0 |
| [2 high](center14.cpp) | $S_4$ plus 13/15 | 40 | 01 and four at 2 |
| [6 seven-spoke](hseven.cpp) | $S_5$ plus 1223/1226/1626/1667/1617/6778 | 38 | 05 |
| [7 mobile](mobile.cpp) | On nine remove 0102 or 0123. Join vertex 9 only to 13/03/12/01 or 01/02/04 respectively | 36 | Zero at vertex 9 |
| [2 on nine](u9.cpp) | 12 / none | 35 / 36 | None / four at 0 |
| [5 on nine](holes19.cpp) | 0102 or 0123 | 34 | 0/1/34 or 0/4 respectively |
| [2 paths](holes19.cpp) | $S_5$ plus 1223/6778 | 38 | 05 |
| [6 earlier](first18.md) | 010313141645 plus 12/15/24/25/26/27 | 38 | 1 |
| [2 earlier](six18.cpp) | 01071445 plus 04/05 | 40 | None |
| [8 five-hole](fiveholes.md#reproduction) | The eight explicit five-edge strings in [the driver](check20.sh) | 40 | None |
| [1 reduction](reduced10.cpp) | 0102031213 | 40 | 4 |
| [1 corner](early18.cpp) | All six edges within 0123, plus 14 | 38 | 12 |
| [180 diamond codes](diamond12.txt) | [Each code](diamond12.md#verification) removes all six edges within 0123, one further edge and specified spokes at 0 and 1 | 26–38 | Half free degree at 0,1. Two at 2,3. Subtract one for each coded blue spoke at every other leaf |

The diamond counts for 26, 28, 30, 32, 34, 36 and 38 free moves are 20, 64, 50, 24, 16, 4 and 2. Run `sh check20.sh` with assertions enabled to reproduce the reductions and verify all games.

## Timed reproduction of the submitted revision

From a clone containing the [submitted commit](https://github.com/srfahd/erdos-778/tree/28150377b90b1e9ffbd2c059e3d1c9bf11091264), export the files and run [the timing wrapper](time20.py). Each timestamp is elapsed wall time at receipt of a line, so buffering can delay intermediate messages. The final status is the exit code of the unmodified `sh check20.sh`.

```sh
set -eu
rev=28150377b90b1e9ffbd2c059e3d1c9bf11091264
wrapper="$PWD/time20.py"
work=$(mktemp -d)
git archive "$rev" | tar -xf - -C "$work"
(cd "$work" && python3 -B "$wrapper" "$rev") > timing20.txt
tail -n 3 timing20.txt
```
