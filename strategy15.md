# Changing the target on fifteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Update.** The [later proof](fifteen.md) establishes a Bob win on both the marked eleven and the full fifteen. This note records an earlier result and its limitations.

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{15}$ Bob can ensure that any strict defeat has maximum degrees **9 for Alice and 8 for Bob**, with **exactly one** red vertex of degree nine. Under the opening below Alice must also interrupt the marked star in one of just five ways to have any chance of winning. Alice can realize all five losses against this particular strategy, as shown in Section 6. The winner on $K_{15}$ with unrestricted play remains open here.

Alice takes one edge in red, Bob takes one in blue, and they alternate until the complete board is colored. Bob wins ties. Write $D_i$ for red degree minus blue degree. The final red degree at a vertex of the full board is $7+D_i/2$, the blue degree $7-D_i/2$. Thus Bob wins precisely when

```math
 \max_i D_i+\min_i D_i\le 0.
```

This comparison is preserved by decreasing scores and by taking unions of parts each passing the comparison. Two vertices pass it if their scores sum to at most zero. If Bob loses, neither member of such a pair can attain the global maximum.

## 1. Which plays are covered?

Use the [four-vertex opening](joint.md#2-transfer-to-fourteen-vertices) with eleven core vertices. It puts aside two pairs of vertices, each with full score sum at most zero, and leaves Alice to open the core. All core vertices have external adjustment at most zero except possibly one with adjustment at most two. We play $P_{11}$, adding two at that vertex $a$ and zero elsewhere, choosing any mark if unnecessary. An actual score is at most its modified score. All final scores are even.

Bob answers a red edge at $a$ with another free edge at $a$ until the star is full or Alice plays an edge between leaves. Let $k$ count the split rounds before her first such interruption. The $k$ red neighbors form $A$, the $k$ blue neighbors $B$, and the untouched leaves $C$. Until that interruption all permutations within each class preserve the modified core position.

| $k$ | Bob wins for these interruption types | Score bound for Bob, attainable loss |
| ---: | --- | --- |
| 0 | CC | |
| 1 | AC, BC, CC | AB |
| 2 | BB, BC, CC | AA, AB, AC |
| 3 | AB, AC, BB, BC, CC | AA |
| 4 | AA, AB, AC, BB, BC, CC | |
| 5 | [Entire remaining game](split.md) | |

Thus there are 23 possible types before completion. Eighteen give Bob the comparison. If Alice never interrupts, Bob can select a threshold and a target in the next five rounds. [Five is optimal](split.md) for the stated single and joint commitments. These counts describe classes up to symmetry, with no probability interpretation.

## 2. Leaving a pair behind

Use letters `a` to `k`. Before the interruption, the first $2k$ letters after `a` alternate between $A$ and $B$, starting with `b` in $A$. For example, at $k=2$ the two red spokes are `ab` and `ad`. In each row Bob answers the interrupting edge with the given blue edge and sets aside the indicated pair of vertices. Lists in a single cell are alternatives for Alice with the same response rule.

| $k$ | Red interruption | Blue reply | Set aside | Guarantee |
| ---: | --- | --- | --- | --- |
| 0 | bc | ad | ad | win |
| 1 | bd, de | bc | ac | win |
| 1 | cd | ad | cd | win |
| 2 | ce, fg | bd | bd | win |
| 2 | cf | af | cf | win |
| 3 | hi, ch, bc, bh, ce | df | df | win |
| 4 | bd, bc, ce, bj, cj, jk | fh | fh | win |
| 1 | bc | de | de | score bound |
| 2 | bc | de | de | score bound |
| 2 | bf | cd | cd | score bound |
| 2, 3 | bd | ce | ce | score bound |

Here is the removal rule, also used later during play. Write $d_i$ for current score, $G$ for the remaining ordinary graph and $s_i$ for the number of unpaired single moves at $i$. A single affects only one surviving vertex. For vertices $u,v$ let $L$ be the set of other vertices adjacent to exactly one of them in $G$. Then Bob can bound their final sum above by

```math
 U=d_u+d_v+2[uv\in G]+|L|+((s_u+s_v)\bmod 2).
```

Give any internal edge to red for purposes of this bound. For each common neighbor reserve its two edges to the pair as mates. Split pairs of singles on the two removed vertices, allowing a leftover to be red. Every edge to $L$ costs at most one at its removed end and stays available as a single at its surviving end. Split any two singles now at the same survivor. Responding on the mate whenever Alice opens a reserved pair gives the bound and leaves the other scores unchanged by the reservations. The [interleaving argument](deficiency.md#the-hall-assignment) implements passes by spare blue moves. Finishing the simulation can only increase the real blue guarantees.

In every row $U\le 0$. In the last four rows $U\le -2$. The remaining nine vertices are now to be played with Alice first. The proof uses two different objectives on the nine.

## 3. Winning branches

The search may repeat a removal with $U\le0$, using the rule above, before selecting any target. The pair considered for a final degree bound can change following each red move. No demand from an abandoned candidate is used. It may also stop when the vector obtained by giving every free edge to red already passes the comparison.

Otherwise Bob selects $t=2$ or $4$ and either one vertex with final score at most $-t$ or two whose final scores sum to at most $2-2t$. Outside this selection he requires all surviving scores to be at most $t$. The pair sum forces at least one member to be at most $-t$ by even parity. It also covers the other member if that is the maximum. All previously removed pairs pass separately. This proves the claimed win once the remaining degree demands are certified.

At a surviving vertex let $f_i$ count all its free incidences. To impose the ceiling four, Bob needs $b_i=(f_i+d_i-4)/2$ further blue moves there. For ceiling two increase each demand by one. For a single witness add $t$ to its demand. For a joint target combine the two demands and add $2t-1$ as in the [joint proof](joint.md#1-the-two-vertices-can-share-a-target).

Normally the contraction gives an unclaimed internal edge $ij$ to red and splits every parallel pair. There is a second option. Split $ij$ with an edge $ik$ where $k$ is outside. This guarantees at least one blue incidence for the joint target and none is assumed at $k$. If $jk$ was also free, undo the usual reservation of $ik,jk$, leaving $jk$ available. Relative to the usual contraction the joint credit is unchanged and $k$ loses one credit. If $jk$ was absent, remove the contracted edge to $k$ and give the joint target one additional credit.

## 4. The five other branches

Bob needs the following guarantee on the nine survivors. Choose one vertex with ceiling four, all others having ceiling two. The initial removed pair has sum at most minus two. Hence some full score is at most minus two. If Alice wins, the red maximum cannot lie in any removed pair and must exceed two in signed score. Even parity forces the extrema to be exactly four and minus two, with four attained at just one vertex. This proves the theorem, including for any interleaving with earlier exterior moves.

There is also a restriction on the possible degree counts. If $b$ vertices have red degree eight, the counts in descending order are

| Red degree | 9 | 8 | 7 | 6 |
| --- | ---: | ---: | ---: | ---: |
| Multiplicity | 1 | $b$ | $13-2b$ | $b+1$ |

Indeed the red degree sum is 106. Here $0\le b\le6$. When the removed pair is `ce` its sum is at most minus four, so both members must have score minus two in a loss and $b\ge1$. We do not claim reachability of these profiles.

**Exact commitment times.** These deadlines apply to the modified residual game only. Count rounds on the nine, excluding moves reserved outside. The table gives the least deadline by which Bob can specify the exceptional vertex and guarantee the stated ceilings, for the indicated replies and removals.

| $k$ | Red | Earliest guaranteed deadline | Possible immediate exceptions |
| ---: | --- | ---: | --- |
| 1 | bc | 0 | a, b |
| 2 | bc | 0 | a, b |
| 2 | bf | 0 | a |
| 2 | bd | 3 | none |
| 3 | bd | 4 | none |

For the strategy of this paper Bob names the mark immediately in the first three lines and meets the stated deadlines in the last two. With this choice a strict loss requires its actual external adjustment to be two, since otherwise its true score is at most two.

For the last two lines there are no singles on the nine before commitment. The deadline test considers every choice of exception. Failing an immediate commitment, it tests every red move for a blue reply that succeeds with one fewer round left. Once a vertex is specified the exact fixed-demand game decides whether it works. The [second verifier](audit_cases.cpp) performs these tests by direct minimax. This establishes necessity as well as sufficiency within this class. In particular Bob cannot replace the last two adaptive choices with a fixed one at the outset.

## 5. Reproduction and checks

Use GCC or Clang with C++17 and 128-bit integer support, with assertions enabled. The main check also requires gzip. Both commands return zero on success. Each invocation can take several minutes. Progress messages give search sizes, which depend on move ordering.

```sh
sh check_stars.sh
sh check_stars.sh audit
```

The primary [search](star_cases.cpp) builds the actual eleven-vertex positions in `check`, verifies the initial sum bounds, and passes the residual games to `Q::solve`. In ordinary mode it may stop searching after seven additional rounds, eight at $k=2$, while at least seven vertices remain. After enough removals it permits further rounds. These search limits do not assert uniform commitment times. Rejections in this mode have no bearing on the proof. At every continuing open node the program tests every red graph edge and remaining single and needs a legal successful response to each. In `f` mode it allows four rounds to choose the exception, disabling further removals, joint targets and the early comparison test. The additional modes `x,y,z` check the negative deadlines two and three and the positive deadline three in the two AA positions.

At commitment, `C::win` applies [the deficiency lemma](deficiency.md) and exact cancellations of duplicate singles. As in the [split-star proof](split.md), a negative slack loses and Bob must cover every such vertex just created by red. This also applies to the ceiling four while choosing the exception, since every exception strategy has to meet that global ceiling. The only necessary-direction tests of open play here concern the exception deadlines. There are no heuristic exclusions in those tests. A vertex needing no further blue moves can be forgotten. A vertex with enough pairs of singles to meet its demand can be deleted after reserving them. Its other incident moves then become singles or passes. Conversely a win in the larger position must suffice against play confined to the remaining moves, since those alone can supply the surviving demands.

In `Q` the first key word has a six-bit prefix $32+\mathrm{depth}$ and six bits per remaining vertex for the shifted demand and single flag. Every surviving vertex is eligible. The second word records the entire free graph and the result bit. The fixed solver uses its own table with a leading bit and four bits per vertex. The ordering is allowed to miss isomorphisms. Both words must agree for reuse. The short search at a reply can use any already proved continuation. It does not record a failure merely because the short search stopped.

The [other verifier](audit_cases.cpp) checks coverage by classifying all 45 leaf edges at each $k<5$. In the 18 winning branches it consults the search for choices but checks the strategy using current scores and the graph. It verifies removals and reservations again and plays out all necessary fixed-demand positions by minimax **without** the deficiency lemma. It determines any single from parity. In the fixed phase, after cancelling equal pairs of singles, a slack at least the graph degree allows removal, since singles then cover the demand. Its keys use a leading bit, six bits per score or slack, and the full adjacency triangle. The deadline check also records the remaining rounds. No more than 94 bits are needed. In the five score-bound branches the second verifier uses direct minimax even before commitment, including both sides of each positive deadline and all nine choices at time zero.

For the split star see the separate [proof and checks](split.md). There is a [twelve-round obstruction](delay15.md) to always committing to threshold four. Two further notes explain [the limits of early removals](early15.md) and [why repeating an exterior opening can lose in a family of orders](repeated.md). Neither obstruction is needed for the score bound.

## 6. Can Alice realize the 9–8 loss?

**Yes, against the specified replies in both AA branches.** After the 25 [exterior rounds](limits15.md#1-attacking-the-marked-vertex) realizing the marked game exactly, Alice takes two or three spokes, each answered at the center. She interrupts with `bd`. Suppose Bob responds `ce` and splits every common pair to `c,e`. Alice opens those eight pairs, taking four red incidences at each removed vertex. Both finish at minus two. This strategy works against any further play by Bob in the residual game.

The center's bonus cancels against the two removed blue neighbors. The nine start with a red triangle on `a,b,d`. At $k=3$ there is one more red and one more blue spoke to two different vertices outside the triangle. Alice opens the free graph. She can ensure three red incidences at every vertex of this nine-vertex graph, counting preplayed edges, and six at a vertex of her choice during play. This gives modified scores at least minus two throughout the final vector and at least four somewhere. Hence Alice wins. Against the strategy in Section 4 the maxima are forced to be exactly 9 and 8.

The [counterplay check](counter15.cpp) takes argument 2 or 3 for these two cases. It stores remaining **red** demands for the floor minus two. After a red move, `ready` can raise one demand by three and check the fixed game with colors reversed. Otherwise `search` tests every legal blue edge. There are no singles before commitment. The depth is determined by the number of free edges, and five bits per demand and single flag together with the whole graph distinguish the states. All heuristic filters can only reject red strategies. In particular a positive blue test for the ceiling two is used to abandon an attempt. The two positive runs together show why even perfect subsequent play inside the nine cannot repair these two choices by Bob. He can still change his reply to the interruption, change the reservations, or depart from the opening.

**The other three losses occur too, under a condition on Bob.** Play the indicated replies and reserve all common pairs. In AB at $k=1$ the removed vertices start at minus one each. Alice takes four and five red incidences respectively among the nine common pairs. In AB or AC at $k=2$ the removed vertices start with scores zero and minus two in some order. She takes four at each among the eight common pairs. In every case both removed scores are at least minus two. As before she can arrange the full exterior first.

Label the mark 0 and the surviving red and blue neighbors 1 and 2. They have spokes 01 red and 02 blue. The bonus of two remains. In both AB positions the other preplayed edge is 12 red. In AC it is 13 red with 3 a new vertex. The immediate exceptions in Section 4 are precisely 0 and 1 in AB, and 0 alone in AC. Say an exception is feasible if, starting at this turn of Alice, Bob has a strategy to keep that vertex at most four and all other surviving vertices at most two.

Suppose that after **each** blue turn in this nine-vertex game at least one of the initially available exceptions is still feasible. This includes every strategy guaranteeing the specified ceilings from time zero. We even allow the feasible exception to change without announcement. Then Alice can force at least four at some vertex and at least minus two at every vertex, so she wins. There are 33 free edges at the start of this nine-vertex game. On the final red turn only one edge remains, so feasibility even at that turn ensures the ceilings hold in the completed game. This gives the exact 9–8 score with a unique nine.

The [conditional verifier](conditional15.cpp) uses the same red search with an eligibility bit per vertex in its key. It checks the initial feasibility of every indicated exception. At the start of each subsequent red turn the remaining red demand $r_i$ for the floor minus two converts to a blue demand $f_i-r_i-2$ for the ceiling two. Subtract one at the candidate exception and solve exactly by `C::win`. If all options fail, this branch has already violated the hypothesis. Otherwise the red strategy must continue. No blue move is excluded by the ordering, and the tests of feasibility do not use `staticCheck`. The exact demand reductions and the two-way argument for identical moves in the [split-star proof](split.md) apply. This check is run with arguments 1 and 4 for AB and AC respectively.

In particular, an improvement that retains Bob's opening, replies and reservations in AB or AC must be willing to leave every initially feasible ceiling plan on some play. The unrestricted alternatives remain undecided.
