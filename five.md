# The five remaining positions after 34/56

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use game T and the notation of [the three openings](triangle.md). Each row begins with red 34 and blue 56, ends with a red move and has Bob to play. These are precisely the five representatives singled out in Section 4, using the 0 and 1 exchange where necessary.

| Row | Moves after 34/56 | Blue moves | Retain | Retained count |
| --- | --- | ---: | --- | ---: |
| A | 05/06 67/68 69/26 16 | 33 | All | 33 |
| B | 57/68 69/26 16 | 35 | All | 35 |
| C | 35/68 06/69 16 | 35 | Touch 0, 1 or 3 | 17 |
| D | 35/68 06/69 36 | 35 | Touch 0 or 3 | 11 |
| E | 35/68 36/69 89/67 06 | 33 | Touch 0 or 3 | 11 |

**Dichotomy.** Each of the 64 omitted blue moves gives Alice a win in T. After any one of the 107 retained moves Bob can force a maximum of at most three. He can also, separately, force a minimum of at most minus three after that same move. In particular neither Alice's forcing a five nor her maintaining a floor of minus one can settle a retained continuation by itself. A [subsequent calculation](responses.md) resolves A for Alice and improves the bounds for B through E.

## 1. Why some blue moves lose

For D and E if Bob misses 0 and 3, Alice takes 03. She can now force $D_0+D_3\ge 8$ and every outside score at least minus three. If the minimum lies in this pair its sum suffices for a strict red win. Otherwise the pair contains a score at least five by odd parity.

For C suppose Bob misses 0, 1 and 3. Alice again takes 03. If Bob plays at 0, she takes 13 and forces the same pair bound on 1 and 3. If Bob misses 0, she can take a further edge there to force at least five at 0 and at least minus three everywhere.

These are fixed-demand claims with Alice responding after her specified move. For remaining degree $f_i$ and current score $d_i$ set her red demand to $(f_i-d_i-3)/2$. For the single five add four there. For the pair sum eight add seven to the sum of the two demands. In both pair claims the internal edge is already gone. Use the [contraction and fixed rules](joint.md#3-operations-used-in-the-certificate) with colors exchanged. The [verifier](fiveT.cpp) checks these claims, including every possible intervening blue reply in C. For the retained moves the ceiling follows from the same fixed solver with Bob responding and demands $(f_i+d_i-3)/2$.

## 2. Denying a floor of minus one

At a Bob turn put $s_i=1+d_i$. If any $s_i<0$, sweeping the free edges at that vertex guarantees a final score at most minus three by parity. If two zeros are adjacent in the free graph Bob joins them. Only one can be repaired, after which he sweeps the other.

We can assume the zeros form an independent set. Write $Z_i$ for the free neighbors of $i$ with slack zero. To preserve the floor, it is necessary that $s_i\ge |Z_i|$. Bob can take those edges successively. Every time Alice must repair the affected zero to avoid a sweep. A repair cannot touch $i$ or another original zero. If equality holds and $s_i>0$ call $i$ tight. Two tight neighbors with disjoint sets of zero neighbors are impossible. Bob exhausts both sets as above. No required repair can touch the other tight vertex, since that would give a common zero neighbor. With both tight vertices now at zero he takes their edge.

For clarity, the last tight-neighbor test is applied **only** to two originally positive vertices. Zero vertices have already been handled by the preceding tests. In [the implementation](make_joint.cpp), `staticCheck` applied to Alice's floor demands $(f_i-d_i-1)/2$ uses exactly these necessary conditions, with $f_i-2b_i=s_i$ for floor demand $b_i$.

After a retained blue move the program checks all next red choices. On each Bob turn it requires either a failed necessary condition or a blue move working for every next red choice, with at most two further such blue moves before a failed test. This proves the claimed separate strategy.

## 3. Deadlines conditional on these prefixes

Start the commitment question at the listed position. Bob can name the target after his coming move or after a later reply. The round numbers still count from the start of T. In A he cannot guarantee commitment through round twelve. In B and D the exclusion holds through eleven and in C through ten. In E a commitment by eleven would require one of 37, 08, 38, 09 and 39 as his first reply here. Their sufficiency is unknown.

Indeed a discarded reply loses, and for every retained reply under consideration the program applies [the deadline verification](triangle.md#2-optimal-time-after-23-and-the-other-lower-bounds) to the resulting Alice turn. Missing a commitment deadline need not imply loss. The bounds here are conditional on reaching these positions and do not rule out changing a previous blue response.

For A through E respectively, our separate deadline runs checked 153,002,556, 619,189,551, 5,042,374, 157,458,440 and 6,984,503 blue replies after the prescribed blue move, counting repeat visits.

## 4. Reproduction

Run the following with assertions enabled. The first invocation checks the dichotomy. The remaining ones check the deadlines separately. Allow several GB of memory and several minutes.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DPACKED16 fiveT.cpp -o "$work/five"
"$work/five"
for row in A B C D E
do
  "$work/five" "$row" || exit 1
done
```

### Alternative check of the dichotomy

The [second implementation](auditFive.cpp) reconstructs the five inputs and checks 107 blue ceilings, 136 red joint targets and 504 red single targets, including the intervening blue choices in C. It uses [slack margins](replay15.cpp) in place of demands. For instance, the two margins $d_i+3$ and $d_j+3$ become $d_i+d_j-8$ upon imposing the pair sum eight. Common free neighbors are split off by symmetric difference. For the other guarantee after a retained move, a direct traversal takes every red choice and finds a blue reply until some score is at most minus two at the start of a Bob turn. At most five further blue replies suffice before sweeping. This latter check needs no tight-neighbor argument.

```sh
c++ -O3 -std=c++17 auditFive.cpp -o "$work/auditFive"
"$work/auditFive"
```
