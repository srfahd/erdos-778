# Changing the target after 34 in the triangle game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This is a computer-assisted partial result on [Erdős 778(iii)](https://www.erdosproblems.com/778). We analyze [the five positions](five.md) left by one policy on the [34 opening](triangle.md#4-going-beyond-the-exceptions). The game here is **T**. A blue win in T would settle the complete graph on sixteen vertices by [the reduction](sixteen.md). The [reverse implication](lift.md) holds for a restricted class of exterior strategies.

In T, start with all edges on vertices 0 through 9 available except 01, 02 and 12. Scores start at two on 0 and 1, zero elsewhere. Alice takes one free edge in red and Bob one in blue, alternately. The score change is plus one at both red endpoints or minus one at both blue endpoints. Write $d$ for current and $D$ for final scores. There are 21 rounds. The final scores are odd. Alice wins if and only if $\max D+\min D>0$.

Each row starts with **34/56**. A slash separates a red move from its blue answer. The last red edge leaves Bob to move.

| Position | Continuation after 34/56 |
| --- | --- |
| X | 05/06 67/68 69 |
| A | 05/06 67/68 69/26 16 |
| B | 57/68 69/26 16 |
| C | 35/68 06/69 16 |
| D | 35/68 06/69 36 |
| E | 35/68 36/69 89/67 06 |

## 1. Adaptive red targets

Alice can postpone her choice until after any of her moves. At that time, for an odd $t$ equal to three or five, either of these simultaneous guarantees suffices for victory.

* One vertex finishes at least $t$, and each other vertex at least $2-t$.
* Two named vertices have sum at least $2t-2$, and each other vertex finishes at least $2-t$.

In the second case the two odd scores cannot both be at most $t-2$. If the minimum belongs to the pair, its partner gives a strictly positive sum. Otherwise the maximum plus the minimum is at least two. The first case follows directly.

With $f_i$ incidences still free, the base number of further red incidences required is $(f_i-d_i+2-t)/2$. For a single target add $t-1$ there. For a pair add $2t-3$ to the sum of the two base demands. Equivalently, use the responding player's slack, the number of free incidences less twice the required number. This gives $d_i+t-2$ outside the target, $d_i-t$ on a single target, and $d_i+d_j-(2t-2)$ on the contracted pair. If the internal edge is free, grant it to Bob, subtracting two from that last slack. The simulation permitting this pessimistic reservation and the cancellation of doubled incidences are proved in [the fixed-game rules](joint.md#3-operations-used-in-the-certificate). These are sufficient conditions. No bound on intermediate scores or restriction on Bob's moves is used to infer a red win.

## 2. A and B

A and B have identical scores $(2,3,-1,1,1,0,-1,1,-1,1)$, with different free graphs. In either position let Bob take 18 or 28. Unless Alice takes the other immediately, Bob does so. He can then force

```math
D_2+D_8\le -4,\qquad D_i\le 3\quad (i\ne 2,8).
```

