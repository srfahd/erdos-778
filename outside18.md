# A common fixed degree bound on twelve

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two remaining positions](reply46two.md) in the order-eighteen strategy for [Erdős 778(iii)](https://www.erdosproblems.com/778). The last red move was 89 or 9A. A and B label ten and eleven.

**Proposition.** Either of the following tasks on twelve suffices for both positions. Alice plays next in each task.

* With two disjoint red edges preplayed, Bob wins the signed comparison.
* Six edges are unavailable. They form a triangle 013, a path $1p,pq$ and an edge $1t$, with $p,q,t$ distinct and outside the triangle. Initial signed scores are two at $0,1,3,p$, one at $q,t$, zero elsewhere. Bob keeps all twelve final scores at most three.

The second task is a fixed system of lower bounds on blue degrees on the remaining graph. Bob needs at least three blue edges at 1 and at least four at each other vertex. Indeed an initial score $s$ and free degree $d$ give final score $s+d-2B$ with $B$ blue edges taken there. The proposition leaves the two tasks undecided.

## Proof

Withdraw three pairs simultaneously. The coordinates are the three pair sums and one score per surviving vertex. Split remaining exterior edges of equal type, where the type is the unordered pair of coordinates, after the exceptions below. Bob answers each move in a split by its mate. Concede 47 to Alice in both strategies. Use the [spare move rule](adaptive.md#1-a-stronger-game) if it is taken.

For the first task, take 28 and withdraw 12, 46, 57. The sums are minus two, minus one and minus one. The concession raises the last two sums by one each. Every remaining exterior type occurs evenly. Only 03 and Alice's last edge remain in the core. Their four endpoints have score one and the other eight scores are zero.

For the second task, take **2B**, with B fresh. Withdraw 2B, 46, 57. The sums are minus five, minus one and minus one. Make two special splits.

| Last red | $(p,q,t)$ | First split | Second split |
| --- | --- | --- | --- |
| 89 | $(8,9,A)$ | 0B with 3B | 1B with 1A |
| 9A | $(9,A,8)$ | 0B with 3B | 1B with 19 |

Thus the second split reserves an edge of the core. The first split has zero effect on the sum on 2B. The second increases it by at most one. After the concession all remaining exterior types occur evenly. This leaves 36 equal-type splits in either strategy. Now 46 and 57 have nonpositive sums and 2B has sum at most minus four. The final scores are odd on eighteen vertices, so at least one score on 2B is at most minus three.

The first split changes the two scores at 0 and 3 from one each to two and zero in one order. The second cancels at 1, whose score is two, and adds at most one at its other core endpoint. This gives the six missing edges and the upper bounds in the second task, with 60 core moves left. A maximum in the core is covered by the score at most minus three. A maximum in a withdrawn pair is covered by the other member.

Run `python3 -B outside18.py` for the [checks](outside18.py), covering all orientations of the two mixed splits.
