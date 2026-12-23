# Excluding two unmatched triples with four possible defects

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the hypotheses and conclusions of [the four-center theorem](fourinner.md). Let $p,q$ count full rows of initial score two and minus two, respectively. Match positive and negative triples with the same support as far as possible. Let $n_i$ be the number of such pairs missing column $i$, and $t$ the number of neutral full rows.

**Theorem.** At least four triples remain unmatched.

The number remaining is even. By [the matched-triple theorem](matchedmix.md) it is positive. Suppose exactly two remain. By [the triple deficit theorem](tripledeficit.md), we need only consider $q>p$. Since the sum of initial scores on the rows is zero we have $q=p+1$, and both unmatched triples are positive. Denote their missing columns by $i,j$ with $i\le j$. We know $p\le 2$ from [the full-row bound](fourbound.md).

Use the main board and the two strategies of [the matched-triple proof](matchedmix.md). Bob second has a strategy $S$ forcing strictness, with all retained rows zero whenever the minimum is minus two. Bob first cannot force a heavy win. Split identical single positions at each column in pairs, keeping at most one stub. At every stage the parity of the number of moves at each column equals that of its current score.

## First projections

The center scores lie in $[-6,4]$ by [the center bound](evenfour.md#bounding-the-center-scores). In fact their minimum is at least minus four. For positive $p$ use the full-row bound. Otherwise all rows have upper bound four. If the lowest center has score minus five, Bob opens there. If it has score minus six, no preliminary move is needed. Split the remaining positions separately at each column, leaving at most one single on each. Even when Bob has to start he can guarantee a blue per pair by answering red openings and playing freely otherwise. This gives a heavy win.

Omit opposite full pairs and matched triples, and keep $u=t\bmod 2$ neutral rows. First test $S$ on the resulting board with the two unmatched triples also reduced to singles, allowed since their lower bound is minus two. Then try retaining those two triples. As in [the earlier tests](tripledeficit.md), opposite rows and bounded rows may be omitted when testing $S$, while leaving the appropriate stubs.

The function `screen` in [the reader](positivepair.py) starts with 62 choices of sorted center scores and $u$. Put the numbers of missed columns in nonincreasing order within tied score blocks. There are 34 surviving choices including $i,j$. Test each prohibited location of a possible additional matched pair by keeping one such pair in isolation in addition to the retained rows. All 40 tests fail for Bob. The resulting restrictions are

| Center scores | Allowed $i,j$ and indices with $n_k>0$ |
| --- | --- |
| $(-4,-2,2,2)$ or $(-3,-3,2,2)$ | 2, 3 |
| $(-4,-1,1,2)$ or $(-4,0,0,2)$ | 0, 3 |
| $(-4,0,1,1)$ | 0, 1, 2, 3 |

If $p>0$, also keep one opposite pair of full rows. This leaves only $(-4,0,0,2)$ with $i=j=0$, for both parities.

On either vector with two scores of two we now have $p=0$. On the original main board, Bob first pairs the two moves at 0 and 1 within each positive triple and each neutral full row. Split the remaining moves in those two columns together, and split separately in each of columns 2 and 3. No row exceeds two, and the sum of columns 0 and 1 is at most minus six. This forces a heavy win.

Write $A=(-1,1,2)$, $B=(0,0,2)$ and $C=(0,1,1)$ for the three possibilities at columns 1,2,3.

## The case with no positive full row

Write $s=(n_0,n_1,n_2,n_3,t)$, $P_a=n_a+[i=a]+[j=a]$ and $h=P_1+P_2+P_3$. Bob first attacks column 0 as in [the lower bound for matched triples](matchedmix.md#a-necessary-lower-bound-from-bob-first), preferring positive triples, then neutral full rows. Alice has to stay there. Indeed all rows have upper bound four, so after a departure Bob forces minus six there and upper bounds of four at the other columns.

When 0 fills, let $k,l$ count marks of sizes two and three on columns 1,2,3. A mark is the remaining support of a row that can reach four if all its remaining moves are red. We have
```math
 k+l\le L=P_0+\lfloor(h+t)/2\rfloor,\qquad
 2k+l\le J=L+\lfloor h/2\rfloor .
```
For $A,B$ every pair mark is on columns 1,2. For $C$ at most $P_1$ pair marks are on 2,3. Bob moves first in this three-column game. The same three-column tests give the following necessary conditions.

* For $A$ and $B$ we need $J\ge7$.
* For $C$ we need $J\ge8$ or $L\ge7$ or $P_1\ge3$.

Use also the [prescribed-color bound](matchedmix.md#initial-tests) at each column. The number of moves is
```math
 d_a=r_a+((c_a-r_a)\bmod 2),\qquad
 r_a=2\sum_{k\ne a} n_k+t+3-[i=a]-[j=a].
```
It is positive and $-d_a\le c_a\le d_a-2$. Cap the $n_a$ at eight and $t$ at sixteen or seventeen according to parity. The necessary conditions persist as in the matched-triple proof. The function `minimal` enumerates minimal vectors satisfying these conditions for the 26 cases left. The inequalities are monotone in the five coordinates at fixed parity.

We contradict $S$ on each vector by decreasing the $n_a$ and decreasing $t$ by an even amount. These are opposite-pair omissions. Below are the counts of cases, minimal vectors and smaller boards used in the two tests described next.

| Tail | Cases | Minimal vectors | Immediate | Delayed |
| --- | ---: | ---: | ---: | ---: |
| $A$ | 6 | 102 | 16 | 1 |
| $B$ | 6 | 102 | 53 | 0 |
| $C$ | 14 | 1596 | 199 | 14 |

**Immediate test.** Alice starts at 0 in the negative full row. This leaves a row of score minus one and three remaining moves. Hence every row now has lower bound minus four. For every blue answer at 0 apply the [earlier strategy](matchedmix.md#alices-strategy-on-the-smaller-boards) directly. For any blue departure use the departure test there.

**Delayed test.** In the 15 extra tests Alice may play at 0 in a positive or neutral row before playing on the negative full row. As long as Bob stays at 0 she can still try the immediate test if that position is available. Alternatively, she can finish by splitting the remaining moves at 0, where the score is now fixed at minus four. Keep all marks already determined and reduce all other rows to singles except the negative full row. That row could finish at minus six. Give it a blue at 0 if necessary and track its three other positions with starting score minus three. If the true color at 0 is red this can only help Alice. Indeed the actual minimum could then be higher, and the maximum cannot be lower. The fixed score of minus four rules out a light outcome. All these finishes are tested with Alice next.

For a blue departure after a positive or neutral opening use the earlier reductions, with two more options. One may reduce all rows of lower bound minus two or better to singles. One may instead drop two rows with current scores $v,w$ and free supports $U,V$ whenever
```math
 v+w\ge |U\mathbin{\triangle}V|.
```
Split the two moves at each common column. Treat the other moves as singles. The omitted rows have nonnegative final sum, so neither can supply the minimum that makes an outcome strict. This proves that $S$ would still have to pass each selected test. The reader needs at most ten rows after a departure. The checks give a contradiction to $S$ on every minimal vector.

## One or two positive full rows

Now $i=j=0$, the center scores are $(-4,0,0,2)$ and $n_1=n_2=0$. Keep for $S$ one positive and two negative full rows, the two unmatched triples and $u=t\bmod 2$ neutral rows. Add in turn one matched pair missing 0, one matched pair missing 3, or two additional neutral rows. This tests each possible additional type individually, omitting all other opposite pairs. All six tests fail for Bob second. Thus there are no matched triples, and $t\le 1$.

Bob first takes column 0 in a positive full row. If there are two such rows, take column 0 in the other on his second turn unless Alice has just taken it. We handle that exception below.

In the ordinary case Alice must keep playing at 0 until it fills. Indeed, after a departure Bob takes one more position there, following the rule above if it applies. This guarantees minus six and leaves all rows bounded above by four, so the departure argument works even on Alice's first turn. If Alice never departs, column 0 finishes at minus four. There are no pair marks and at most five triple marks, from the two unmatched triples, the one or two positive full rows and the possible neutral full row. The same three-column test as above gives a heavy win.

In the exception $p=2$. Alice's first move is at 0 in the second positive full row. Bob plays column 3 in that row. The center scores are now $(-4,0,0,1)$, with Alice next. Use this reduced board.

* Keep the second positive full row at score two on columns 1,2. Keep the first positive full row and both unmatched triples, each of score one on columns 1,2,3.
* When $t=1$ also keep the neutral full row and one negative full row.
* Treat the other negative full rows as singles at their respective columns, together with the existing stubs. Split identical singles as before. These rows have upper bound two, so they cannot spoil a heavy win.
* Include a dummy completed row of score two. This forces the strict test to require a heavy win. Any strict outcome on this board has minimum at most minus four and therefore also gives a heavy win on the actual board.

The function `last` verifies that Bob second wins the two reduced boards, as well as the six earlier failures of $S$. This rules out the exception and completes the proof.

## Running the checks

Use the [signed row reader](tripledeficit.md#checks) and the [new enumerator](positivepair.py) with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 tripledeficit.cpp -o "$work/check"
python3 -B positivepair.py "$work/check"
```
The first eight lines record the two heavy tests and six strict tests in the last case. The final line is `15 15071 248232178`, counting the delayed tests, distinct minimax queries and cache misses including recomputations.
