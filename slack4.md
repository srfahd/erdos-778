# Four units of slack in an exterior game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [even multiset game](exterior.md#1-an-even-multiset-game) for the degree comparison in [Erdős 778(iii)](https://www.erdosproblems.com/778). Each move is an unordered pair of coordinates, possibly the same coordinate twice. Its incidence vector has sum two, counting a loop twice. Alice moves first on an even multiset. Bob needs the sum of red vectors minus the sum of blue vectors to be bounded above by a given integral vector $h$.

**Theorem.** Suppose $h$ has coordinate sum four. Delete two copies of the same type as often as possible. Bob wins if and only if either a fixed pairing succeeds or, up to renaming coordinates and discarding unused coordinates of bound zero, the remaining instance is one of these three.

| Bounds, starting at coordinate 0 | Remaining types |
| --- | --- |
| 2, 1, 1, 0 | 00, 01, 02, 12, 13, 23 |
| 1, 1, 1, 1 | 01, 02, 03, 12, 13, 23 |
| 1, 1, 1, 1, 0 | 01, 02, 03, 12, 14, 24 |

Each row admits adaptive play and rules out all fixed pairings. A fixed pairing answers the first move in any pair with the other move.

## Cancellation and parity

Deleting two identical vectors preserves the winner. For one direction Bob can split these moves. For the other, simulate his strategy on the larger multiset. If it calls for one deleted copy, let Alice take the other in the simulation. Continue with the new simulated blue move. This never requires an extra real turn and changes no net score. If the copies remain at the end, playing them out also contributes zero.

Fixed pairing feasibility is also unchanged. A split of two vectors $a,b$ costs $|a-b|$ coordinatewise. Summing these costs gives the exact coordinatewise upper bounds, since each coordinate may be tested with its own choice of orientations. If two identical copies have different partners, pair the copies together and put their partners together. The triangle inequality precludes an increase in cost.

For each coordinate round $h$ down, if necessary, to the parity of the number of remaining incidences there. The final score has that parity. The new sum is even. A negative coordinate rules out a win, since Alice can repeatedly choose a move maximizing that coordinate among those remaining. For sum zero Bob must always answer with an identical type to restore nonnegative bounds. For sum two the [earlier theorem](exterior.md#1-an-even-multiset-game) shows fixed pairings suffice. It remains to examine sum four with all parities correct.

## At most six active coordinates

Draw the remaining distinct types as a simple graph with at most one loop at each vertex. Call a vertex zero if its bound is zero.

1. There is no edge between zeros, including a loop. Opening it would require an identical response to keep every residual bound nonnegative.
2. Each positive vertex $v$ has at most $h_v$ zero neighbors. Alice can play the edges from $v$ to these neighbors one by one. Each reply must meet the chosen zero. It cannot meet another zero by step 1, or $v$ because the edge just played was unique. Each round reduces the bound at $v$ by one and leaves the other zero neighbors untouched.
3. Every nonisolated zero has even degree at least two by parity. There are at most four incidences between positives and zeros by step 2. Thus at most two nonisolated zeros remain, besides at most four positive vertices.

## Finite proof

The [enumerator](h4.py) takes the five partitions of four as the positive bounds and adds zero, one or two active zeros. It enumerates even subsets of the allowed edges, checks parity and the restrictions above, and keeps one representative under permutations preserving the bounds. There are 101 instances.

For adaptive play test every opening $a$ for an answer $b$ with a winning child on the two fewer moves and bounds $h-a+b$. For fixed pairing take the first remaining vector $a$ and try every mate $b$ with bounds $h-|a-b|$. Negative coordinates lose, and an empty multiset with nonnegative bounds wins. These recurrences are exact by induction. Of the 101 cases, 26 have fixed pairings, 72 lose under adaptive play and the three displayed cases require adaptation. In those three cases each of the three fixed splits between distinct vectors costs at least two in total, already exceeding the available four.

Run `python3 -B h4.py`. The output gives the three exceptional instances and the counts.
