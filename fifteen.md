# Bob wins the maximum-degree game on fifteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) Bob has a winning strategy on $K_{15}$. In fact he wins on $K_{11}$ even if Alice receives a bonus of two in the signed score at any one vertex designated before play.

Together with the [earlier proofs](adaptive.md) and [order fourteen](joint.md), this gives Bob every order from 4 through 15. It leaves the general question of [Cambie and Provoost, Conjecture 7](https://arxiv.org/abs/2505.03497) open. This computer-assisted proof supersedes the five limited guarantees in [the earlier strategy](strategy15.md). The reader below checks all branches from scratch, including the 18 cases previously covered.

```sh
sh check15.sh
```

This needs Python 3, gzip and a C++17 compiler with unsigned 128-bit integers. The [reader](replay15.cpp) takes only [the certificate](certificates/degree/P11.gz) after decompression. It includes no search generator. The Python step separately checks every transition from the fifteen-vertex opening to the reader's initial game.

## 1. The comparison and the opening

Alice colors one free edge red, then Bob one blue, alternating until the complete graph is colored. Let $D_i$ be the red degree minus the blue degree at vertex $i$. The final degrees are $(n-1+D_i)/2$ and $(n-1-D_i)/2$. Bob wins ties, so his condition is

```math
 \max_i D_i + \min_i D_i \le 0.
```

Decreasing any coordinates preserves this condition. If every part of a partition passes it using the full scores on that part, so does the union. Indeed, take the part containing a global maximum. A two-vertex part passes precisely when its sum is nonpositive.

We will play several games on disjoint lists of moves. A **split** on a pair of edges means answering a red choice with the other edge. More generally, respond in the game Alice played in. To implement a pass take a spare real edge, leaving it free in the simulation. If a simulated reply is already blue, again take a spare edge if possible. Each real red move is still available in the simulation and each simulated blue edge is real blue. If the real game ends first, finish the simulation hypothetically. Every real score is at most the corresponding simulated score. This works also for nested reservations.

Write the first red edge as $ux$. Bob takes $uv$ with $v$ fresh. Split $uy,vy$ for each $y$ outside $u,v,x$. The pair of vertices $u,v$ has final sum at most $1-2+1=0$ even if $s=vx$ is red. Wait until Alice plays outside these split pairs. Her move must be $s$ or an edge of the remaining clique on thirteen vertices.

| Alice | Bob | Next pair of vertices removed | Extra split | Mark |
| --- | --- | --- | --- | --- |
| $s$ | $xb$ | $x,b$ | none | any survivor |
| $xb$ | $xc$ | $x,c$ | $s,cb$ | $b$ |
| $bc$ | $xb$ | $x,b$ | $s,xc$ | $c$ |

Distinct letters in each row denote distinct vertices. They may already have participated in a split round. For each survivor split its two edges to the next removed pair whenever both are available outside the extra split. Each of the two removed pairs has nonpositive sum. For the second pair, the sum from the played edges is zero in every row, and any extra split contributes zero to that sum. All eleven survivors have external adjustment zero except the possible mark, whose adjustment is at most two. This includes any earlier split rounds. See the [enumeration](transfer.md) of all 8,295 transitions with deterministic choices for Bob.

It therefore suffices to win $P_{11}$, a fresh clique with Alice to move and the mark $a$ receiving two additional points in $D_a$. All final scores are even.

## 2. Responding to an interruption

As long as Alice takes an edge at $a$, Bob takes another there. After $k$ such rounds call the $k$ red neighbors $A$, the $k$ blue neighbors $B$ and all untouched leaves $C$. By permutations within classes we may name the leaves `b,c,d,e,f,g,h,i,j,k` in that order, alternating red and blue on the first $2k$ letters, starting with red at `b`. Thus at two rounds Alice has taken `ab,ad` and Bob `ac,ae`. The letter `k` on the board is distinct from the round count.

If the star fills, the center has final score two. The ten leaves start with five scores of one and five of minus one, and their clique is untouched. The reader checks this game directly with the center covered by every threshold used below.

Otherwise the first edge between leaves interrupts the star. The following table specifies Bob's move and the two vertices to put aside immediately afterwards. The last five lines replace the previous limited guarantees.

| Rounds | Red edge, up to symmetry | Blue reply | Set aside |
| ---: | --- | --- | --- |
| 0 | bc | ad | ad |
| 1 | bd, de | bc | ac |
| 1 | cd | ad | cd |
| 2 | ce, fg | bd | bd |
| 2 | cf | af | cf |
| 3 | hi, ch, bc, bh, ce | df | df |
| 4 | bd, bc, ce, bj, cj, jk | fh | fh |
| 1 | bc (AB) | de | de |
| 2 | bc (AB) | de | de |
| 2 | bd (AA) | af | ce |
| 2 | bf (AC) | af | ce |
| 3 | bd (AA) | bc | eg |

The number of possible unordered class pairs is respectively 1, 4, 6, 6, 6. The reader classifies each of the 45 possible red leaf edges at each round count and checks each required class occurs exactly once.

Let $u,v$ be the two vertices set aside. Every remaining vertex has either both or neither of its edges to $u,v$ free. Split every free pair of this form. Charge the internal edge $uv$ to red if still free and pass on it. The sum bound on $u,v$ is their current sum plus two if that edge is free. It equals zero except in the two AB lines of the last five, where it equals minus two. It suffices to win the comparison on the remaining nine with Alice to move.

### What changes in the last five cases

In both AA cases the previous reply allowed Alice to force a win after the corresponding reservations. The new reply is played **before** the removal. In AC the new reply also changes the position left on the nine. In all three cases two blue neighbors of the mark are put aside. Their two preplayed spokes exactly cancel the bonus. The two vertices start at minus one each, so even a red internal edge leaves their sum at zero.

For AB the old first reply and removal still work. The previous restriction was to keep one particular ceiling plan feasible throughout play. The new strategy can abandon every such plan. We do not even use the extra minus-two credit on the removed pair.

Here are the residual games on the nine, retaining the original letters. All unlisted edges among the survivors are free. The mark bonus column is the adjustment left after accounting for the removed vertices, before counting the displayed edges.

| Interruption | Red | Blue | Bonus | Free edges |
| --- | --- | --- | ---: | ---: |
| AB, either round count | ab, bc | ac | 2 | 33 |
| AA, two rounds | ab, ad, bd | af | 0 | 32 |
| AC, two rounds | ab, ad, bf | af | 0 | 32 |
| AA, three rounds | ab, ad, af, bd | ac, bc | 0 | 30 |

The two AB games coincide up to relabeling. At two rounds the spokes to `d,e` cancel, and at one round neither was colored. Also, in the two-round AA game the additional red `ag` and blue `bf` give the three-round AA position after relabeling `f,g` as `c,f`. These relations help explain reuse of checked states. The reader builds each line separately from the eleven-vertex game.

## 3. What constitutes a winning continuation

All following rules are sufficient conditions. A **single** is a move counted only at one tracked vertex. Two singles there can always be split off as a pair, so keep only the parity of the number of singles. At vertex $i$ with current score $d_i$ and ordinary free degree $g_i$ this parity is $d_i+g_i$ modulo two, since all final scores are even.

**Open play.** At an uncommitted position Bob can continue for another round. Every red choice must have a legal blue reply leading to a verified continuation. Alternatively he can take one of the following steps.

* On the interrupted branches he can finish if the vector obtained by giving all free moves to red already passes the comparison.
* On these branches he can also set aside another pair $u,v$. Split their common rows and pairs of singles on the two removed vertices, allowing a leftover single to be red. Every edge joining exactly one of them to an outside neighbor without a matching edge costs one and becomes a single at the survivor. An unplayed internal edge costs two. Add these costs to the two current scores and require a nonpositive total. This generalizes the first removal. The five new continuations use no further removals.
* He can select a threshold $t$ equal to two or four and a single vertex or a pair. He must guarantee scores at most $t$ elsewhere and the following bound on the selection.

```math
 D_i\le -t \qquad\text{or}\qquad D_i+D_j\le 2-2t.
```

In the second case at least one member has score at most $-t$, since two even scores greater than $-t$ sum to at least $4-2t$. If the maximum is in the pair its partner covers it, and otherwise the threshold suffices. On the split star the center also meets the threshold. This proves the comparison in every case. The choice can depend on all preceding moves. No bound from an abandoned choice is assumed.

**Contraction.** Replace a selected pair by one coordinate with score equal to the sum and ceiling $2-2t$. An internal edge, if free, is charged two as if red. Alternatively, reserve it with one free crossing edge from the pair to an outside vertex $k$. The worst joint contribution of the split is one, and that at $k$ is at most one. Charge both before removing these two edges. Each remaining crossing edge contributes to the joint coordinate once. Two to the same neighbor are split and disappear. Combine the two lists of singles and split equal pairs. Thus all remaining moves have one or two distinct tracked endpoints.

**Fixed ceilings.** Store slack $s_i$ equal to the ceiling minus the current score including any charges. A red incidence subtracts one from slack and a blue one adds one. Once more the single flag is the parity of $s_i+g_i$, since every ceiling is even. This remains true under contraction, replacement by singles, and splitting duplicate moves. If $s_i\ge g_i$, reserve pairs of singles at that vertex and allow every other incident move there to be red. Indeed the remaining lone single, if present, implies $s_i\ge g_i+1$. Remove this vertex and turn its edges to survivors into singles.

The direct reader tests every remaining red move. For each it must find a blue move leaving a successful position. It may reject negative slack and restrict blue to moves covering all newly negative slacks. It may reject adjacent zero slacks. Rejections never certify a win. When no vertices are left, the guarantees hold.

The default reader can also terminate by Hall's theorem. For each subset $S$ require that the number of ordinary free edges inside $S$ is at most $\sum_{i\in S}s_i$. Assign each ordinary edge to one endpoint with capacities $s_i$. Such an assignment exists by matching the edges to slots at their endpoints, since any collection of edges lies inside the set of its endpoints. At each vertex charge its assigned edges as red. Pair the other incidences there, including its singles. Each ordinary edge occurs on exactly one pairing list. If the list is odd the unused capacity has the same parity and covers a leftover move. Thus all ceilings hold. The direct mode omits this test.

## 4. Checking the finite proof

The [reader](replay15.cpp) verifies the split star first, then the original winning lines grouped by $k=0,1,2,3,4$, then the last five cases in group 6. The order within groups is given in `lines`. Only Bob's choices need to be recorded. Traverse depth first with Alice to move. A repeated verified open position consumes no bytes. At each new position use the following format.

* Byte 255 checks the upper vector. Byte $128+10i+j$ requests a removal. Both instructions are forbidden on the split star.
* Byte 254 continues play. Enumerate free moves in increasing order of $10i+j$ with $i\ge j$, equality indicating a single. For each read one byte for Bob's legal reply in the same encoding and check its entire continuation.
* Otherwise the byte $11i+j+1$ and the next byte $11(t-2)+k+1$ specify a target. Here $j=-1$ means a single vertex and $k=-1$ means no special reservation. The reader checks the indices, threshold and legality of any reservation, then proves the fixed inequalities by a fresh demand computation, with reuse of equivalent solved positions.

Open and fixed positions use separate tables. In each key the reader packs a leading bit, each score or slack in six bits, and the complete triangle of free ordinary edges, at most 106 bits in total. The single flags follow from parity. The vertex order is deterministic, using local weights only to select a permutation. Equality requires the entire packed key, regardless of hash collisions. The open table is cleared between groups. States are marked successful only after all required children have succeeded. Each round or removal decreases the number of moves or vertices. Induction therefore proves a winning strategy from every accepted root.

The published stream has 33,818,785 bytes after decompression. It checks 24,405,021 open replies, 3,808,312 target choices and 6,478 further removals. Of those replies, 24,106,573 are in the last five cases. The counts measure work with reuse, not distinct labeled plays. The direct computation also passed, with 79,579,082 replies in the fixed phase on the author's machine. Fixed search counts may depend on move ordering. The comparison now holds in every branch, which proves the theorem by Section 1.

```sh
sh check15.sh direct
sh check15.sh alternate
sh check15.sh negative
sh check15.sh search
sh check15.sh audit
sh make15.sh > /tmp/rebuilt-P11.gz
```

The first command replays the whole proof without the Hall shortcut. The second uses an [alternate reader](audit15.cpp) with explicit single flags, separate state encoding and the blue demand solver from [split_win.cpp](split_win.cpp). It checks the same 5,605,452 open states in all groups combined. The third runs [eight rejection tests](test15.py). The fourth and fifth rerun the [search on the last five](deep15.cpp) and [its score audit](audit_deep.cpp) without using the stored bytes. The audit consults the search for proposed replies, then checks them recursively. The last command builds and checks a new stream from those programs and the [earlier](audit_cases.cpp) [checks](audit_split.cpp). It can take several minutes. Different successful strategies may produce different streams.

The new search gives priority to replies at opposite extremes, such as a score of minus two connected to one of two or three. It no longer cuts off open play after a short prescribed number of rounds. Its pruning rules only affect which proof is proposed. The reader checks all legal red moves independently of that ordering.
