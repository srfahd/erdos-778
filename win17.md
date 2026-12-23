# Bob wins the maximum-degree game on seventeen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{17}$ the second player, Bob, has a winning strategy.

This computer-assisted proof extends the range [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md), [16](win16.md) to **4 through 17**. The unrestricted order question of [Cambie and Provoost, Conjecture 7](https://arxiv.org/abs/2505.03497) remains open here.

The key is to let one of the reservations use an edge **inside** the final clique of nine vertices. Two blue choices, **16 after 46** and **19 after 78**, supersede earlier conditional tables. No assumption on their unsolved subgames is needed.

## 1. Scores and interleaving

Alice takes one free edge in red, then Bob one in blue, alternating until all edges are taken. Let $d_i$ count red edges minus blue edges at vertex $i$. The final degrees are $(16+d_i)/2$ and $(16-d_i)/2$. Bob wins ties, so he needs

```math
  \max_i d_i + \min_i d_i \le 0.
```

Decreasing scores preserves this test. If each part of a partition passes the test on its full final scores, the whole board passes. Take the part containing a global maximum and use that its minimum is at least the global minimum. In particular a pair of vertices passes if its sum is nonpositive.

To **split** two edges, Bob takes the mate of whichever edge Alice takes. On disjoint lists of moves Bob responds in the same list. He may concede an edge by treating it as red and passing there. To implement any pass or a reply already taken in blue, take an arbitrary free edge, leaving that extra move free in the simulation. All real red moves remain available there. If real play ends first, finish the simulation hypothetically. Every simulated blue edge is blue in reality. Consequently all real scores are bounded above by the simulated ones.

Each withdrawal below assigns all remaining edges incident to the withdrawn vertices to such lists. Normally the edges from a withdrawn pair to each common free neighbor form a split. This gives zero net contribution both to the removed sum and to the neighbor. The tables specify how to handle exceptions. All claimed bounds apply at completion, so the lists can be nested and interleaved in any order.

## 2. Games used at the leaves

These are signed comparisons with Alice next. A mark gives two extra points at a designated vertex. A preplayed edge is unavailable and its contribution is included.

* The [marked eleven P11](fifteen.md) is won by Bob. So is its continuation QX after one red and one blue edge at the mark, since the stated P11 strategy makes this reply. The same proof includes T9, the unavailable triangle with two scores of two and all others zero, reached by the first AB interruption. The [two-vertex transfer](adaptive.md#2-two-and-four-extra-vertices) from P11 gives the ordinary thirteen.
* The [nine-vertex certificates](preload.md#five-roots) give W and M (two red edges, adjacent or disjoint), D (one red edge disjoint from a mark) and J (a missing path of length three with scores $1,0,2,1$ along it). Q9 with a single red edge follows by conceding a second. P9 and its one-round continuation P1 follow by replying at the mark to the first red edge, with the other blue endpoint fresh. The resulting scores are bounded by W or M.
* Q11 has one preplayed red edge. After Alice's next red edge Bob joins two fresh vertices and withdraws them with sum minus two. This leaves W or M.
* [The auxiliary proof](q13.md) gives Z on eleven, Q13 with a single red edge, M15 with a mark and one blue edge, and the pending game N13. In Z the two unavailable edges have a common center of score zero and leaves of score one. In N13 two vertices of an untouched thirteen have scores one and minus one. Each has one pending edge to the same withdrawn part. As proved in [the M15 argument](q13.md#3-m15), Bob can split those edges or elect to take one and concede the other if Alice joins the two special vertices first. Both operations preserve the removed sum.

Unspecified scores are zero. Relabeling preserves all games. At a continuation it suffices to preserve the scores and unavailable edges, since the earlier colors have no other effect.

## 3. Strategy from the first move

Write `ab/cd` for a red edge and its blue answer. Labels are local to the row under discussion. A fresh vertex has no incident occupied edge and score zero in the current game. Every count below is for a representative parent position before relabeling its children.

1. Name the first move 01, take 02. Of 134 second red moves, [the incident opening](q13.md#4-two-openings-on-seventeen) gives 120 transitions to M15 or Q13. The other fourteen are equivalent to 13. Take 14.
2. Follow [the tables after 13/14](close17.md). Of 132 third moves, 119 go directly to games of Section 2. Twelve of type 15 receive 35 and a withdrawal, after which all 102 red moves on the remaining fifteen are covered. On the single move 03 answer 23. Of 130 fourth moves, 118 now go to games of Section 2. The remaining twelve are equivalent to 15. Take 45.
3. Follow [the fifth-move table](after15.md) **with 46/16 replacing 46/12**. Of 128 moves, 95 go directly to games of Section 2. The other three types each occur eleven times. After 26/12 all 126 next choices are covered. After 46/16 use [the complete strategy for that branch](reply46.md), checked at 15 nodes with 1,391 legal red moves and 227 terminal lines. After 16/12 all but two of the 126 choices are covered. These are 06 and 36, equivalent by swapping 0 and 3. Name the move 06 and take 56.
4. Use [the next tables](after16.md#three-more-rounds) **with 78/19 replacing 78/68**. Of 124 seventh moves, 112 go directly to games of Section 2. Answer 35, 36 and the ten choices of type 07 with 05. In each of the first two cases all 122 next red choices are covered. In the last, 63 lead to P9, 36 to D and 14 to Q11. The other nine are equivalent to 78.

The remaining path is therefore

```text
01/02 13/14 03/23 15/45 16/12 06/56 07/05 78/19
```

No splits have been promised on this path. [Withdraw 02, 19, 34, 56 simultaneously](final17.md). With $t$ fresh, split 27 with $7t$ and 34 with 35. Pair all remaining free exterior edges by equal incidences on the removed pairs and individual survivors. These 43 splits leave all four removed sums nonpositive and a nine with 78 and $7t$ unavailable. Its scores are bounded by those of W centered at 7. The W strategy finishes the proof.

## 4. Checking the proof

[The independent audit](audit17.md) checks table coverage directly from legal moves. The original readers below are still needed for the binary continuations.

From the repository root use Python 3.10 or later, gzip and GCC or Clang with C++17 and unsigned 128-bit integer support. Keep assertions enabled.

```sh
sh check17.sh win
```

The [driver](check17.sh) checks [the auxiliaries and first opening](q13.py), [the next two rounds](close17.py), [the fifth and sixth moves](after15.py), [the 46 reader](reply46.py) with [its table](reply46.txt), [the seventh and eighth moves](after16.py) and [the final splits](final17.py). The `win` argument selects both replacements. Running the driver without an argument reproduces an older conditional result.

The last two commands check [P11](certificates/degree/P11.gz) and [the nine-vertex proofs](certificates/preload) with the [standalone reader](replay15.cpp) and its [preload entry point](replay_preload.cpp). The readers branch over legal red moves, verifying the blue choices in the certificates and the stated guarantees at each leaf. See [the certificate rules](fifteen.md#4-checking-the-finite-proof). The generators are unnecessary for reproduction.
