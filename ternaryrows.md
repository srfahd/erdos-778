# Excluding three possible defects

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) with a positive even number of free edges. Suppose Bob can force a strict win as second player but cannot force a heavy win as first player. Let $D$ consist of all possible locations of the negative vertex in light colorings.

**Theorem.** The set $D$ cannot have size three.

Suppose it does. By [the connectivity theorem](connected.md) and [the three-defect reduction](threecover.md), the entire active graph is bipartite with one part $D$, the three centers. Call the vertices in its other part rows. Each row has degree two and initial score zero, or degree three and initial score one or minus one. Isolates have score zero.

Every move changes the sum on each side by one unit of the same sign. Hence in every complete play each side finishes with its initial sum. A light coloring exists, so the center sum is minus two and the row sum is zero. There are equally many degree-three rows of each sign. Write $t$ for their number of each sign. By [the degree-two theorem](subdivision.md) we can take $t\ge1$.

## Keeping a bounded number of rows

For any $1\le k\le t$, keep $k$ degree-three rows of each sign. Match the other degree-three rows across the two signs. For each match, omit a pair of edges at each center, one to each of the two rows. Also pair up the edges to degree-two rows separately at each center, omitting all pairs and keeping at most one unpaired edge per center as a single move affecting just that center. Call these single moves stubs. Their number $q$ is zero or two by parity.

Use [projection by split pairs](contraction.md#removing-pairs) on the two second-player strategies. In each simulation the omitted pairs split between the colors. The scores of the centers and the retained rows are therefore exactly the reduced scores. Every omitted match has opposite final row scores. Degree-two rows always finish between minus two and two. The entire vector of omitted row scores lies between minus four and four.

On the centers and retained rows, with minimum $a$ and maximum $b$, use this test for $`h\in\{2,4,6\}`$.

* Require $a+b\le-2$ and $a\le-h$.
* If $a=-2$, require also that every retained row finishes at zero.

The following statements hold on the reduced board.

1. Bob second forces the test for $h=2$. In a full light outcome the only negative score is at a center. In a heavy outcome, a minimum at most minus four cannot be supplied only by degree-two rows. Nor can it be supplied only by omitted matches, as the opposite score would preclude strictness. Thus the retained minimum in a heavy outcome is at most minus four and the comparison remains strict.
2. Bob first cannot force the test for $h=6$. Any such result would be heavy in Alice's simulated completion since the omitted scores cannot exceed four.
3. If $k=t$, Bob first cannot even force the test for $h=4$. Here only degree-two rows have been omitted, and their scores cannot exceed two.

## Exhausting the reduced games

Take $k=1$. Run Bob's projected second-player strategy against Alice's projected second-player strategy, starting one by the [exact spare move](criticaltime.md#a-prescribed-red-edge). The same retained coloring passes the test for $h=2$ and fails it for $h=6$. Thus every center finishes between minus four and two. Each has at most three retained moves, so every initial center score lies between minus seven and five.

The reader [ternaryrows.py](ternaryrows.py) enumerates the initial triples with that bound and sum minus two. Put stubs at the first $q$ centers, which must have odd scores. The other centers have even scores. Within each set order the scores increasingly, allowing ties. Each row is stored by its current score and the mask of its available centers. Equal rows are interchangeable. The recursive test tries every move, skipping only exact row duplicates. Alice seeks a false terminal test, Bob a true one.

Run `python3 ternaryrows.py`. In the first table the last two columns impose conditions 1 and 2 in succession for $k=1$.

| Stubs | Triples | Pass 1 | Pass both |
| ---: | ---: | ---: | ---: |
| 0 | 6 | 2 | 0 |
| 2 | 18 | 7 | 1 |

The only survivor has stubs at the first two centers and scores $(1,1,-4)$. On this board the remaining checks are as follows.

| $k$ | First player | $h$ | Can Bob force the test? | States |
| ---: | --- | ---: | --- | ---: |
| 1 | Bob | 4 | Yes | 135 |
| 2 | Bob | 4 | Yes | 6,447 |
| 3 | Alice | 2 | No | 145,946 |

For $t=1$ or $2$ keep all $t$ pairs, contradicting condition 3. For $t\ge3$ keep three pairs, contradicting condition 1. This proves the theorem.
