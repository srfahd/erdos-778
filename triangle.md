# The three first moves in the triangle game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Partial result for [Erdős 778(iii)](https://www.erdosproblems.com/778).** In the [reduction for order sixteen](sixteen.md), Bob wins one opening of the last auxiliary game unconditionally. We determine the optimal time for choosing a target in that opening. For the other two openings, 34 and 03, we exclude commitments through rounds ten and eleven respectively. For both we give explicit sets of exceptions and a fallback on the same lines of play.

## 1. Statement

Game T has vertices 0 through 9 and all edges except 01, 02 and 12. Vertices 0 and 1 start at score two and the others at zero. In each of 21 rounds Alice takes an available edge in red and Bob takes another in blue. Each endpoint gains one on red and loses one on blue. Bob needs the maximum plus the minimum of the final scores $D_i$ to be nonpositive. This suffices at order sixteen. A loss for Bob in T would only defeat this reduction.

Write `03/04` for red 03 followed by blue 04. A **commitment** is a promise at the start or after a blue move. Bob chooses a positive odd $t$ and one vertex with $D_i\le -t$, or two vertices with $D_i+D_j\le 2-2t$. Each outside score must be at most $t$. We also admit the global ceiling one. Bob has unrestricted play before and after his choice. Each promise implies a win by [odd parity](delay16.md). A deadline is counted from the start of T, including the first reply. At the initial position a commitment is impossible by the star and pair sweeps in that proof.

| First red edge | Multiplicity | Blue reply used here | Earliest guaranteed commitment | Covered to round three, per first edge | Unresolved to round four, at most |
| --- | ---: | --- | --- | ---: | ---: |
| 23 | 7 | 45 | Exactly 9 | 1,520 | 0 |
| 34 | 21 | 56 | At least 11 | 1,490 | 52 |
| 03 | 14 | 04 | At least 12 | 1,441 | 548 |

The lower bounds hold against **every** blue first reply. After 23, a move joining two untouched leaves is the only type that attains the deadline nine. There are 15 such replies. No optimality claim about the unrestricted game is implied by uniqueness for this deadline.

A history counts Alice's successive edge choices under one policy for Bob, with symmetries expanded. A covered history has a strategy for Bob against **all** remaining red choices. We choose one such strategy whenever several are available, and keep it for the continuation. A certified subtree counts in full at every greater depth, since the number of free edges depends only on the round. There are $42\cdot40\cdot38=63{,}840$ histories through round three and 36 times as many through round four. The respective coverage bounds are **62,104** and **2,289,476**. These counts give no probability bound against strategic opposition. Even one unresolved line could matter.

## 2. Optimal time after 23 and the other lower bounds

For the upper bound play 45 after 23. The strategy in [c23](certificates/triangle/c23.xz) allows eight further rounds before a commitment at threshold three. Two readers check the entire strategy as described in Section 5. There are 30,569 open and 855,713 fixed states, 42,652 red cases before commitment and 15,480,728 fixed replies. Of the 29,069 target choices, 12,679 are single vertices and 16,390 pairs, with 48 uses of an internal edge reservation. The latest choice comes after the eighth additional reply.

For the converse apply the [deadline argument](delay16.md) after each possible first round. To see the scope of the calculation, the table lists every representative. The untouched leaves are interchangeable throughout this table. One can exchange 0 and 1 after 23 or 34, and also 3 and 4 after 34.

| Red | Blue representatives | Commitment excluded through reply |
| --- | --- | ---: |
| 23 | 45 | 8 |
| 23 | 03, 04, 24, 34 | 9 |
| 34 | 56, 25, 05, 03, 23, 35 | 10 |
| 03 | 13, 23, 24, 34, 45, 14, 04 | 11 |

Each row with a fixed first round starts on Alice's second turn. A traversal checks the necessary sweep conditions again at each open node, chooses a legal red obstruction and checks **all** legal blue replies. If a reply first leaves a four, no commitment is possible immediately. Before the deadline the verifier additionally requires an actual red win forcing a five while keeping a floor of minus three. This rules out even a later commitment. See [the proof of these tests](delay16.md#1-necessary-conditions). No intermediate ceiling is assumed.

