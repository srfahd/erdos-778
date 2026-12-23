# Quadratic delay for adaptive commitments to groups of four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice and Bob alternate claiming edges of $K_n$, Alice first. Each red edge adds one to the scores of its endpoints and each blue edge subtracts one. Bob needs $\max d+\min d\le0$ at the end. Consider a commitment declaring disjoint groups of four, leaving at most $k$ vertices outside. Bob has to guarantee a nonpositive final sum on **each** group against every continuation, as well as win the original game. He may choose the groups using the full history and change his replies and scoring targets arbitrarily.

**Theorem.** For $2\le k=o(n)$ Alice can prevent such a commitment for at least
```math
  (1-o(1))\frac{n^2}{3136k}
```
moves. For $k=1$ the corresponding bound is $(1-o(1))n^2/3528$, and for $k=0$ it is $(1-o(1))n^2/1568$. In particular for fixed $k$ a positive fraction of the board is necessary. The conclusion places no restriction on a strategy that avoids such commitments. All statements still hold with nonnegative initial bonuses, which we can discard since both demands on Bob are monotone in the scores.

This differs from the [tree obstruction](treegroups.md). Here the groups can always be made to sum to zero from the start by splitting every block between groups, every internal block and every set of edges from a group to a remaining vertex. It is the simultaneous requirement of winning on individual scores that we exploit.

## A position with many untouched groups

Suppose it is Alice's turn after equally many red and blue moves. Assume Bob promises nonpositive final sums on $h\ge3$ groups of four with **no incident edges played**. Put all $q=n-4h$ other vertices in a set $Q$. We impose no conditions on the moves already played inside $Q$ or on any further promises Bob might make there.

**Lemma.** Alice wins from this position under the promises if $q=0$, or if $q\ge1$ and
```math
 q+4\le 2h/3,\qquad q+4+2\sqrt{2h\log q}\le h .
```

At any Alice turn each promised group must have nonpositive current sum. Alice could preserve a positive sum by always taking a free edge of largest incidence with that group. Thus when playing on the $4h$ vertices alone, Bob must answer in exactly the same block as Alice. Starting with zero group sums, both endpoints of his edge are needed to cancel the increases.