This wins by the blue [joint criterion](joint.md#1-the-two-vertices-can-share-a-target). The [two checks](offAB.cpp) test all 31 intervening moves in A and 33 in B. Holding the intervening edge fixed, exchanging the order of the blue moves gives exactly the same state.

**In B, after blue 28, Alice wins uniquely with 18.** The red verifier checked 2,067,448,063 subsequent blue moves including repeated visits. The 33 alternatives are excluded by the preceding calculation. [After blue 18 in B, Alice wins uniquely with 28](extra34.md). [All 35 blue choices in B now lose](extra34.md#alice-wins-b).

**Alice wins A against unrestricted play.** In particular neither of Bob's two choices above rescues the position. After 18 her unique winning reply is 28, and after 28 it is 18. The two separate strategies for Bob in [the earlier dichotomy](five.md) therefore cannot in general be combined even when he can change his mind about the threshold or the witness throughout play.

Here is the complete first layer of the red strategy in one run. The exchanges of 3 with 4 and of 7 with 9 independently preserve both free edges and scores. Transport each answer by the permutation transporting the blue edge. The orbit sizes in the table sum to 33.

| Blue representatives | Respective orbit sizes | Red answer |
| --- | --- | --- |
| 07, 08, 27, 28, 79, 89 | 2, 1, 2, 1, 1, 2 | 18 |
| 03, 35, 38, 37, 57, 58, 17 | 2, 2, 2, 4, 2, 1, 2 | 18 |
| 25 | 1 | 15 |
| 36 | 2 | 46 |
| 23 | 2 | 13 |
| 13, 18 | 2, 1 | 28 |
| 15 | 1 | 58 |

In our run, the checking traversal examined 1,010,894,268 blue moves, counting repeats. The numbers of single-vertex and joint objectives at three were 31,495,918 and 6,700,360, respectively. At five they were 141,801,443 and 100,897. The internal edge was still free at 2,305 joint objectives.

The [red verifier](redT.cpp) checks the descendants by induction on the free edge count. Its search suggests one red edge and, optionally, one fixed objective. The checking procedure `audit` constructs its own board from the prefix, checks the edge with `Board::play`, then verifies a fixed objective using Section 1 or recursively checks **every** legal blue move. Without a verified objective it requires a nonempty reply set. This permits any blue strategy, even one that never selects a threshold. A failed search is inconclusive.

Open checking uses a leading one, six bits per score shifted by 32 and all free-edge bits in one ordering. At most 106 bits are used. Verification compares the full key and records success only after the subtree passes. The number of free edges fixes the turn. Scores in the fixed phase are instead slacks. The [margin solver](replay15.cpp) verifies simultaneous demands by the [fixed-game procedure](fifteen.md), with the player roles exchanged. It uses no outcomes from the demand solver in the search. An open score need not have slack parity, so only edges with **distinct** endpoints are permitted until the change to slacks.

In particular, in X if Bob chooses 26, Alice must answer 16 to win. This gives A. The other 33 legal red answers lose by [the earlier certificate](certificates/triangle/d056769.xz). In X after blue 16, Alice wins uniquely with 26. The red check starts one round earlier than the checks for A and verifies **all** of Bob's remaining choices. The separate margin traversal examined 3,081,188,576 blue moves including repeated visits. [After either 18 or 28, taking the other is the unique winning reply](extra34.md). The streams x16, x18 and x28 exclude all the alternative red moves in the corresponding cases.

There is a further restriction in X. Suppose Bob opens one of the pairs 16 and 26, or 18 and 28, and Alice immediately takes the mate. Then Bob loses if he opens the remaining pair. Indeed Alice takes that mate too. Only the scores at 1 and 2 can depend on the orientations. They are $(4,-2)$, $(2,0)$ or $(0,2)$. The first two cases are A followed by blue 28 and red 18, or by blue 18 and red 28. The third is the second after exchanging 1 and 2, which now have identical free neighborhoods.

## 3. C, D and E

A blue policy wins against at least **1,084 of 1,088** ordered red histories of length two from C and **1,085 of 1,088** from D. **Bob wins E against unrestricted play**, covering all 32 next red moves. A covered history includes a win against all subsequent red moves. There is no assumption of random play.

In C start with blue 08. Of the 34 next red moves, 26 have full continuations in the root certificate. For the other eight use the following table.

| Fifth red | Blue | Sixth red outside the blue proof |
| --- | --- | --- |
| 36, 58, 78 | 18 | None |
| 18 | 19 | 89 |
| 28 | 18 | None |
| 38 | 36 | None |
| 48 | 46 | None |
| 89 | 67 | 18, 26, 36 |

The stored strategies initially leave twenty histories. Use the [additional continuations](continuations.txt) on the specified sixth moves. This leaves $1+3=4$ histories. In D start with blue 03. There are five exceptions to the root certificate, of which 39 and 79 follow from 38 and 78 by exchanging 8 and 9.

| Fifth red | Blue | Sixth red outside the blue proof |
| --- | --- | --- |
| 38 or 39 | 67 | None |
| 78 or 79 | 16 | None |
| 89 | 67 | 16, 26, 46 |

In the last row the resulting state is exactly E followed by blue 03. Only the order of moves of each color differs. **Alice wins after E followed by blue 03**, by taking 26. The check with `redT.cpp` covered 805,115,187 subsequent blue edges. We do not claim uniqueness. Consequently the particular reply 67 after D followed by blue 03 and red 89 loses. After the fifth red 78 and blue 16, answer 26 by 49 using the additional continuation. After 79 use 48 instead. Only the three entries after 89 remain outside this blue proof. In E itself choose blue **37** instead. The certificate at this root has two exceptions, 07 and 16. The following calculations settle both.

Two subsequent positions admit a sharper conclusion. In E after blue 37 and **16/17**, the unique winning red move among 30 is **07**. After that move and blue **03**, the unique winning red move among 28 is **27**. At the second position we can equally well use the move order 07/03 16/17. A red proof on the indicated move and a blue proof on every alternative establish each uniqueness statement. After 16 the exchange of 0 and 1 also excludes blue 07. These are local statements about specific choices by Bob.

### Restricting the reply after E, blue 37 and red 16

There are 31 legal blue edges. The exchanges of 0 with 1 and 8 with 9 are now independent symmetries. The representatives 03, 04, 05, 08, 24, 25, 26, 27, 28, 38, 45, 46, 47, 48, 57, 58, 78 all give red wins. Together with 07 and 17 above they leave **23 as the only possible winning reply**. We now show that it wins. The program `branches.py` checks the orbit partitions here and after 23. The two commands below prove the red wins on the listed representatives. The `LOW_RED` switch lets the search continue at a current minimum of minus three. The second traversal has no such restriction.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DLOW_RED redT.cpp -o "$work/low"
"$work/low" E371624 E371625 E371626 E371628 E371638 E371645 E371646 E371648 E371658 E371627 E371647 E371657 E371678
"$work/low" E371603 E371604 E371605 E371608
```

### Letting Bob change his target after 23

In E after blue 37, red 16 and blue 23, Bob has a winning continuation against **all 30** next red moves. Thus after blue 37 and red 16, **23 is uniquely winning for Bob**. Here are the first replies in one run. The same two exchanges of labels still apply. In particular 78 represents 79.

| Red representatives | Blue reply |
| --- | --- |
| 17 | 15 |
| 03, 04, 05, 08 | 07 |
| 24, 25 | 46 |
| 26, 28 | 57 |
| 38, 45, 48 | 17 |
| 46 | 24 |
| 58 | 27 |
| 27 | 25 |
| 47 | 45 |
| 57, 78 | 26 |

The [search and checker](switchT.cpp) allow Bob to postpone the decision until after any blue move. Let $t$ be positive and odd. A global ceiling of one is sufficient since the ten odd scores sum to four. Otherwise take a [single or joint target](delay16.md) using the chosen $t$. Outside the target hold $D_v\le t$. At a single vertex hold $D_i\le -t$, or at a pair hold $D_i+D_j\le 2-2t$. If the maximum is in the pair its partner covers it, and otherwise at least one of the two odd scores must be at most $-t$.

The verifying traversal tries thresholds one through nine in steps of two, starting fresh after each blue move. The responding player's slacks are $t-d_v$ outside, $-t-d_i$ on a single target, and $2-2t-d_i-d_j$ on a pair. With an internal edge still free one can subtract two, or pair that edge with a free crossing to $k$. The latter costs at most one at the pair and one at $k$. Remove both edges and use the symmetric difference on the remaining crossings. Apply the fixed margin solver. The usual simulation handles passes.

Whenever this test fails, the verifier requires at least one free edge and checks every legal red move followed by one legal blue reply and a recursive verification. A separate cache can suggest a reply by matching a child, or the search may propose a new one. As in Section 2 only completed subtrees with matching scores and free edges are reused by the verifier. Limitations of the search, including pruning a high score and imposing a budget on fixed-game attempts, cannot justify a negative conclusion.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 switchT.cpp -o "$work/switch"
"$work/switch" 17 03 04 05 08 24 25 26 28 38 45 46 48 58
```

This run on 14 representatives covering 25 moves checked 2,381,074 subsequent red moves with repetitions. It used the pure ceiling 106 times, a joint target at one 317 times, targets at three 432,590 times on singles and 334,669 times on pairs, and targets at five 391 times on singles and 113 times on pairs. Thus a single verified strategy actually uses all three thresholds on different histories. We do not infer that switching thresholds is necessary.

The last four representatives in the table use a different way of proposing the blue reply. The [proof-number search](makeRed.cpp) records a move and a permutation when it reaches a successful blue choice. The replay inverts that permutation and checks the move. It still requires a verified closure or a reply on every incoming red edge, with the same independent verification of the slacks. Run each representative in a separate process.

```sh
c++ -O3 -std=c++17 -DBLUE_ADVICE switchT.cpp -o "$work/pn"
"$work/pn" 27
"$work/pn" 47
"$work/pn" 57
"$work/pn" 78
```

The four further runs covered 246,788, 359,096, 111,748 and 149,424 red moves respectively.

### The last branch after 37

After E, blue 37 and red 07, play **05**. With 8 and 9 still interchangeable, the following 22 representatives cover 29 of the 30 red replies. The checking traversal examined 9,592 red moves below these roots.

```sh
"$work/pn" --after "34 56 35 68 36 69 89 67 06 37 07 05" 03 14 04 08 13 15 17 18 23 24 25 26 27 28 38 45 46 47 48 57 58 78
```

For the remaining red **16**, play **23**. This gives exactly the board after 16/23 07/05 instead of 07/05 16/23. At the position after 16/23 the swap of 0 and 1 transports the verified 17/15 to 07/05. The driver requires that particular verified reply to 17. This completes the proof for E. In particular Bob wins even though he cannot guarantee commitment by round fourteen.

### When Bob has to leave vertex 6

Go back to D followed by blue 03 and red 89. Exactly four edges at vertex 6 are free, namely 16, 26, 46 and 67. Call them spokes. **In all 24 orders of the four spokes the resulting position is an unrestricted Alice win.** Consequently, after any blue spoke and any red spoke Bob has to play away from 6 to have a chance of winning. If he takes a second spoke, Alice can win by playing the last one. Taking 67 first is already losing by the result on E followed by 03.

Only the set of two blue spokes matters once all four have been played. Here are the six cases. The last column lists the first red spokes for which taking the last one is also **uniquely** winning. Both orders of the blue spokes are allowed.

| Blue spokes | Red spokes | First red spokes giving proved uniqueness |
| --- | --- | --- |
| 16, 26 | 46, 67 | 46, 67 |
| 16, 46 | 26, 67 | 26, 67 |
| 16, 67 | 26, 46 | 26, 46 |
| 26, 46 | 16, 67 | 67 |
| 26, 67 | 16, 46 | 46 |
| 46, 67 | 16, 26 | 26 |

The files `iso` followed by the two blue edge labels give the red strategies. The verifier checks them with Bob to move after the last spoke. The entries in [the manifest](five.txt) starting with `d` and six digits give blue strategies on the 29 alternative last red edges for the indicated triples. The [driver](branches.py) checks all transpositions of the red and blue orders and verifies the 18 uniqueness statements. For two blue pairs, 26 with 46 and 46 with 67, when the first red spoke is 16, Alice can win by playing **13** instead of completing the star. The `alt2646` and `alt4667` streams prove these four cases of nonuniqueness. For the remaining two orders, 26 16 67 and 67 16 26, the winning red moves are **exactly 17 and 46**. The first is certified by `alt2667` and the second by `iso2667`. To exclude every other move, interchange 8 and 9 and verify the following 21 representatives for Bob. Thus there are 18 prefixes with a unique winning move and six with at least two.

```sh
"$work/pn" --after "34 56 35 68 06 69 36 03 89 26 16 67" 04 05 07 08 13 14 15 18 23 24 25 27 28 37 38 45 47 48 57 58 78
```

After a first blue 16 the blue stream `d8916` excludes all 29 red moves away from 6. We do not decide whether a red spoke wins against arbitrary play from there.

### Combining the continuations

Per initial red 34, follow the earlier strategy until [the five positions](triangle.md#4-going-beyond-the-exceptions). Choose 18 in A and B, 08 in C, 03 in D and 37 in E. Use the indicated blue strategies wherever they apply. In B after the one exceptional fifth red edge use the fallback strategy from B followed by blue 18, charging all 32 sixth edges to the gap. In A the exceptional sixth edge already wins for Alice in T. Use the fallback from A followed by blue 18 to control the size of the loss. In the other gaps use the fallback from just before the sixth red edge. These fallback ceilings are verified separately, so a player need only choose between the fallback and a winning strategy after seeing the next red move.

| Position | Weight | Gaps at fifth red per copy | Gaps at sixth red per copy |
| --- | ---: | ---: | ---: |
| A | 12 | 1 | 1 |
| B | 12 | 1 | 32 |
| C | 8 | 2 | 4 |
| D | 16 | 1 | 3 |
| E | 8 | 0 | 0 |

Here D has weight eight from 06 followed by 36 and another eight from the reverse order, including exchanges of 0 and 1. E comes from the two choices after 89/67, with weight four each. These are upper bounds of **56** gaps through the fifth red move and **476** through the sixth, out of 1,860,480 and 59,535,360 histories per initial 34. This improves the coverage bound while identifying a forced loss of this policy. For example, Alice can choose the moves leading to A and then use Section 2. Under the prescribed exterior policy she can also do this on [the actual sixteen vertices](lift.md).

## 4. A later adaptive deadline

Count rounds from the start of T. In each of A through E, no strategy can guarantee a [commitment](delay16.md) by the end of round twelve. The threshold, witness type and vertices may all depend on the play up to commitment. This excludes every positive odd threshold. For B through D this still leaves strategies that defer the choice longer or win without such a commitment. The strategy in Section 3 does win in E. For A, Section 2 supersedes the deadline result.

The 64 discarded replies already lose by [the five-position test](five.md). For the other 107 replies use the [earlier counterstrategy test](delay16.md#1-necessary-conditions), now allowing the minimum at Alice's turn to reach minus three. If she needs to play on, her recorded edge restores the minimum to at least minus two. Hence after each possible blue reply the minimum is again at least minus three. Scores of four are handled [as before](delay16.md#2-handling-a-score-of-four), with an independent check of the winning red demands at every early breach.

For the other positions, the star and crossing sweeps still rule out all thresholds at least five. The old test at one applies unchanged. At three, the checker verifies that every pair has current sum at least minus four. Thus the only possible commitments use a single vertex at minus three or a pair with sum exactly minus four and no free internal edge. Use slack $3-d_v$ at each outside vertex. For a single target use $-3-d_i$. For a pair replace its two vertices by one vertex with slack $-4-d_i-d_j$. Two free crossings to a common neighbor become identical moves. Cancel them with one credit to each player, which preserves all slacks and is exact by the [split argument](split.md#why-the-lower-check-does-not-omit-any-blue-possibility). The remaining neighborhood is the symmetric difference. For each candidate the [necessary conditions on zero and tight vertices](five.md#2-denying-a-floor-of-minus-one) fail, with the two colors exchanged.

The [search](delay16.cpp) proposes red edges. The [second traversal](walk16.h) works on a Boolean edge matrix, recomputes these conditions in slacks, visits every legal blue reply and uses [the separate slack solver](replay15.cpp) at early breaches. The packed keys now shift scores by three, keeping all seven values distinct in three bits. Each checked key includes all 45 free-edge bits. To reproduce, enable assertions.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DDEEP16 fiveT.cpp -o "$work/deep"
for row in A B C D E
do
  "$work/deep" "$row" || exit 1
done
```

At deadline twelve our five runs checked 14,369,761, 284,773,635, 5,525,895, 58,112,103 and 2,026,933 blue replies respectively after the first specified blue move.

For C and D the exclusion holds through round thirteen, and for E through fourteen. The corresponding runs checked 59,096,354, 352,959,236 and 57,405,642 replies.

```sh
c++ -O3 -std=c++17 -DDEEP16=13 fiveT.cpp -o "$work/deep13"
"$work/deep13" C
"$work/deep13" D
c++ -O3 -std=c++17 -DDEEP16=14 fiveT.cpp -o "$work/deep14"
"$work/deep14" E
```

## 5. Reproduction

Use a 64-bit C++17 compiler with unsigned 128-bit integers, assertions enabled, and Python 3. Allow several GB of memory, tens of minutes for individual large searches and multiple hours for a serial run. The [complete driver](check_responses.sh) runs every group serially. The original enumeration of histories before the five positions is checked separately by `python3 -B triangle.py`.

```sh
sh check_responses.sh
```

For a shorter check, `sh check_responses.sh streams` replays the stored files, checks orbit counts, and computes coverage **conditional on the additional subtrees**, including groups `blue` and `more`. The group `sh check_responses.sh continuations` verifies every entry in [continuations.txt](continuations.txt) using the variable-threshold checker. The left side of each line specifies the proposal method and complete T prefix. On the right each edge is a red move from that same prefix. The methods `direct` and `proof` use the default and `BLUE_ADVICE` builds respectively. Each claimed positive must pass the verifying traversal. The remaining groups can be run separately as follows or by the individual commands throughout this note. The verification of A starts after each orbit representative of the first blue move.

```sh
sh check_responses.sh deadlines A E red blue more
```

```sh
python3 -B branches.py
work=$(mktemp -d)
c++ -O3 -std=c++17 redT.cpp -o "$work/red"
"$work/red" A07 A08 A25 A27 A28 A36 A79 A89 A03 A35 A38 A23 A37 A57 A58 A13 A17 A15 A18
"$work/red" X16
"$work/red" B28
"$work/red" E03
```

The [driver](branches.py) checks the orbits in Section 2, the two-edge reply, and the prescribed exceptions and transpositions in Section 3. The [manifest](five.txt) gives the name, maximum additional rounds, generator budget when specified, and the complete prefix before the first restricted red move. Each pair of digits following `except=` excludes only that next red move. The [two readers](triangle.md#5-proof-format-and-reproduction) check all other choices from the [stored files](certificates/five). The driver also verifies a fallback ceiling of three, with one at vertex 2, at the nodes where the above blue policy can still leave a gap.

For the red continuations in D and E the [reader](auditRed.cpp) starts just after the proposed winning red move. The number of free edges gives the turn, with Bob to play on an odd count. On the first visit to a nonterminal state a byte of 255 asks the verifier to find and prove a sufficient red objective. Otherwise an optional 254 introduces ten bytes giving a permutation, checked for bijectivity and applied to scores and free edges together. Then a byte of zero instructs the reader to visit every blue edge, or a byte $10i+j$ supplies a legal red edge. Terminal states require a strict red win. Completed states are keyed by scores and adjacency under a common ordering. The two E streams checked 3,410,552 and 398,269 blue moves respectively, counting repetitions. The guards in the reader require exhaustion of both streams. The optional generators are [makeT.cpp](makeT.cpp) and [makeRed.cpp](makeRed.cpp).
