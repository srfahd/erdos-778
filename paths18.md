# Removing W from the two last lines after 16/12

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the order-eighteen reduction](pad18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** After the prefix

```text
01/02 13/14 03/23 15/45 16/12 06/56 07/05
```

Bob wins against either 78 or 89, with 8 and 9 fresh. No earlier reservations are needed. This removes the use of W10 in these two lines.

## Four holes

Call the unavailable edges of a clique its holes. On ten vertices with four holes of maximum degree at most three, Bob playing second can get three blue edges at every vertex.

Use the [verified first moves](first18.md) 12, 24 and 27. In test $j$ the holes are 01, 03, 13, 14, 16, 45 and $j$. Bob can get two blue edges at 1 and three everywhere else. Relabel the four actual holes as in the table. Reserve the indicated pair at 1, supplying the remaining blue edge there. Concede the indicated last edge to Alice. For the four-cycle, use the [forty-move game 0507](corner18.md) with one concession, which already gives three everywhere.

| Shape of the nontrivial components | Actual holes after relabeling | Test | Split | Concede |
| --- | --- | --- | --- | --- |
| Triangle with a leaf | 01 03 13 16 | 12 | 12 14 | 45 |
| Four-cycle | 01 05 14 45 | 0507 | — | 07 |
| Path of four edges | 03 13 14 45 | 12 | 01 12 | 16 |
| Three-edge star with one arm extended | 03 13 14 16 | 12 | 01 12 | 45 |
| Three-edge path and one edge | 03 13 16 45 | 12 | 01 12 | 14 |
| Triangle and one edge | 01 03 13 45 | 12 | 12 14 | 16 |
| Three-edge star and one edge | 12 13 16 45 | 12 | 01 14 | 03 |
| Two paths of two edges | 13 16 24 45 | 24 | 01 14 | 03 |
| Two-edge path and two edges | 03 12 16 45 | 12 | 01 14 | 13 |
| Four disjoint edges | 03 16 27 45 | 27 | 01 14 | 13 |

These exhaust the possibilities by the numbers of edges in the connected components. A connected graph with four edges is a tree on five vertices or contains a triangle or four-cycle. The only omitted tree is the four-edge star, where Alice could attack its center and hold Bob to at most two of the five available edges there. For components of at most three edges the list follows directly.

Consequently, on twelve vertices with three holes of maximum degree at most two, Bob moving second can arrange for every vertex to get four blue edges except for a pair whose signed sum is nonpositive when the three holes count as red. Indeed, after Alice's first move the four holes have maximum degree at most three. Choose two vertices untouched by the four holes, take their edge in blue and split their crossings to each of the other ten vertices. The two vertices have signed sum minus two from this blue edge and their crossing splits. Each remaining vertex gets one blue incidence from its crossing split and three more on the ten, with Alice next there.

## The two withdrawals

Answer 78 by **49** and 89 by **4A**, where A denotes ten. Write $x$ for the fresh endpoint of Bob's reply. Withdraw 15, 23 and $4x$ simultaneously. Their current sums are zero, minus two and minus four. Using one coordinate per pair and one per surviving vertex, split free exterior edges of the same unordered coordinate type. Every type occurs evenly. This gives 37 splits. Each split adds zero to every coordinate in either orientation.

The remaining twelve have exactly three holes. They are 06, 07, 78 in the first case and 06, 07, 89 in the second. Every surviving score equals the number of incident holes. Apply the result on twelve. At the ten vertices outside the newly withdrawn pair the final scores are at most $11-2\cdot4=3$. The two odd scores on $4x$ sum to minus four, so one is at most minus three. This covers a maximum on the ten, and in every withdrawn pair a maximum is covered by its partner.

All moves can be [interleaved](adaptive.md#1-a-stronger-game) by answering in the relevant component and using the spare move rule for a concession or the end of a component. In the simulated completion the score bounds above suffice, and real scores can only be smaller. The two original red moves represent ten and 45 choices respectively by symmetry of fresh vertices.

Run `python3 -B paths18.py` for the [checks](paths18.py). The script checks the table and all 55 actual prefixes, including the exterior multiplicities. At representative prefixes it checks all 63 next red moves in each twelve and the reduction to the verified tests. The larger verifications are those of [the first-move test](first18.md#verification) and [0507](corner18.md#verification).