For 34 we checked 1,852,553,207 blue replies in 79,064,197 nonterminal visits. In the last row the checking traversal made 149,937,680 nonterminal visits and examined 3,221,333,894 blue replies, including 327,891,045 early breaches in our run. The packed tables may evict entries. Counts can include repeat visits. The table index alone is never used for identification. The two full key components specify shifted scores and all 45 free-edge flags under a common permutation. The red advice and verdict occupy separate bits. Free edge count fixes depth and a run uses just one deadline. Lost advice can be regenerated. The separate checking table records success only after all children pass, so collisions can add work without supplying a proof.

## 3. First three rounds

For 03 and 34 use the following tables. Weight counts second red moves per given first red edge. All exceptions concern only the third red move. At each row, look for a certified position after the second reply, or choose a third reply leading to a certified position. Section 5 specifies this lookup including the permutations. The gaps are the moves left by this test.

| After 03/04 | Weight | Third red moves still to cover |
| --- | ---: | --- |
| 05/46 | 5 | None |
| 13/45 | 1 | None |
| 14/15 | 1 | 25, 45 |
| 15/14 | 5 | None |
| 23/45 | 1 | None |
| 24/56 | 1 | 15, 16, 35, 36, 57, 58, 59, 67, 68, 69 |
| 25/46 | 5 | None |
| 34/25 | 1 | 05, 15, 23, 26, 27, 28, 29 |
| 35/46 | 5 | None |
| 45/46 | 5 | 06, 14, 16, 34, 36, 47, 48, 49, 56, 67, 68, 69 |
| 56/47 | 10 | None |

Thus after any two red moves incident to the two marked vertices 0 and 1, only two of $12\cdot38=456$ histories per first edge need further work. Neither exception is a spoke. This also proves the [three-spoke result](twostars.md) using the present replies.

| After 34/56 | Weight | Third red moves still to cover |
| --- | ---: | --- |
| 03/58 | 4 | None |
| 05/06 | 4 | 67, 68, 69 |
| 07/69 | 6 | None |
| 23/79 | 2 | None |
| 25/69 | 2 | None |
| 27/58 | 3 | None |
| 35/68 | 4 | 06, 16, 36 |
| 37/58 | 6 | None |
| 57/68 | 6 | 69 |
| 78/25 | 3 | None |

For 03/04 permute 5 through 9. For 34/56 permute within 01, 34, 56 and 789 independently. Each table partitions 40 free edges. The numbers left per first edge are $2+10+7+5\cdot12=79$ and $4\cdot3+4\cdot3+6=30$. This gives the first bound.

## 4. Going beyond the exceptions

### After 34/56

The following table continues exactly the exceptional rows. At 05/06 use 67 as representative under permutations of 789. At 35/68 interchange 0 and 1 to send 16 to 06. The same swap applies after 35/68 36/69, after the extension 89/67 and after 57/68 69/26. The verified continuation lookup gives the following gaps.

| Continuation | Weight per 34 | Next red moves still to cover |
| --- | ---: | --- |
| 05/06 67/68 | 12 | 69 |
| 05/06 67/68 69/26 | 12 | 16 |
| 35/68 06/69 | 8 | 16, 36 |
| 35/68 36/69 | 4 | 06, 16, 89 |
| 35/68 36/69 89/67 | 4 | 06, 16 |
| 57/68 69/26 | 6 | 06, 16 |

At round four the bound is $12+8\cdot2+4\cdot3+6\cdot2=52$ out of 54,720. At round five it is $12+8\cdot2\cdot34+4(2\cdot34+2)+6\cdot2\cdot34=1244$ out of 1,860,480. For this last count the 34 possible fifth moves are all charged when we stop after the fourth red move.

