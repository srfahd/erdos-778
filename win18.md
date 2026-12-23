# Bob wins the maximum-degree game on eighteen vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{18}$, Bob has a winning strategy.

This computer-assisted result extends the range [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md), [16](win16.md), [17](win17.md) to **4 through 18**. The all-orders question in [Cambie and Provoost, Conjecture 7](https://arxiv.org/abs/2505.03497) remains open here.

The strategy replaces two parts of the [uniform reduction](pad18.md). In the 16/12 branch we use a negative pair and four missing edges. In the 46/16 branch we change the reply on 27 and keep several individual edges incident to a withdrawn pair available for later play. The proof uses no assumption about the winners of W10, D10 or M on ten, the three games left as hypotheses in the first version of that reduction.

## 1. Scores

Alice claims one free edge in red, Bob one in blue, alternately until all edges are taken. Let $d_i$ be red degree minus blue degree. At the end the two degrees at vertex $i$ are $(17+d_i)/2$ and $(17-d_i)/2$. Since Bob wins ties, he needs

```math
\max_i d_i + \min_i d_i \le 0.
```

Decreasing scores preserves this comparison. It suffices to have it on every part of a partition, using the full scores. Consider the part containing a global maximum. A pair passes if its sum is nonpositive. Another sufficient rule is to have nonpositive sums on all withdrawn pairs, one sum at most minus four, and all remaining scores at most three. A maximum in a pair is covered by its partner. A maximum outside them is covered because two odd scores of sum at most minus four include one at most minus three.

A **split** on two free edges means answering a red move on either with the other. When withdrawing a pair split the two crossings to each common free neighbor unless otherwise specified. This preserves the withdrawn sum and the neighbor's score. Some withdrawals keep a few links to the pair, counting their contributions to its sum. A move whose endpoints are both in the pair counts twice.

Interleave disjoint games by answering in the component in which Alice played. A concession treats a specified edge as red, passing when it is actually played. If Bob must pass, or a simulated reply is already blue, take an arbitrary spare edge in reality, leaving it free in the simulation. Every real red move is available there. If reality ends first, finish the simulation hypothetically. Every simulated blue edge is real blue and any extra blue edges can only decrease scores. This also applies to nested reservations.

## 2. Earlier results used

All games below have Alice next. A preplayed edge includes its signed contributions. A mark gives two extra points at one designated vertex. We use only scores and the graph of available moves, so an upper bound on the starting scores suffices.

* P10 and P12 are the marked games on ten and twelve. Use [the joint target proof](joint.md) and [the interrupted star](win16.md). The latter includes the prescribed reply to a first spoke, giving QX12. P10 also gives the ordinary ten by decreasing the mark. The ordinary fourteen follows from [the two-vertex transfer](adaptive.md#2-two-and-four-extra-vertices) applied to P12.
* Q10, Q12 and Q14 have one red edge preplayed. Q10 is one of the ten-vertex tasks of [the order-sixteen proof](win16.md). For Q12 and Q14 use [the even-order auxiliary games](even14.md). These also supply Z12, the game on twelve with only 01 and 02 unavailable and scores one at 1 and 2, zero elsewhere.
* Use [M16 and N14](even14.md#4-m16-and-n14). M16 has a mark and one preplayed blue edge. N14 has an untouched fourteen with scores one and minus one at two vertices and a pending edge at each to the same withdrawn part. That part must receive a nonpositive total from these edges.

## 3. From the opening

Write `ab/cd` for a red move and a blue reply. Uppercase letters after 9 are additional vertices. Each row may relabel the vertices preserving the scores and unavailable edges of the active game. In particular a fresh vertex has score zero and no occupied edge there.

Use the opening tables of [the order-seventeen proof](win17.md#3-strategy-from-the-first-move) with one additional fresh vertex, up to the changes below. The [lifting argument](pad18.md#lifting-the-strategy) works because at every decision in those tables at least two fresh labels were available. Permute the fresh vertices to put both endpoints of the next red move among the old labels. Transport the reply and withdrawals back by the inverse permutation. All crossings from each removed pair to the extra vertex are available in pairs. Thus it gains zero and every earlier bound on a removed sum is unchanged. At a terminal the clique is larger by one with exactly the same exceptional scores, holes and pending moves. The old names in the table readers refer to the smaller labels. For example Q13 now gives Q14.

1. Name the opening 01 and take 02. Use [the incident opening](q13.md#4-two-openings-on-seventeen) on the 136 second moves of types 03, 12, 23 and 34. They give M16 or Q14. On the other fifteen moves name the choice 13 and take 14.
2. Follow [the third and fourth moves](close17.md). On 15 take 35 and use its withdrawal and follow-up table. On 03 take 23. The only further branch there is 15/45. All other terminals use Section 2.
3. After 15/45 follow [the fifth-move table](after15.md) with **46/16**. Of 145 red moves, 109 lead directly to Section 2. The other three types each represent twelve moves. On 26/12 every next move leads to Section 2. Use Sections 4 and 5 for 16/12 and 46/16.

## 4. The branch 16/12

After 16/12 all but two of the 143 red choices are covered by the same table. These two are 06 and 36, interchanged by swapping 0 and 3. Take 06/56 as representative. Use [the seventh and eighth moves](after16.md#three-more-rounds). After 35/05 and 36/05 the follow-up tables suffice as written. After 07/05 replace **both** the 78 and 89 rows before any withdrawals in those rows. The other 84 choices there give P10 or Q12.

On 78 take 49 and on 89 take 4A. These cover ten and 45 moves respectively. Apply [the two withdrawals and four-hole theorem](paths18.md). In either case three pairs come off, one of sum minus four. On twelve there are three missing edges of maximum missing degree two. After the next red move join two untouched vertices in blue and withdraw them. On the remaining ten each vertex can get three blue incidences. This suffices by Section 1.

## 5. The branch 46/16

Read [the 46 table](reply46two.txt) only down to the five substitutions below. Apply every substitution **before** the old blue response or any withdrawals attached to it. In particular on 27 do not start with the old withdrawals of 02 and 78. The history in the first column starts just after 46/16.

| Previous moves | Alice | Bob | Proof for all further moves |
| --- | --- | --- | --- |
| None | 27 | 17 | [Four pending links, 183 terminals](branch27.md) |
| 17/57 | 18 | 2B | [The early change](early18.md) |
| 17/57 | 28 | 12 | [Four links](fourlinks.md), [03](reply03.md), [13 and 23](reply13.md) |
| 17/57 | 48 | 68 | [Return to fourteen](reply48.md) |
| 17/57 | 58 | 78 | [Return to fourteen](reply48.md) |

Use [the original withdrawal notation](reply46.md#the-strategy-table). All 70 retained terminal rows give games in Section 2. They give 4 ordinary fourteens, 14 Q14, 16 P12, 35 Q12 and 1 QX12. The reader accounts for all 143 moves at the root and all 141 at each of the three retained nodes 25/24, 26/24 and 17/57.

The 28 proof uses the actual three-link games in [the delayed splits](mixed18.md) and [corner withdrawal](corner18.md). Only their concrete strategies are used, independently of the conditional reduction at the end of the latter note. In particular there is no invocation of a win on W10. The last two rows can use the second and third rows on a new fourteen with the same scores and free edges. This is a finite dependency, since 18 and 28 are resolved independently of 48 and 58.

For the first row the new reply 17 allows the withdrawal of 02 and 17 immediately with four remaining links to the latter. Most first moves use the edge 35 or 36. Against the link 47 answer 37, leaving two links at 5 and 6. The decisive choice is to handle these two together with the edge 56. This covers the previous two exceptional lines without ever entering them.

This proves the theorem.

## 6. Reproduction

Run from the repository root with Python 3.10 or later, gzip and a 64-bit C++17 compiler supporting unsigned 128-bit integers. Keep assertions enabled. Allow several hours for a complete serial run on a single core.

```sh
sh check18.sh win
```

The [script](check18.sh) also accepts any one of the following groups. For example, `sh check18.sh tables` checks just the strategy tables.

| Group | What it checks |
| --- | --- |
| tables | [The composition](win18.py), the two replacements in Section 4, the small auxiliary games and all five new branches in Section 5 |
| earlier | [P10](check_joint.sh), [the marked twelve and its ten-vertex tasks](check16.sh), and [the even auxiliary games](check_even14.sh) |
| ten | The six 38-move games of [the first-move test](first18.md#verification) |
| other | [0407 and 0507](corner18.md#verification), [04](fourlinks.md#the-move-04), [the weak nine](weakmark.md), [D1 and D2](reply03.md), [E1 and E2](reply13.md) and [the last choice in R](early18.md#the-last-choice-in-r) |

The old readers print counts before adding the extra vertex. In particular the last line of the 16/12 reader still prints D9 and 78/19. These are precisely the two replaced rows, 89 and 78, both checked independently in [paths18.py](paths18.py). In contrast the retained 46/16 rows are read directly on eighteen.

The new degree tests use [the direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md#verification). At each unsatisfied state they check every red move and a successful blue continuation. A cached result requires the complete position key. A hash collision can cause recomputation. Counts include repeated visits and can vary with move order. The six first-move tests checked 315,668,798 replies for 12, 15, 24 together, 661,111,937 for 25 and 26 together, and 989,452,696 for 27. The separate notes give the other counts. These are checks of sufficient strategies. No failed search is used to infer the winner.
