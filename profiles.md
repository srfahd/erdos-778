# Three loss profiles and when to change replies on fourteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) Alice and Bob alternately claim a free edge of a complete graph, starting with Alice. Alice wins if her final red maximum degree is strictly greater than Bob's blue maximum degree.

The [previous strategy](cap.md) for Bob on $K_{14}$ restricts any loss to maximum degrees 8 and 7, with these red degree counts.

| Profile $k$ | Degree 8 | Degree 7 | Degree 6 |
| ---: | ---: | ---: | ---: |
| 1 | 1 | 6 | 7 |
| 2 | 2 | 4 | 8 |
| 3 | 3 | 2 | 9 |

**Results.** Alice can choose and force any of these profiles against the implementation of the strategy specified below. In the very same position after eleven rounds on the ten-vertex core, Bob can win by changing his play. We determine exactly how many rounds of prescribed replies are safe there. [Two further results](threshold.md) apply from the start of the core. A [subsequent strategy](joint.md) wins the original game for Bob on fourteen vertices.

## 1. Playing the exterior first

Write $D_i$ for red degree minus blue degree. Alice wins precisely if $\max D_i+\min D_i>0$. Use the [second row of the opening](adaptive.md#2-two-and-four-extra-vertices) with core $0,\ldots,9$ and exterior $u,v,x,c$. A slash separates Alice's choice from Bob's reply. Play $ux/uv$ and $x0/xc$. Then play all of the following pairs, with one edge of each color in each pair.

* Play $c0/vx$.
* For every $y$ outside $u,v,x$, split $uy,vy$, choosing red at $u$ five times and at $v$ six times.
* For $y=1,\ldots,9$, split $xy,cy$, choosing red at $x$ four times and at $c$ five times.

This is a legal sequence of 23 complete rounds under that opening. The red exterior degrees in order $u,v,x,c$ are $6,6,6,7$. Vertex zero has three red crossing edges and one blue. Each other core vertex has two of each. The rest of the board is the game $P_{10}$ on the untouched core, with Alice first and a bonus of two added to $D_0$. Below $D$ includes this bonus. The final core scores are odd with sum four, so their maximum is at least one and their minimum is at most minus one. Ten positive odd scores would sum to at least ten. Adding the exterior scores $-1,-1,-1,1$ cannot change the winner of the core comparison.

Claims against the prescribed opening use these fixed roles, the specified replies and this order of play. A winning Bob strategy in the marked game also suffices under the [interleaving argument](adaptive.md#1-a-stronger-game) if the same core history is reached in the simulation. A winning Alice strategy at an interior node says nothing about whether she can reach it against unrestricted Bob.

## 2. A prefix of the actual score-bound certificate

Write $ij$ for the edge with $i>j$. Use the labels and increasing scan order in [the cap verifier](replay_cap.cpp). At each of the first eleven core rounds Alice chooses the first available move of the reduced game. Bob uses the certified reply. These are the rounds, in the original labels.

```text
10/70  20/30  21/40  31/51  32/82  41/61
42/92  43/81  50/52  53/73  74/54
```

The first eleven byte values in [the file](certificates/degree/P10.cap.gz) are $105,100,100,100,101,100,100,104,100,100,100$. On this first descent no completed node has been stored yet. The last red move is the single at 4, namely 74. No earlier reserved pair has been touched. The signed scores are now

```math
 (2,1,1,2,2,-1,-1,-1,-2,-1).
```

Every demand is satisfied after reservations. The reduction has set aside these eight pairs, displayed without specifying colors.

```text
(71,72) (91,97) (62,76) (85,87) (95,98) (80,90) (83,93) (84,94)
```

In the last reduction pass at vertex 6, six singles are available together. They are the union of

```math
 A=\{60,63,64\},\qquad B=\{65,86,96\}.
```

They give three further pairs at 6, with 15 possible partitions. The only ignored edge is 75. [The history script](profiles.py) checks the prefix directly from the file, recording the original edges when the verifier replaces them by singles.

## 3. Alice chooses the profile

Assume Bob keeps answering on the mate of a paired move. On the six singles even allow him to choose any remaining one as his reply, without committing in advance. Let $`T=\{86,96\}`$ and choose $k$ from 1, 2 and 3.

Alice first takes 65 for $k=1$ and 60 for $k=2,3$. If Bob answers in $T$, she takes the other member of $T$, then an available member of $A$ on her next turn. Otherwise she takes an available member of $A$, then an available member of $T$. In the first case at least two members of $A$ remain before the second blue move. In the second case both members of $T$ are still available then. The three red edges therefore include exactly one from $T$, exactly $\min(k,2)$ from $A$, and 65 exactly for $k=1$.

Alice now plays the following rounds.

```text
72/71  97/91  85/87  98/95  93/83  84/94
```

She plays $62/76$ if $k=3$, and $76/62$ otherwise. She plays $80/90$ if she took 96, and $90/80$ otherwise. She takes 75 last. No pass or spare move occurs. Each of vertices 0, 3 and 4 ends at three if its edge in $A$ is red and at one otherwise. Vertex 2 ends at three exactly when $k=3$ and at one otherwise. The other six scores are all one or minus one, including minus one at vertices 8 and 9. Thus exactly $k$ scores are three. The scores on the entire board sum to two, which gives the displayed table and a strict win for Alice.

## 4. How long can Bob follow the pairs?

Return to the position of Section 2 with 23 free edges. Fix a partition of the six singles. Consider an initial segment in which Alice chooses an edge in a fresh pair each round, Bob takes its mate and 75 is left alone. At the end of the segment both players become unrestricted, with Alice next. Call $t$ safe if every such segment of **at most** $t$ rounds leaves Bob a winning strategy.

**Theorem.** The largest safe $t$ is three for the six partitions matching $A$ bijectively to $B$, and two for the other nine. Even without any pairing rule, every one of the $23\cdot22$ possible first rounds leaves Bob a win. Two arbitrary rounds can leave Alice a win, for instance $60/62$, $80/63$.

**An upper bound by hand.** In all fifteen cases Alice can play

```text
76/62  97/91  85/87  98/95
```

and then take 60. The scores are now $(3,0,0,2,2,-1,0,0,-1,-1)$. Bob is next. Alice answers **his** moves on these seven pairs of the fourteen remaining edges.

```text
(63,64) (83,84) (93,94) (80,86) (90,96) (65,75) (71,72)
```

Vertices 3 and 4 receive three red incidences between them, hence one reaches at least three. Every vertex except 6 ends at or above minus one. At 6 the pair $(63,64)$ splits, so a score below minus one requires all of 65, 86 and 96 to be blue. In that case 80 and 90 are red, giving five at vertex zero against a minimum of minus three. Either way Alice wins, even if Bob abandoned the prescribed replies immediately after the four rounds.

**The remaining upper bounds.** Outside the six bijections there is a unique pair crossing between $A$ and $B$. Play $76/62$, split the crossing pair with red in $B$, then split the pair within $B$ with red choosing the first available edge of the list $86,65,96$ in that pair. The certificate below gives a red win at each of these nine roots.

**Lower bounds.** The same certificate gives blue wins after the empty segment, all 506 arbitrary first rounds, all two-pair choices for all partitions, and all three-pair choices for the six bijections. Only the set of pairs and their orientations matter, since the free edges, scores and player to move are independent of their order. This proves the theorem. Changing replies can forfeit the old cap. The blue strategies here certify the comparison directly.

## 5. Checking the finite claims

Run `sh check_switch.sh` from the repository root with Python 3, gzip and a C++17 compiler. [The Python code](profiles.py) checks the prefix, all 84 branches of the adaptive six-single rule and the 128 orientations of the seven-pair argument. It reads only the first eleven bytes of the earlier strategy. To check that strategy in full run `sh check_cap.sh`. The Python script is part of the proof. It generates the required alternating histories and winners, while the C++ program verifies precisely the histories supplied to it. Counting repeated positions across families gives

```math
 1+506+1+15\binom{11}{2}2^2+6\binom{11}{3}2^3+9=11737.
```

[The verifier](replay_switch.cpp) reconstructs each board. Let $\sigma$ be 1 for a required red win and $-1$ for blue, and $f_i$ the current free degree. The designated player can take at least $a_i$ edges at a chosen vertex by playing there whenever possible, where $a_i$ is half of $f_i$ rounded up if moving next and down otherwise. Thus the following is a sufficient stopping test, exact on a full board.

```math
 \max_i(\sigma D_i+2a_i-f_i)\ge
 \max_i(-\sigma D_i+f_i)+[\sigma=1].
```

Otherwise the verifier enumerates every free move for the opponent in increasing order of $10i+j$, or takes one legal move coded as a byte $10i+j$ from the [strategy file](certificates/degree/P10.switch.gz) for the designated player. It visits children depth first. Reuse requires equality of a full string encoding the required winner, side to play, scores and entire free graph under a common relabeling. A node is stored only after its children pass. Missing, illegal and trailing bytes are rejected. Induction on the number of free edges proves that acceptance certifies every stated winner.

Replay accepted 3,232,474 distinct non-leaves, 2,183,121 chosen moves and 4,042,848 stopping leaves. To generate a strategy independently of the stored bytes, use [the search program](make_switch.cpp) with GCC or Clang.

```sh
work=$(mktemp -d)
python3 -B profiles.py > "$work/roots"
c++ -O3 -std=c++17 make_switch.cpp -o "$work/generate"
c++ -O3 -std=c++17 replay_switch.cpp -o "$work/check"
"$work/generate" "$work/data" < "$work/roots"
"$work/check" "$work/data" < "$work/roots"
```