Apply the [crossing lemma and internal finish](fourblocks.md#crossing-two-groups) to these $h$ groups. There is an integer $H\ge\lceil h/2\rceil$ such that in ordinary signed scores every vertex finishes this stage at least at $1-2H$ and a designated vertex in a group $L$ reaches at least $1+2H$. Just before the internal blocks every group had sum zero and all scores were at most $2H$. Hence its third smallest score was at least $-2H/3$, as the three smallest sum to at least $-2H$. Mark the two smallest vertices in each group at that time, breaking ties arbitrarily. After the internal blocks every unmarked vertex is at least at $-2H/3-3$.

If $q=0$ this proves the lemma. Otherwise each group still has score sum zero and the only remaining edges touching it are its $4q$ links to $Q$. Whenever Alice plays a link Bob must respond on a link from the same group. Thus we can play these rectangles in any order, each as a complete game with Alice first. Set $\epsilon=q\bmod 2$.

## Playing the links

In $L$ split all rows equally if $q$ is even. For odd $q$, reserve one column and split all remaining rows equally. Split that column two and two, taking the edge of the designated high vertex first. These prescriptions follow by pairing the moves as indicated. Alice can force all pairs to split as first player by opening one pair, answering every newly opened pair with its mate and opening another when Bob takes her outstanding mate. Thus the designated vertex reaches at least $1+2H+\epsilon$ and no vertex in $L$ loses more than $\epsilon$.

In any other group give the vertices $i$ in $Q$ arbitrary weights $w_i$, fixed for the duration of this rectangle. Write $a_i$ for the contribution to $i$ from this group. Alice can simultaneously achieve

* a loss at most $\epsilon$ on each marked vertex,
* $|a_i|\le2$ for all $i$ and $\sum_i w_i a_i\ge0$.

Indeed set aside one column if $q$ is odd, pairing its four entries vertically into two pairs. In each remaining column pair the two unmarked entries. The rest consists of two identical even lists of weights at the two marked vertices. Start the first list in red and leave the second to be started in blue. At every blue move in a list play in the same list if possible, choosing an entry of greatest remaining weight, and likewise maximize weight on the opening move. Answer each blue move in a move pair with its mate.

While the first list is unfinished its remaining size is odd at each blue turn, and the second list has even remaining size. If Blue finishes the first list, all remaining moves can be paired, pairing the rest of the second list in decreasing order of weight. Alice then forces every pair to split by the same first-player procedure. If the lists were empty from the start, simply split all pairs.

In each list Alice takes exactly half. Her $j$-th choice in the first list has weight at least the $(2j-1)$-st largest in the common list. In the second list her $j$-th choice during the greedy phase has weight at least the $2j$-th largest. After $b$ such choices the $i$-th pair of the remaining list in sorted order contributes a red weight at least the $(2b+2i)$-th largest in the original list. Thus the sum of red weights in the two lists is at least the weight of one whole list. This proves the claimed properties since the vertical pairs cancel at each column.

Every unmarked vertex outside $L$ keeps a score at least
```math
 -2H/3-3-q\ge 1-2H
```
by the first bound on $q$ and $2H\ge h$.

## Controlling the remaining vertices

Ignore the rectangle of $L$ for the moment. For each vertex $i$ of $Q$ write $z_i$ for its accumulated score change in all the other rectangles so far, starting at zero. Use weights $w_i=\exp(-\lambda z_i)$ for any fixed $\lambda>0$. By convexity on $[-2,2]$,
```math
 \sum_i w_i e^{-\lambda a_i}
 \le \sum_i w_i\left(\cosh(2\lambda)-\tfrac12 a_i\sinh(2\lambda)\right)
 \le e^{2\lambda^2}\sum_i w_i .
```
Hence $z_i\ge-(\log q)/\lambda-2h\lambda$ after these rectangles. For $q>1$ take $\lambda=\sqrt{(\log q)/(2h)}$ to get $z_i\ge-2\sqrt{2h\log q}$. For $q=1$ the column always splits evenly, giving the same bound.

Each vertex of $Q$ loses at most four in the rectangle of $L$, and at most $q-1$ on all edges internal to $Q$, including those already played. Finish arbitrarily. By the second bound on $q$ every vertex of $Q$ has final score at least $1-h\ge1-2H$. The minimum over all vertices is at least $1-2H-\epsilon$ while the designated high vertex reaches $1+2H+\epsilon$. This proves the lemma.

## From the position to a deadline

Use the [small-set strategy](smallset.md) to keep all red endpoints inside $p$ vertices and all current red degrees at most $d$. At commitment, if needed let Bob make his next reply. At the resulting Alice turn all group sums are nonpositive. There are at most $p$ groups meeting the support of red. Every other group that has been touched has negative sum, since it has only blue incidences. The total deficit of the groups is at most $kd$ since the total score is zero and each remaining vertex scores at most $d$. Thus if $h$ counts untouched groups,
```math
 q=n-4h\le4(p+kd)+k.
```

For sufficiently large $n$ it suffices to have $7q\le n-24$. Indeed this gives $q+4\le 2h/3$, and $h$ grows linearly so that the logarithmic error in the second condition is smaller than $h/3$. Thus a commitment is impossible throughout the opening if
```math
 28(p+kd)+7k\le n-24.
```

Write $T=\lfloor(n-24-7k)/28\rfloor$. For $2\le k=o(n)$ use $p=\lfloor T/2\rfloor$ and $d=\lfloor T/(2k)\rfloor-1$. For $k=1$ take $p=\lfloor2T/3\rfloor$ and $d=\lfloor T/3\rfloor-1$. In each range $d$ tends to infinity and $2d\le p-1$. The longer strategy in the small-set proof guarantees at least $pd-p\sqrt{2d}-2$ moves, giving the asserted constants. For $k=0$ simply use all edges within $p=T$ vertices to keep the red support there for at least $\binom p2$ moves. If $k=0$ and the order is not divisible by four there is no such commitment in any case.

The only finite computation used in this argument is the [crossing lemma](fourblocks.cpp). The [separate tests](rectangles.py) illustrate the two-list rule and the choice of parameters.

Run `python3 -B rectangles.py` with assertions enabled. Both even and odd numbers of columns are tested through seven. The script allows all blue choices in the two lists and all orientations after switching to pairs. For each of six and seven columns it checks 12,720 completions, suppressing the vertical pairs. Every prefix in decreasing weight order has nonnegative total change, which proves the weighted inequality for the tested choices by summation by parts. The script also checks 2,122 parameter choices beginning at order 40,000.
