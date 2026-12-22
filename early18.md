# Changing the answer to 18 in the 46 branch

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the uniform reduction](pad18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** At order eighteen, after

```text
01/02 13/14 03/23 15/45 46/16 17/57 18
```

Bob wins by playing **2B**, with B fresh. This avoids all ten uses of W10 and both uses of D10 below 18/12 in [the earlier table](reply46two.txt).

## The 64 available moves

Withdraw 46, 57, 2B together, using one coordinate per pair. Concede 47 to Alice. The pair sums are now zero, zero and minus four. Split equal unordered coordinate types, leaving one move for each odd multiplicity. Call the sum at 2B $X$. Relabel the survivors in order 1,0,3,8,9,A,C,D,E,F,G,H starting at zero. What remains is the complete graph on twelve except 01, 02, 12 and 03, and two links $1X,2X$. The scores at 0,1,2,3 are 3,1,1,1. All other clique scores vanish.

As in [the four-link argument](fourlinks.md#arriving-at-four-links), keep $X$ at most minus four and require scores at most three throughout the twelve except on a further pair of nonpositive sum. For the concession, pairs and the auxiliary games below use [interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices). In particular $X$ starts **at its bound**. The checker stores its excess above this bound.

## Choice of replies

In the opening O the vertices 1,2 are interchangeable. As always permute the untouched ordinary vertices. Apply these rules.

| First red up to symmetry | Blue | Next table |
| --- | --- | --- |
| 04 | 05 | S |
| $1X$ | $2X$ | L |
| 13 | $2X$ | R |
| Any other | See O | Terminal |

Table O covers 52 moves directly. In S the symmetry of 1,2 survives. In L and R distinguish them. S and L each cover all 62 possible next moves and R covers all but 23. The [29 terminal rows](early18.py) list the table, red move, blue reply, pair to withdraw, test identifier and images of test vertices starting at zero. Extend any partial relabeling using the unused vertices arbitrarily.

Reserve the test game on ten. The identifiers 12, 15, 24 refer to [the first-move tests](first18.md), 407 to [0407](corner18.md), 101 to [D1](reply03.md) and 202 to [E2](reply13.md). Use one new coordinate $P$ for the sum on the last pair. In the remaining edges, make all equal-type splits, leaving at most six moves of distinct types. To check this auxiliary game start with the slacks from each upper bound, accounting in advance for the largest contributions allowed by the reserved test. Each red edge decreases the slacks at its endpoints by one, each blue increases them by one. Count both ends of a loop at $P$. The checker requires a blue reply to every possible red move when any move remains, ending with all slacks nonnegative. It may discard intermediate states with negative slack. No failure of that sufficient test is used here.

## The last choice in R

After 13 and the blue link at 2, answer 23 by 45 and withdraw 45. Their sum is minus two. Split the two crossings to each survivor. Label the survivors consecutively, preserving order. The ten now lack the six edges within 0123. Their scores at these four vertices are 3, 2, 1, 3. All other scores vanish. The last link is $1X$ and the sum at $X$ is minus five.

Split $1X$ with 14, using the new labels. The sum at $X$ stays at most minus four and 1 still has score two. Vertex 4 has score at most one. On the remaining 38 edges Bob needs two blue incidences at 1 and 2, and three at the rest. The [driver](early18.cpp) uses [direct verification](tenof12.md#direct-verification) with [fixed storage](first18.md#verification).

```sh
python3 -B early18.py
work=$(mktemp -d)
c++ -O3 -std=c++17 early18.cpp -o "$work/early"
"$work/early"
```

Keep assertions enabled. The last test verified 78,996,172 replies with 3,699,783 cache misses from an empty cache. For the other tests follow the references above.
