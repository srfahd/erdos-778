# Bob wins the maximum-degree game on sixteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** Bob wins [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{16}$. In fact he wins the marked game $P_{12}$ defined below.

This computer-assisted proof extends the range [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md) to **4 through 16**. It leaves the general question of [Cambie and Provoost, Conjecture 7](https://arxiv.org/abs/2505.03497) open. The key change is to play at a vertex of the interrupted star before deciding which two vertices to withdraw. The resulting strategy never enters the [old ten-vertex triangle game](triangle.md). It works regardless of who wins that auxiliary game.

Run the complete check from the repository root with Python 3, gzip and a GCC or Clang C++17 compiler supporting 128-bit integers. Keep assertions enabled.

```sh
sh check16.sh win
```

## 1. A marked game on twelve vertices suffices

The players claim one free edge at a time until the complete graph is colored. Alice moves first in red and Bob second in blue. Write $D_i$ for the red degree minus blue degree at vertex $i$. Red and blue degrees on $K_{16}$ are $(15+D_i)/2$ and $(15-D_i)/2$. Bob wins ties, so his condition is

```math
\max_i D_i + \min_i D_i \le 0.
```

The condition is preserved by decreasing scores. It suffices to prove it on each part of a partition, using the full scores. Indeed take the part containing a global maximum. A pair of vertices passes exactly when its sum is nonpositive.

A **split** on two free edges means answering the first red move there with the other edge. On disjoint lists of moves Bob responds in the list Alice used. When a simulated strategy passes, Bob takes any spare real edge, keeping it free in the simulation. The same applies if a simulated reply is already blue. Every real red move is available in the simulation. If real play ends first, finish the simulation hypothetically. Every simulated blue edge is real blue and extra blue edges can only decrease scores. This justifies interleaving even with ignored edges and nested reservations.

Write $P_m$ for the game on a fresh $K_m$ with Alice first and the same comparison, adding two to the signed score at a vertex $a$ designated before play. Here is the [four-vertex transfer](adaptive.md#2-two-and-four-extra-vertices) specialized to $m=12$.

Write the first red edge as `ux`. Take `uv` with `v` fresh. Split `uy,vy` for each `y` outside `u,v,x`. The pair `u,v` has sum at most $1-2+1=0$ even if `s = vx` is red. Wait until Alice plays outside these splits. Her next such move and Bob's answer have one of the following forms, with distinct letters denoting distinct vertices in each row.

| Alice | Bob | Second pair withdrawn | Extra split | Mark |
| --- | --- | --- | --- | --- |
| s | xb | x,b | none | any survivor |
| xb | xc | x,c | s,cb | b |
| bc | xb | x,b | s,xc | c |

Split both free edges to each survivor from the second pair whenever available outside the extra split. The second pair has sum zero in each row, including the contribution from `ux`. Each extra split contributes zero to that sum. All twelve survivors have external contribution zero except the possible mark, whose contribution is at most two. The twelve form an untouched clique and Alice plays first there. Thus $P_{12}$ suffices.

## 2. Stopping at the interrupted star

Within $P_{12}$ scores start at two on $a$ and zero elsewhere. A red edge adds one at each endpoint and a blue edge subtracts one. All final scores are odd. When we **withdraw** two vertices in this section and the next, their internal edge has been played and the two edges to each survivor are both free or both played. Split every such free pair. This freezes the withdrawn sum and gives zero further adjustment to every survivor. Play on the remaining edges with the current scores.

At the marked vertex `a` play up to two rounds of red and blue spokes, taking a fresh spoke whenever Alice has just played one. Name the red neighbors `b,d` and the blue neighbors `c,e` as available. After two rounds these two classes may be permuted **independently**, so `b,c` need not come from the same round. Other letters are fresh leaves. Up to these choices, the first red move between leaves or the third red move of any kind is covered by this table.

| Completed spoke rounds | Red move | Blue reply | Withdraw | Task |
| ---: | --- | --- | --- | --- |
| 0 | bc | ad | a,d | Q |
| 1 | bd, de | bc | a,c | Q |
| 1 | cd | ad | c,d | Q |
| 1 | bc | cd | wait | Section 3 |
| 2 | bc | cd | wait | Section 3 |
| 2 | ce | af | c,e | S |
| 2 | cf | af | c,f | S |
| 2 | bd, bf, fg, af | ce | c,e | C |

The unchanged [Q, S and C cases](sixteen.md#1-the-opening) have Alice next on ten vertices. In Q a single red edge remains. In S a star of two red edges and one blue edge remains. Their withdrawn sums are zero. In C three red edges remain, two of them meeting. The four shapes are triangle, path, two adjacent edges with a disjoint edge, and star. The withdrawn sum is $-4$, so one withdrawn score is at most $-3$ by parity. It suffices in C to bound the ten remaining scores above by three. A maximum in the withdrawn pair is covered by its sum.

## 3. Changing the reply to bc

Answer `bc` by `cd`. In the first case `d` is fresh. In the second it is the **other red neighbor** of `a` and `e` is the other blue neighbor. For bookkeeping let $H(u,v;z)$ be the ten-vertex clique with initial scores $+2$ on $u$ and $-2$ on $v$, and one red edge $z$ already played. Thus add one to both endpoints of $z$ and delete $z$ from the free graph. In every task below Alice has the next move.

**One spoke round.** The moves are `ab/ac, bc/cd`, writing red before blue. If the next red edge $z$ avoids `c`, choose `x` among `a,b` off $z$, with `u` the other vertex. This is possible since `ab` is taken. Answer `xd` and withdraw `x,c`. At this point `x` has score one and `c` has score minus one. Their only played edges to survivors go to `u,d`. This leaves $H(u,d;z)$.

Otherwise Alice plays `ce` with `e` fresh. Bob plays `ae`. Now use the table, with `f` fresh.

| Next red edge | Blue reply | Withdraw | Task | Leading labels |
| --- | --- | --- | --- | --- |
| ad | bd | b,d | Z | a,c,e |
| af | be | b,e | P | a,c,f,d |
| cf | be | a,e | S | c,b,d,f |
| $z$ avoiding a,c | ad | a,c | $H(b,d;z)$ | |

**Two spoke rounds.** The already played edges are red `ab,ad,bc` and blue `ac,ae,cd`. Use the following table.

| Next red edge | Blue reply | Withdraw | Task | Leading labels |
| --- | --- | --- | --- | --- |
| af | bd | b,c | F | a,d,e,f |
| ce | bd | b,d | Z | a,c,e |
| cf | bd | b,d | R | a,c,e,f |
| $z$ avoiding a,c | ce | a,c | $H(b,e;z)$ | |

In both tables the withdrawn sum is zero. For example, in the last row of the second table `a,c` have scores two and minus two, and both have used edges to `b,d,e`. The scores on `b,d,e` before counting $z$ are two, zero and minus two. The other rows can be read off by the same endpoint count. Here are the exact tasks, with leading labels numbered from zero in their displayed order. All unlisted scores are zero.

| Task | Edges missing from the clique | Starting scores |
| --- | --- | --- |
| Z | 01, 02, 12 | 2, 0, 0 |
| S | 01, 02, 03 | 1, 1, −1, 1 |
| F | 01, 02, 03 | 3, −1, −1, 1 |
| P | 01, 02, 13 | 2, 0, 1, −1 |
| R | 01, 02, 13 | 2, 0, −1, 1 |

In Z withdraw 1 and 2 as well. Their sum is zero and their free neighborhoods agree. This gives exactly $P_8$, covered by the [earlier certificate](certificates/degree/P8.blue.gz). For $H$ label $u,v$ as 0,1. The four possibilities for $z$ up to symmetry are `01,02,12,23`. Denote the resulting games by H01, H02, H12, H23.

## 4. Checking the remaining tasks

Use the [joint target and certificate rules](joint.md#3-operations-used-in-the-certificate). For a vertex with current score $d_i$ and free degree $f_i$, put

```math
 b_i=(d_i+f_i-3)/2.
```

If Bob takes $B_i$ more edges there, the final score is $3+2(b_i-B_i)$. This identity allows negative initial adjustments, in particular the minus two in H. In C the proof checks $B_i\ge b_i$ everywhere. In Q, S, H, F, P and R it checks that during play Bob can choose a pair $i,j$ and guarantee

```math
 B_k\ge b_k\quad (k\notin\{i,j\}),\qquad
 B_i+B_j\ge b_i+b_j+5.
```

The pair then has sum at most $-4$, so one of its two odd scores is at most $-3$. If the maximum is in the pair its sum suffices. Otherwise the maximum is at most three. This proves the required comparison. Every withdrawal earlier in the proof has nonpositive sum, so the comparison extends to the entire board.

The [enumerator](path16.py) uses the [opening routines](openings16.py) and checks the actual free neighborhoods, withdrawn sums, scores and residual graphs. It runs the two stages separately since the outer stage always gives the same marked game up to labels and possible decreases in scores. There are 11,040 exterior transitions. The 6,798 paths up to the first table include 11 interruptions `bc` at one round and 396 at two rounds. The former have $54+8\cdot60=534$ continuations each and the latter 60 each. This gives 36,025 paths to the solved tasks, with deterministic choices for Bob. These are counts of paths, without probability weights. For example, the H counts in table order are

```math
 11(2,16,8,28)+(11\cdot8+396)(1,8,8,28).
```

The first vector splits the 54 edges avoiding `c`, choosing `x = a` when possible. The second splits the 45 edges avoiding both `a,c`.

| Task | Paths | Certificate bytes in our run | Open positions | Fixed positions |
| --- | ---: | ---: | ---: | ---: |
| Q | 649 | 10,988,148 | 35,987 | 594,442 |
| S | 2,101 | 14,564,484 | 169,717 | 770,905 |
| C (four graphs) | 4,257 | 107,585,587 | 0 | 4,351,110 |
| H01 | 506 | 71,668,583 | 446,948 | 3,836,165 |
| H02 | 4,048 | 60,612,895 | 220,286 | 3,264,112 |
| H12 | 3,960 | 76,101,010 | 477,109 | 4,041,966 |
| H23 | 13,860 | 61,162,223 | 192,508 | 3,309,120 |
| F | 2,772 | 24,422,862 | 224,301 | 1,306,488 |
| P | 616 | 31,223,561 | 376,390 | 1,650,972 |
| R | 2,772 | 35,152,807 | 568,539 | 1,846,422 |
| $P_8$ | 484 | separate format | | |

The [driver](check16.sh) first checks the transitions and runs the [earlier reader](replay_degree.cpp) on $P_8$. For the other rows it runs the [generator](make16.cpp) and checks its output using [a demand reader](replay16.cpp) and [a margin reader](audit16.cpp). They include the corresponding [generation](make_joint.cpp), [verification](replay_joint.cpp) and [audit](audit_joint.cpp) routines from order fourteen. Each stream is generated in temporary storage and discarded after verification. Allow several GB of memory and tens of minutes for a serial run. To repeat one ten-vertex task, replace `win` by its name, for example `sh check16.sh H12`. The default run without an argument only checks the earlier reduction.

In the open phase a certificate supplies either a pair or one legal blue reply to every red option after the justified reductions. After choosing a pair the reader contracts its demands, adding five, and the proof is for fixed demands. C starts in that phase. The [deficiency lemma](deficiency.md) and [rules for reservations, dominance and reuse](joint.md#3-operations-used-in-the-certificate) justify the reductions. The two readers share the stream convention. One enumerates subsets and the other uses matching and explicit replies for deficiency one. Their acceptance, including exhaustion of the input, establishes the inequalities above independently of the search heuristics.

The tables in Sections 2 and 3 also work with more leaves, giving the corresponding larger tasks. The certificates here use ten vertices, or eight in the last case. A proof for all orders would require a further argument.