The third row followed by red 36 equals the fourth followed by red 06 by commuting two red moves. Using the listed symmetries and extending the first and fourth rows where indicated leaves at most **five positions with Bob to move**. Take the second row followed by 16, the third by 16 or 36, the fifth by 06 and the sixth by 06. This is a sufficient list, with no assertion of necessity. A [further calculation](five.md) proves that 64 of the 171 blue replies across these five positions lose to Alice. It also gives conditional deadline bounds for the others. A [later result](responses.md) shows that the second row followed by 16 is a win for Alice and improves the coverage counts.

### After 03/04

For `14/15` answer 25 by 45 and 45 by 25. The continuation lookup leaves 16 fourth moves in each case. For the other three rows use the [third replies](fourth.txt) below. The interchangeable groups at the start of round three are 56 and 789 after 24/56, 6789 after 34/25, and 789 after 45/46. Each permutation used here preserves vertex 2. Weight includes both the second and third red choices.

| Second round | Third round | Weight per 03 | Vertex at minus two | Fourth moves still to cover per row instance |
| --- | --- | ---: | ---: | ---: |
| 24/56 | 15/06 | 2 | 6 | 7 |
| 24/56 | 35/06 | 2 | 6 | 8 |
| 24/56 | 57/06 | 6 | 6 | 7 |
| 34/25 | 05/24 | 1 | 2 | 13 |
| 34/25 | 15/26 | 1 | 2 | 11 |
| 34/25 | 23/35 | 1 | 5 | 7 |
| 34/25 | 26/15 | 4 | 5 | 7 |
| 45/46 | 06/47 | 5 | 4 | 9 |
| 45/46 | 14/16 | 5 | 6 | 7 |
| 45/46 | 16/24 | 5 | 4 | 5 |
| 45/46 | 34/06 | 5 | 6 | 8 |
| 45/46 | 36/14 | 5 | 4 | 5 |
| 45/46 | 47/06 | 15 | 6 | 7 |
| 45/46 | 56/24 | 5 | 4 | 7 |
| 45/46 | 67/24 | 15 | 4 | 5 |

If Alice misses the indicated vertex, Bob tries every incident reply until one guarantees the single target at three. The [test](followT.cpp) requires a fixed-game proof for that reply. All remaining fourth moves are tested by looking for a certified continuation. For instance, after 45/46 56/24 the red move 13 can be met by 14, reaching the same position as 45/46 13/14 56/24. This recovers one move of weight five. The four subtotals are 32, 72, 59 and 385, leaving 548. Together with the previous table this leaves at most $14\cdot548+21\cdot52=8764$ histories.

### Preserving the loss bound

Whenever the policy invokes the fallback, the position immediately **before** that red move admits a strategy for Bob imposing a ceiling of three everywhere and one at vertex 2. The [ceiling check](capT.cpp) and [fourth-round check](followT.cpp) require a positive fixed-demand proof from each such position. Bob can wait to see that red edge and then start the corresponding strategy with that edge as its first input. In the 34 table the first row is always continued on 69 and the fourth is continued on 89. Use the fallback for the other unresolved moves, including those on the longer lines. The permutations for these continuations preserve 2. Permutations inside an outright win need only preserve the game.

