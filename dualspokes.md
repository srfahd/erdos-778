# Two strict wins against every choice of local replies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the degree game of [Erdős 778](https://www.erdosproblems.com/778), one possible route to a Bob strategy is to couple two copies of a purported winning red strategy and force a contradiction. See [a successful instance on a smaller board](tenmoves.md#3-scheduling-two-complete-plays). We study the following version starting immediately after the opening.

Play two copies of $K_{m+2}$, both starting with $xy$ red. Call the other vertices leaves. The spokes from $x,y$ to the leaves are local. Edges between leaves are exterior. A single player Red controls the red moves on both boards and sees both histories. Use the [two-copy schedule](columnorder.md).

* When both copies await Blue and local moves remain, Blue chooses **any** remaining local move, in either copy. Red plays in that copy.
* After a red exterior move, play its blue counterpart on the other board. Red plays there next. A red local move returns the choice to Blue.
* If the local moves finish first, Blue may choose an exterior spare as in the schedule. Full boards are retired. We shall never need a choice of spare among two or more edges.

**Theorem.** For $m\ge512$, Red can obtain a strict win in **both** legal games against every Blue player following this schedule. There is no requirement to split a column or to finish one column before opening another. [Using Tutte's factor theorem](fewerspokes.md) reduces the bound to 41 leaves.

Thus the schedule alone cannot refute two red wins, even allowing full freedom in choosing the local blue moves. In the actual problem Alice has a single board, Bob can take exterior edges of his own choice and the winner for arbitrary orders remains open.

The proof uses [a finite lemma](dualspokes.py) on at most 15 columns, proved by exhaustive recursion. The passage to all large orders and the realization of both legal plays are analytic.

## The local game

Ignore exterior moves for now. Blue moves first, then Red, alternating until all $4m$ spokes are taken. Either player may choose either board. Label the centers $0,1$ on I and $2,3$ on II. The column of a leaf has one move at each label. A label starts at one and gains one per red move there, losing one per blue. Let $u$ be the four final scores. A positive column has at least three reds. Its leaf gets total spoke score at least two across the copies.

We shall force at least one of the following outcomes.

1. There are two or more positive columns and every label has at least eight red spokes.
2. There is at most one positive column and all label scores are bounded in absolute value by 40. In addition at least one of the following holds.
   * Each board has label sum at least two and a label of score at least seven.
   * On one board the labels have sum at least two and maximum $M\ge7$. The other board has minimum label score at least $4-M$ if there is no positive column, or $2-M$ if there is one.

A second positive column encountered in the proof is handled by the first outcome. We justify its extra eight-spoke condition below.

### Waiting

By symmetry let Blue start at label 0. Put this column aside. Red starts fresh columns one at a time. If Blue answers elsewhere, Red can get a positive column. Indeed after a departure on the first move Red takes a second red in this column, then a third regardless of the reply. A departure after a second red allows the third red immediately.

As long as Blue stays, count only the completed fresh columns and the initial unit scores, omitting the column put aside. Use the labels in increasing score order with ties broken arbitrarily. In each new column take the first, then the least still available. Thus the red positions in this order are $(1,2)$ or $(1,3)$. The sorted vectors stay in the set
```math
 (1,1,1,1),\qquad (0,0,2,2),\qquad (-1,1,1,3).
```
Indeed the first and third give the second, and the second gives either the first or the third. Stop waiting at fourteen untouched columns. If there has been no departure, apply the finite lemma below.

### An early departure

On the first departure during waiting, secure three reds and let Blue reply. At most five columns outside the completed waiting columns have been touched, counting the opening column, the positive one and up to three more touched by Blue. At least eleven fresh columns remain. Reserve all free moves in those at most five columns.

If Blue ever leaves a new column in response to a red move there, take a second positive column as above. Otherwise continue the same waiting rule, still counting just the undisturbed waiting columns, until eleven fresh columns remain.

Red will play the reserve last. It has odd size since it is now Red's turn. Pair its moves within labels, leaving one or three unpaired. Take one unpaired move first. Then answer any attack on an intact pair by its mate, playing arbitrarily when free. Each pair gets at least one red. Credit zero for each such pair, plus one for the chosen singleton and minus one for each other singleton.

Add the reserve credits and the scores of the already played moves in those at most five columns to the waiting vector. The resulting lower bounds $d_i$ have common parity and
```math
 -6\le d_i\le 8,\qquad S=\sum_i d_i\in\{2,4\}.
```
Indeed the current scores total three before credits, and each label has exactly one move per column. Later extra gains in the reserve only help.

Use the positive-sum argument of [the batch lemma](columnbatch.md) on the last eleven columns. We include the peak estimate. If the maximum and minimum of $d$ sum to a positive number, open at a maximum in each column, maintaining this property and reaching at least seven. Otherwise set $B=-\min d\le6$. For each label $i$ open $(B-d_i)/2$ columns there, without yet finishing these columns. The batch size $b=2B-S/2$ is at most eleven.

If $C_i$ counts blue replies there, some $y$ has $2C_y<B+d_y$, by summation. Take $y$ in every batch column where still free, finish the other batch columns, and open at $y$ in every remaining fresh column. Under same-column replies the resulting bound at $y$ is
```math
 d_y+11-2C_y\ \ge\ 13-B\ \ge\ 7.
```
Every other label $i$ has score at least $d_i+B-d_i-11=B-11$ from its openings and credits. Thus $y$ sums to at least two with every other label, as required with a positive column. All actual scores are bounded by $3+5+11$ in absolute value.

### The finite lemma

For each of the three waiting vectors in every order, with the opening column left at one blue at 0 and fourteen untouched columns, Red can reach the listed outcomes, counting a second positive as an immediate success for now. Run

```sh
python3 -B dualspokes.py
```

The [recursion](dualspokes.py) treats the two labels of the second board as interchangeable at the root. All keys use full tuples. Its predicates have the following meanings.

* `safe` excludes the opening blue from the score argument. For more than two fresh columns, choose a first red, testing every departure and every same-column blue. In the latter case choose a second red, testing both departures and the forced closure by Blue. A closure changes the score by one at both red labels and minus one elsewhere.
* `departed` tests every outside blue move, in the reserve or a fresh column. `pre` follows the threat up to three reds and the reply. The reserve records the number of moves at each label. This suffices since the same column is always attacked and one positive already suffices for the later score test.
* `force` is used once there is a positive column. It takes the remaining fresh columns sequentially, assuming Blue stays, since a departure gives a second positive. It uses the choices of first red, universal first blue, then second red, after which Blue has no choice in this column. `terminal` plays all reserve moves by minimax on the remaining multiplicities. It tests the second outcome with one positive.
* When `safe` gets down to two fresh columns, `local` plays freely on these and the initial column by exact minimax. Its tuples are the masks of free labels and current column scores. It counts positives when columns close. A second positive suffices. Otherwise `target` checks the inequalities in the second outcome. The absolute bound follows from $3+15\le40$.

The run used 12 roots, 6,215 entries of `safe`, 882,911 of `local`, 1,143,568 of `pre`, 792,193 of `force` and 1,348,613 of `terminal`.

### Two positives

Whenever we rely on this shortcut and 64 or more columns are still untouched, Red can get eight red spokes per label. In the next 32 red turns always use a fresh column, assigning eight turns to each label. Even if Blue plays first, before the last of these turns at most 63 such columns have been touched.

Otherwise the waiting columns already suffice. Apart from them there can be at most 63 fresh columns, at most five columns from a first departure and at most another fifteen in the final batch, finite lemma or a second attack. Thus at least $m-83$ undisturbed waiting columns have been completed. If there are $q$ such columns then each label has at least $(q-2)/2$ reds there by the waiting vectors. This proves the claimed eight in all cases. Extra positive columns during the reserve need no detection in the finite calculation, since at that stage the waiting columns suffice as well.

## A degree adjustment lemma

On $q\ge500$ vertices prescribe at most five edge colors incident to each vertex. Give each vertex $i$ a required red degree $r_i$ with $|r_i-q/2|\le 10$, and suppose their sum is even. Then a coloring realizing these requirements exists.

Start with a coloring respecting the prescriptions and having exactly $\sum r_i/2$ red edges. This count fits since at most $5q/2$ colors are prescribed. Among such colorings minimize the sum of squares of the errors in red degree.

If some errors are nonzero, pick a vertex $x$ with positive error and $y$ with negative error. Write $a\to b$ if for some $w$ the red edge $aw$ and blue edge $bw$ are both unprescribed. Interchanging them transfers a unit of degree. Neither $x\to y$ nor $x\to z\to y$ is possible. In the latter case the two transfers can be made together. The edges at $z$ have opposite colors, and even with witnesses $y,x$ the shared edge $xy$ would have to have opposite colors. In either case transferring a unit strictly improves the objective.

Write $D_i$ for the current degrees. The lack of a direct transfer gives $D_x\le D_y+11$ by comparing their neighborhoods and allowing the five prescriptions at each end and the edge $xy$. Applying this to every positive and negative error shows
```math
 q/2-21\le D_i\le q/2+21
```
for all vertices.

Let $A$ be the unprescribed red neighbors of $x$ and $B$ the unprescribed blue neighbors of $y$. They are disjoint, with sizes at least $q/2-15$ and $q/2-16$ respectively, by the signs of the errors. For every $z$ either there are no unprescribed red edges from $z$ to $B$ or there are no unprescribed blue edges from $z$ to $A$. Otherwise we have the two transfers, or a direct one when $z$ is an endpoint. So $z$ has at most
```math
 \max(5,q/2+21-(|A|-6))\le42
```
red neighbors in $B$. Summing gives $42q\ge |B|(q/2-21)$, impossible for $q\ge500$. This proves the lemma.

## Accommodating earlier exterior moves

Whenever a local red move is desired on the other board, first play an exterior edge in red, causing the blue counterpart and switching the red turn. Call this a transfer. For the $2m$ local red turns, use at most one such transfer each, including the switch to the board of the very last red spoke if needed. Take these edges in order from the cyclic offsets 1 and 2 on the leaves. They give $2m$ distinct edges of maximum degree four. Both boards still have unused edges throughout.

**Pause before the last red spoke** in the board where it is now Red's turn. The local coloring is determined, including this forced last move. Write $E=\binom m2$ and $\delta=E\bmod 2$. If the number of red spokes on board I will be $l$, the required number of red exterior edges on I is
```math
 R=\left\lceil\frac{E+2m+1}{2}\right\rceil-1-l
 =\lfloor E/2\rfloor +m-l .
```
The requirements on the two boards therefore sum to $E-\delta$.

We now prescribe colors on all exterior edges. They will be opposite except for $\delta$ double blues. A leaf's combined final score is then its combined spoke score, less two if incident to a double blue. Each score has parity $m+1$. Recall that a strict win means maximum plus minimum at least two.

### Special leaves

We may interchange the board names. Choose at most two special leaves as follows.

* With two or more positives, take two of them $u,v$. Give $u$ score $M=m-13$ on I and $v$ score $M$ on II. Their scores on the other boards are at least $2-M$. Every center has score at least $17-m$ by the eight spokes, which also suffices.
* With at most one positive, if both boards have label sum at least two and label maximum at least seven, use no special leaf.
* Otherwise call the board with the guaranteed maximum label $M$ board I. With one positive, give this leaf score $M$ on II. With no positive, give any one leaf score $M-2$ on II. In the latter case all columns have combined score zero, since there are $2m$ reds. The special leaf has score at least $2-M$ on I in either case. The label bounds on II are precisely what is needed for the indicated peak there.

Make the double blue if needed on an unused edge between ordinary leaves. When there is at most one positive, use two columns of combined score zero. This is possible since the total combined score is zero and there are at most two negative columns then. Keep the colors of all early transfers. Color the edge between special leaves arbitrarily if free. Now meet the required special scores independently. Each special leaf in the board of its prescribed score has at most seven edges already colored, including its spokes, transfers and the possible edge to another special leaf. The prescribed counts of each color are at least seven, even for $M=m-13$. Give each such exterior edge the opposite color on the other board.

### Ordinary leaves

On I the sum of all scores must be $2(1-\delta)$. Subtract the scores of the centers and special leaves. Divide the remainder among the $q$ ordinary leaves as equally as possible subject to parity $m+1$, using values differing by at most two. The required parity of the sum follows from $(m+2)(m+1)$ even.

With at most one positive, the remainder has absolute value at most $2+80+40<q$, so the scores on I have absolute value at most two, or one for odd scores. The ordinary scores on II are then at least minus six, or minus five for odd scores. Indeed combined spoke scores are at least minus four and the double blue uses zero columns. When there is no positive, these bounds improve to minus four or minus three. Thus for peaks at least seven both boards win, and for the smaller peak $M-2$ with no positive these improved bounds still suffice, since even $M$ is at least eight.

With at least two positives the two special scores on I sum to between two and four. The ordinary remainder has absolute value at most $2m+8<3q$, so I gets scores of absolute value at most four. The ordinary scores on II are at least minus ten. This suffices for $M=m-13$.

To realize these scores in I, convert each required ordinary score $s$ to red degree $(m+1+s)/2$ and subtract the red incidences at centers and special leaves. The remaining targets differ from $q/2$ by at most ten, since $m-q\le2$ and at most four incidences are subtracted. Their sum is twice the required number of red edges inside the ordinary set, by the total score calculation. At most five colors per vertex are fixed there, including the possible double blue. Apply the adjustment lemma and use opposite colors for all remaining edges in II. The total score ensures the red count $R$ in I, hence also the required count in II.

## Playing the colors in order

Return to the pause. With $H$ common exterior edges free, one board awaits Red and has one more local move, which is red. The other awaits Blue and has no local moves. The numbers of still required red exterior moves are therefore
```math
 \lceil (H+1)/2\rceil-1=\lfloor H/2\rfloor
```
on the first and $\lfloor H/2\rfloor$ on the second. Thus $H\bmod 2=\delta$.

Alternate transfers using the prescribed red colors, starting in the board awaiting Red. Each prescribed red exterior edge is still free in both boards when needed, since its counterpart is blue. After these $2\lfloor H/2\rfloor$ transfers play the last red spoke on the first board. If $H$ was even the boards have filled in legal order. If odd, each board has just the same one edge left, which must be played blue in both. This realizes both strict wins.
