# Two disjoint red edges can be handled using an adjacent pair on a smaller clique

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison and interleaving](win17.md#1-scores-and-interleaving) for [Erdős 778(iii)](https://www.erdosproblems.com/778). In every game here Alice has the next move on the free edges. Bob needs a nonpositive sum of the maximum and minimum final scores.

**Lemma.** Let $m\ge3$. If Bob wins W on $m$ (two adjacent red edges preplayed), then he wins each of the following games.

* Q on $m$ or $m+2$, with one red edge preplayed.
* P on $m$, with a bonus of two at a vertex and no edges played. He can prescribe a blue spoke after a first red spoke.

**Proof.** For Q on $m$, concede a second adjacent red edge. For P, write $x$ for the mark. On a first red spoke take a fresh blue spoke. On red $uv$ off the mark take $xu$. In each case two adjacent edges are now unavailable and the scores are bounded above by the scores if both had been red. In the second case the scores at $x,u,v$ are $1,0,1$, bounded by $1,2,1$.

For Q on $m+2$, if the new red edge meets the first, join the two leaves in blue and withdraw them. Their sum is zero. Split both edges to each common free neighbor. This leaves P on $m$.

Otherwise call the red edges 01 and 23 and take 02 in blue. Withdraw 0 and 2, whose sum is zero. Pair both edges to every common free neighbor and respond on the mate. The other available moves are the clique on $m$, with scores one at 1 and 3 and zero elsewhere, and the two **pending** edges 12 and 03. Each pending edge has one endpoint in the withdrawn pair.

* If Alice opens one pending edge, take the other. The withdrawn sum is unchanged and P remains, marked at the clique endpoint she took.
* If Alice starts the clique with $uv$ missing at least one of 1 and 3, name a missed vertex $z$. Take the pending move at the other special vertex. Split the pending edge at $z$ with $zu$. This split cancels at $z$, raises $u$ by at most one, and increases the withdrawn sum by at most one after Bob just lowered it by one. The resulting scores are bounded by those in W with edges $uv,zu$ red.
* If Alice takes 13, take 12 in blue and split 03 with $3t$ for any other clique vertex $t$. The same calculation gives W centered at 3 with leaves 1 and $t$.

All bounds hold whichever edge of each split is red and regardless of when the splits are completed. This proves the lemma.

The [illustrative check](wedge.py) runs with `python3 -B wedge.py`. It tests both orientations of each mixed split and all choices of the first clique edge for $3\le m\le25$. Together with the [shorter 46 table](pad18.md#eliminating-m-for-every-order-in-the-theorem), the lemma localizes every remaining use of D in that reduction to the 46 branch.
