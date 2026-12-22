# Five sufficient games on eleven vertices for order seventeen

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This is a computer-assisted partial result on [Erdős 778(iii)](https://www.erdosproblems.com/778). The order-seventeen game remains open here.

**Theorem.** For Bob to win $K_{17}$ it suffices that he win each of the five games below. All have eleven vertices. Bob moves **next**, then Alice, one edge each until the free edges are exhausted. A red edge adds one to the scores of both endpoints and a blue edge subtracts one. Bob needs the maximum score plus the minimum to be nonpositive. There is no requirement to declare a particular threshold, pair or witness.

* **Triangle, path, star.** Begin with three red edges forming the designated graph. The path has three edges, the star has three leaves. Initial scores are the degrees in that red graph. All other edges are free.
* **Two positive leaves joined, at stage two or three.** For $k=2,3$ give the center score three, $k$ leaves score one and $k+1$ other leaves score minus one. The remaining $9-2k$ leaves have score zero. Delete the spokes to the nonzero leaves. Delete also one edge joining two positive leaves and raise those two scores to two. All other edges are free.

These are sufficient conditions for one choice of opening. No necessity is claimed. In particular a red win at one of these positions would still leave open an earlier change of strategy by Bob.

## Opening and withdrawals

Use the [four-vertex transfer](adaptive.md#2-two-and-four-extra-vertices) to the marked game $P_{13}$, where Alice opens a complete graph on thirteen and the signed score at a designated center $a$ receives a bonus of two. Use the [order-sixteen tables](win16.md#2-stopping-at-the-interrupted-star) including the changed answer to `bc`, with one more fresh leaf. Whenever two vertices are withdrawn, split their free edges to each common remaining neighbor. A withdrawn pair passes the comparison by itself when its sum is nonpositive. We may concede a free internal edge by charging two to the sum and passing on that edge. The [interleaving rule](adaptive.md#1-a-stronger-game) applies even if the remaining game has an odd number of edges or starts with Bob's turn.

**Change the last row of the first table.** After red `ab,ad` and blue `ac,ae` consider the next red edge `bd,bf,fg` or `af`. Withdraw `c,e`, conceding `ce` to Alice. Their two current scores of minus one pay for the internal edge, and their free neighborhoods outside the pair agree. Their two blue spokes cancel the bonus. Bob can now play first on eleven vertices with exactly three red edges. The choices `bd,bf,af` give the triangle, path and star respectively. In the old version Bob spent his turn on `ce` to obtain a sum of minus four. With even final scores this would guarantee only a minimum of at most minus two.

For `fg` Bob joins `b,d` in blue and withdraws them as well. Their sum is zero. In particular the four crossing edges between the two withdrawn pairs can be partitioned into two splits with zero contribution to each pair sum. On the surviving nine there is a bonus of two at `a` from the two red spokes, and a single red edge `fg` disjoint from the mark. Bob wins this game by [D](preload.md). This deals with the fourth three-edge shape, two adjacent edges and one disjoint edge.

## Remaining rows

The other withdrawals in [the tables](win16.md#3-changing-the-reply-to-bc) use only the displayed edges and scores, so they give the same tasks on eleven vertices with an extra unused vertex. In Z a second withdrawal gives $P_9$. This game follows from the [two-edge theorem on nine](preload.md). That theorem also gives the following continuation together with the other nine-vertex certificates.

* Bob wins Q, S, P, R, H12 and H23 on eleven.
* In H01, H02 and F every red move is covered except respectively nine, one and seven choices. By the [explicit reduction](preload.md#two-residual-star-positions) those 17 choices all give $U_1$ or $U_2$, a center of score four with balanced positive and negative leaves and Bob to play.
* The [star analysis](high17.md) gives Bob a strategy in those two games conditional only on the last two positions in the theorem. It covers the completed ten-spoke star with the center at four. Separately, Bob also wins after a [completed split star in the original marked thirteen](split17.md).

This proves the implication. In particular there is no appeal to a transfer of an odd-score certificate to an even-score game.

## Reproduction

```sh
sh check17.sh
```

Use Python 3, gzip and a C++17 compiler supporting 128-bit integers with assertions enabled. The [driver](check17.sh) checks 14,416 labeled exterior transitions. The [opening check](path17.py) then considers one marked game up to relabeling with fixed choices for Bob. Of 9,738 initial paths, 12 and 480 interrupt with `bc` at stages one and two, respectively. Their expansions have 713 and 72 cases each. The 52,362 resulting paths break down as follows.

| Intermediate game | Paths |
| --- | ---: |
| Q, S, P, R | 846, 2,904, 864, 3,840 |
| H01, H02, H12, H23 | 612, 5,508, 5,400, 21,600 |
| F | 3,840 |
| D on nine and marked nine | 3,360 and 588 |
| Triangle, path, star with Bob next | 120, 1,920, 960 |

These are path counts before the subsequent analysis of the individual games. They do not measure probabilities. The driver also verifies the earlier order-fifteen proof, the new nine-vertex games and the star continuations. It does not test the five remaining hypotheses.
