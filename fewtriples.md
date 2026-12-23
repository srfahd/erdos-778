# Up to four rows of degree three

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](twoactive.md) with Bob able to force a strict win as second player but unable to force a heavy win as first player. Let $D$ be the set of all possible locations of the negative vertex in light colorings. Suppose the active graph is bipartite. By [connectivity](connected.md) and [the cover theorem](defectcover.md), one part is $D$. Call its vertices centers and the other vertices rows.

**Theorem.** Suppose each row has degree two or three and at most four have degree three. Then the graph and scores are in [the two-center family](twoactive.md#the-family-and-its-application). There is no bound on the number of centers or the number of degree-two rows.

Every row has both a red and a blue edge in a light coloring, since it is never negative there and each edge occurs in both colors across the light colorings. So rows of degree two start at zero and rows of degree three start at one or minus one. The total on each part is unchanged in every play, since the total numbers of moves of each color are equal. A light coloring shows that the initial sums on centers and rows are minus two and zero respectively. Hence the degree-three rows occur equally often with either sign. The [degree-two theorem](subdivision.md) settles the case with none.

## Keeping every row of degree three

Apply [iterated projection](projective.md), first deleting all rows of degree two. Each subsequent move has two retained endpoints, one endpoint, or none. Omit repeated supports in pairs as usual. On the retained scores use
```math
 H:\quad \min z\le-4,\qquad\min z+\max z\le-2,
```
```math
 L:\quad z\text{ is zero except for at most one }-2,
 \qquad z_i=0\text{ at every retained row}.
```
The row condition holds in every original light outcome. Bob second forces $H$ or $L$ and Alice second prevents $H$. In particular every move occurs in both colors in outcomes satisfying $L$, by playing these two strategies against each other with the [exact spare move](criticaltime.md#a-prescribed-red-edge).

A row of degree three must retain all three moves, counting a single move if present. Indeed it starts at one or minus one, so cannot be deleted with three moves. If ever reduced to one move by a pair omission, its score could not finish at zero in both colors of that move. This argument applies just before any further vertex deletion. Thus the original two or four such rows survive to the end and each has two or three ordinary incidences. In particular at least one center remains.

At termination each center has a nonempty neighborhood among those rows and possibly one additional single move. Write $d_i$ for the number of its moves. Its initial score $s_i$ has the parity of $d_i$ and satisfies
```math
 -d_i\le s_i\le d_i-2,\qquad d_i+|s_i|>2
```
by the projection bounds. The sum of the retained center scores is at least minus two. There may be one empty move, determined by parity.

## A timing bound without a score sum

In fact consider any stage of projection with distinct supports and use even the weaker $L$ without the row condition. As soon as Alice has guaranteed every score at least minus two regardless of the remaining colors, Bob's second-player strategy must force $L$. **This is impossible if at least four moves remain and Alice has the turn.** The conclusion also applies with Bob to move and at least five moves left in the same game, by taking his next move first.

Indeed each vertex still touched by a free move must be at minus two if all remaining moves are blue, since Alice can take any one of them. Two more reds at the same vertex would therefore be fatal. No free move can meet two others, since Alice could take it and then a still available move meeting it.

Consequently the free moves occur in disjoint overlapping pairs and isolated moves. In each pair Alice opens so that the other move contains a vertex absent from the opening, possible since the supports are distinct. Bob must take the other move to prevent a repeated red incidence. The indicated vertex is now fixed at minus two. After all such pairs Alice takes the empty move if present. Every remaining blue move also fixes at least one vertex at minus two. Since there are at least two blue moves in all, the resulting distinct negative vertices contradict $L$.

## Finite tests

The [reader](fewtriples.cpp) represents each center by its neighborhood mask on the rows, its single-move bit and its score. It enumerates sorted lists including repetitions with the bounds above. For four rows keep the least list after independently swapping the two positive rows and the two negative rows. For $d_i$ remaining moves at a vertex at the start of this reduced game put
```math
 W_i=(d_i-s_i)/2,\qquad U_i=d_i-W_i.
```
Its final score is twice the red count minus $2W_i$, or $2U_i$ minus twice the blue count.

The function `slots` checks Hall's condition for assigning twice each positive demand in distinct incident moves, with no move used twice. Pairing these moves gives the desired number of hits. Reply to an opening in a fresh pair with its mate. At other turns open a fresh pair if possible. This takes at most one move per pair to hit every pair, with either player starting.

1. If `slots` holds for demands $W_i-1$, the original family already follows by [persistence of Hall failures](projective.md#retaining-every-failure-of-halls-condition). Indeed the number of moves meeting a set is the sum of its degrees minus its ordinary internal edge count.
2. For a chosen vertex try blue demands $U_i-1$ everywhere with three added there. Try each blue opening incident to that vertex, crediting it to the demands and testing `slots` on the rest. Success forces maximum at most two and the chosen score at most minus four, contradicting Alice's guarantee.
3. For each of the three ways to finish a given row at zero, proceed to the next row. After the rows color all remaining moves freely, checking for equal color counts and $L$. Require every move in both colors over these outcomes.
4. Starting with red demands $W_i-1$, try to meet them with at least four moves left. At each Alice turn `early` can certify this by the pairing test if the number of pairs fits the available red turns. Otherwise it can try a red move hitting a positive demand followed by **every** blue move. It may skip openings missing a vertex whose positive demand exceeds half its free degree. The test only needs to certify successes. A success contradicts the timing bound.
5. On each survivor evaluate Bob's ability to force $H$ or $L$ as second player, then $H$ as first player. The recursion tries all legal moves until a favorable one is found. If every vertex would score at least minus two with all remaining moves blue, $H$ is impossible. The timing bound also excludes a forced $H$ or $L$ then with at least four free moves, since Bob's turns in this test have odd remaining size.

There are at most twelve centers and four rows. Besides the at most twelve moves at rows, each center contributes at most one single. Rounding the count up to even gives at most 24 moves. The cache for each recursion stores the complete ternary move coloring with a fresh identifier. An index collision can only replace an entry.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fewtriples.cpp -o "$work/check"
"$work/check"
```

The columns count the boards and then the survivors after each test, splitting the last test into its two parts.

| Rows of degree three | Boards | Fail Hall | No attack found | Both colors | No early cover found | Bob second | Both strategies |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 2 | 16 | 2 | 0 | 0 | 0 | 0 | 0 |
| 4 | 42,096 | 14,620 | 6,673 | 4,465 | 298 | 24 | 0 |

No board outside the family survives.
