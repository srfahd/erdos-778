# Reducing the mixed interruption to two cases on the third round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two successive contacts](mixedstart.md) in the marked game for [Erdős 778(iii)](https://www.erdosproblems.com/778). The leaf moves, starting with the interruption, are

~~~text
57/01 1x/02 0y
~~~

Here $x,y$ belong to the nine leaves 3 through B. Choose 3 among the remaining untouched negatives 3 and 4, avoiding $x,y$ if possible. If impossible, name them so that $x=3,y=4$. **Take 03** and let $k$ be the next red edge.

**Bob wins except possibly in these two cases.**

* $x=y=7$ and $k$ meets 7.
* $x=3,y=4$ and $k$ meets 0.

Under this labeling the first case has eight choices of $k$ and the second seven. This leaves 22 of the $81\cdot61$ continuations counted before naming 3. No loss is asserted for them.

In all other cases charge the last spoke $a6$ to Alice whether or not it was $k$. The center finishes at most four and 6 counts as positive. We use [interleaving](adaptive.md#1-a-stronger-game) for split pairs and concessions. At the end all scores are even.

## A pair on its own

If $x\ne3$ and $k$ misses both 2 and 3, take 23. The two leaves now have sum minus six. Split their two free edges to each common neighbor. Their edges to 0 were both blue. The ten remaining leaves have at most five holes, namely 57, 01, $1x,0y$ and possibly $k$.

For a ceiling of four on these ten it suffices to get three blue incidences at each, with two sufficient on 0,1,5. Indeed each negative needs at most two and positive at most three from the nine neighbors, counting the previous moves. A degree of four among the holes could occur only at a common endpoint of the four red edges, necessarily 5 since the case of 7 is excluded. Treat 01 as free, or 05 instead in this last case at 5. Thus we have at most four holes of maximum degree three. Apply [the four-hole lemma](paths18.md#four-holes) after adding a disjoint hole if necessary. Alice plays first in the simulation. A blue instruction on the restored edge gives a spare move in reality. Losing this incidence at both ends is allowed, as both require only two.

A maximum in the pair is covered by its sum and a maximum outside is covered by one member of the pair finishing at most minus four.

## A single low leaf and a pair

Now $k$ misses 0. Take $0t$, bringing 0 to minus four. Split its remaining six edges. Also set aside a pair $P$ within 1,2,3. Concede its internal edge if free, split the crossings to each common free neighbor, pair the unmatched crossings and concede any last one. At the surviving end of each unmatched crossing charge it as red.

* If $x=3,y=4$, use $P=13$. If $k$ goes from the pair to another leaf, use that other leaf for $t$ if possible.
* Otherwise write $k=ij$ with $i$ one of 2 and 3, naming the other $i'$. When $j\ne y$, use $P=23$ with $t=j$ if possible. When $j=y$ and $x\ne y$, use $P=1i'$ and $t=x$. Finally if $j=x=y$ use $P=1i$.

Whenever $t$ was left unspecified or its edge already used, choose any available $t$. All three edges from 0 to 1,2,3 are already blue.

In the first case the pair sum starts at minus two before $k$ and its internal edge is red. At most two more are charged to it. For $P=23$ the sum starts at minus four before $k$, with at most two for its internal edge and two more for the crossings. For $P=1i'$ the current sum is minus three and only $i'x$ is unmatched. For $P=1i$ the current sum is minus two, with the two edges to $y$ both red. In each case the final pair sum is nonpositive.

The remaining nine consist of three initially negative leaves including 5, and six positives including 7. As in [the nine-leaf check](mixedstart.md#verification) require two blue incidences on each negative and three on each positive. There are only the hole 57 and at most one additional hole. At every vertex the outside cost from 0 and the pair is at most one, with a possible exception costing three.

Indeed the pair gives zero except for two possible units at a single vertex reached by a red crossing. When that vertex receives $0t$ or an earlier blue from 0 there is no exception. The only cases where it can cost three are at 4 in the first case or at $x=y=j$ in the last. Then only 57 is a hole and the vertex is not 7. Increase its requirement by one. All these tasks are verified in the cited check with Alice next. Thus every vertex outside 0 and the withdrawn pair is at most four. The pair sum and the low score at 0 finish the proof.

## Verification

Run [the enumerator](third03.py) with `python3 -B third03.py`. It checks the three blue edges at 0 through 03, all retirements, the four-hole conditions and every demand sent to the nine-leaf tasks. In the 4,941 continuations there are 3,312 pair finishes. For the other finishes there are 108 from $x=3$, then 1,343, 140 and 16 in the last three rules respectively.