Consequently any loss on the original board requires one of the gaps just described **and** has maxima 9–8 with at most three vertices of red degree nine by [the reduction](sixteen.md#2-why-the-bound-follows). A successful joint strategy may allow a score above three inside its chosen pair. The ceiling is needed only on the unresolved lines.

## 5. Proof format and reproduction

Use a 64-bit machine, Python 3 with `lzma` and a C++17 compiler supporting unsigned 128-bit arithmetic. Keep assertions enabled. Run in the repository root. The first command checks the positive results, coverage, orbit partitions and fallback. It launches up to four independent jobs and may take several minutes. Use `--paths` for the actual replies and vertex maps in the lookups.

```sh
python3 -B triangle.py
work=$(mktemp -d)
c++ -std=c++17 -O3 -DPACKED16 lowerT.cpp -o "$work/low"
"$work/low" 8 23 45
"$work/low" 9 23 03 04 24 34
"$work/low" 10 34 56 25 05 03 23 35
"$work/low" 11 03 13 23 24 34 45 14 04
```

The last four commands check the lower bounds. Allow several GB of RAM and several minutes for the last two lines. The [prefix driver](lowerT.cpp) starts the [search](delay16.cpp) and [checking traversal](walk16.h) on independently constructed boards. For the two short runs after 23 one can omit `-DPACKED16`. Adding `-DALTERNATE16` switches the red fixed-game check in the checking traversal to the separate [slack solver](replay15.cpp).

**Open strategy.** Each [manifest](triangle.txt) line gives the name of a [compressed proof](certificates/triangle), the maximum number of additional rounds, a search budget, and a prefix in alternating colors. If present, `except=061636` for example excludes only red edges 06, 16 and 36 on the very next red move. At an open node byte 255 specifies one legal blue reply for each admitted red move in the readers' common order, followed recursively by the proof for that reply before going on to the next move. There must be a red move. Both readers reconstruct the initial position, check every edge and enforce the deadline. They can reuse identical states, since depth is determined by the number of free edges. The root restriction cannot recur lower down.

**Targets.** With remaining degree $f_i$ and current score $d_i$ the demand in future blue incidences for a ceiling of three is

```math
 b_i=(f_i+d_i-3)/2.
```

Initially these are three except for two at vertex 2. A blue incidence reduces the demand by one. Byte $10i+j$ with equal indices adds three there and forces a ceiling of minus three. For distinct indices it asks for $b_i+b_j+5$ joint incidences, giving a final sum at most minus four. Ignore a free internal edge by charging it to red. Parallel crossings to one outsider can be split, guaranteeing one blue incidence on the pair and one at the outsider. In the variant $100+10i+j$ a further byte names an outsider $k$. Before contraction reserve a free internal edge with a free crossing to $k$. Splitting those two edges guarantees at least one joint blue incidence and gives no guaranteed credit at $k$. If both crossings exist either choice leaves the same contracted problem. These reservations use the [interleaving rule](joint.md#3-operations-used-in-the-certificate).

**Fixed play.** The [first reader](replayT.cpp) uses [remaining demands](replay_joint.cpp) and the [second reader](auditT.cpp) uses [incidence sets and margins](audit_joint.cpp). The latter checks actual replies for deficiency one. The remaining proof bytes use the [fixed-game format](joint.md#4-checking-the-strategy). The on-demand searches for the two stars, the fourth red move and the fallback use [the fixed solver](make_joint.cpp) with the same sufficient rules. Its fixed key includes the free graph and the demands and singles after simplification. Each retained demand is positive and at most four by the nonnegative slack test and at most nine free incidences. With at most one single per vertex, the fields fit in four bits. A search cutoff can miss an opportunity and never certifies a victory.

**Reusing continuations.** The [driver](triangle.py) admits a manifest root only when unrestricted and reads the first two levels of proper descendants from accepted transcripts. Every such descendant has all later moves available. The [two-star verification](twostars.md) supplies additional complete positions, including one more third-round win `03/04 05/46 06/07` via `twostars shift`. To reuse a win the program exhibits a bijection preserving the ten scores and the entire free graph. Both positions have Alice next. This transports the strategy by applying the bijection to red moves and its inverse to blue replies. Old edge colors have no other effect. Sorted profiles only filter candidates. Each lookup is a positive proof from an already checked position, with no circular dependence.

**Optional generation.** The search that found the proofs is unnecessary for their verification. For example, to search again for the 23 opening and check the new stream, run the following in the same shell.

```sh
c++ -std=c++17 -O3 makeT.cpp -o "$work/makeT"
c++ -std=c++17 -O3 replayT.cpp -o "$work/replayT"
c++ -std=c++17 -O3 auditT.cpp -o "$work/auditT"
"$work/makeT" "$work/c23" 8 250 23 45
"$work/replayT" "$work/c23" 8 23 45
"$work/auditT" "$work/c23" 8 23 45
```

A different successful search may produce a different set of reusable positions. The coverage counts above refer to the committed files. Neither these searches nor the deadline obstructions decide the two remaining openings, order sixteen, or the general winner in part (iii).
