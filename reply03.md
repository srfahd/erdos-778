# The first corner in the four-link game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the four-link strategy](fourlinks.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), in its **new labels** after 8B/0B.

**Proposition.** In branch A Bob wins against **03**, the move called 08 in the original labels.

## Strategy

The free graph is the twelve-clique without 01, 02, 12, 34, together with the links $1X,2X$. The sum $X$ starts at minus four. Vertices 1,2,3,4 have scores 1,1,3,1 respectively, the others zero. Answer **03 by 13**. In the 62 remaining moves distinguish two possible interruptions.

* On $1X$ take $2X$. Call this round L.
* On 23 take 35. Call this round S.

Use these replies as long as Alice keeps choosing interruptions. Each can happen only once. The rounds are disjoint, so if both occur their order does not affect the subsequent position. At the first other red move use [the terminal table](reply03.py) under the label for the rounds already played. The initial label is a dash.

| Label | Remaining moves | Interruptions available | Terminal rows |
| --- | ---: | --- | ---: |
| – | 62 | L and S | 10 |
| L | 60 | S | 7 |
| S | 60 | L | 15 |
| LS | 58 | none | 8 |

Permute all untouched ordinary vertices. After L one can also exchange 0 and 1. After both rounds 0,1,2 are interchangeable. The checker verifies each generating transposition on the scores and the free graph.

A terminal row gives the label, red edge, blue reply, pair to withdraw, test, images of the test labels starting with zero, and blocks for the other edges. Extend the images to a bijection on the ten vertices remaining after this last withdrawal. Reserve the entire test game. Write $P$ for the sum on the new pair. Use the same coordinates as in [the earlier triangle table](weakmark.md#strategy-on-twelve), keeping the additional coordinate $X$. A block of two characters concedes one edge of that type. A block of four splits the two indicated types. For instance PP concedes the internal edge of $P$ and adds two to its bound. Split the remaining edges by equal type. The [spare rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices) handles a concession or the end of an odd component.

## Tests on ten

The tests 12, 15, 24 come from the [first-move verification](first18.md) and 407, 507 are the [forty-move tests](corner18.md). In all tests Alice plays next. Here are the other three, with the blue demand three at every unlisted vertex.

| Test | Holes | Vertices needing two |
| --- | --- | --- |
| D1 | 01 02 03 12 13 14 34 | 0 1 |
| D2 | 01 02 03 12 13 14 23 34 | 0 1 3 |
| W9 | 01 02 03 12 13 23 34 35 | 0 1 3 |

For W9 the four free edges at 3 give two splits, supplying both blue incidences there. The nine remaining vertices have only triangle 012 missing and need two blue edges at 0 and 1 and three elsewhere. This is exactly the [verified nine](weakmark.md#a-small-auxiliary-game).

For D2 and D1 use the [direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md#verification). The [driver](dlinks.cpp) initializes the slack at each vertex to its free degree minus twice its demand. Run with assertions enabled.

```sh
python3 -B reply03.py
work=$(mktemp -d)
c++ -O3 -std=c++17 dlinks.cpp -o "$work/check"
"$work/check"
```

Both tests must say verified. One run checked 18,445,439 replies with 897,554 cache misses through D2, and 57,512,733 replies with 2,739,521 misses cumulatively through D1.

The table reader checks that every test edge is free and the remaining multiplicities are nonnegative and even after consuming the indicated blocks. For each coordinate the extra charge for a split is the absolute difference between the two incidence counts, valid in both orientations. The reader checks the bounds zero on $P$ and minus four on $X$. At each test vertex it adds the test degree and subtracts twice the guaranteed blue demand, verifying the upper bound three. This suffices by the [withdrawn-pair argument](fourlinks.md#arriving-at-four-links).
