# Four possible defects and rows of even degree

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the four-center theorem](fourinner.md), including four possible defect vertices. The active graph is bipartite with these vertices as centers and the others called rows.

**Theorem.** If every row has even degree, at least eighteen rows have score two and at least eighteen have score minus two. In particular there are at least 144 free edges.

Every row has degree two or four. Since it can have either color on any given edge in light colorings and must finish at zero in all of them, its initial score is zero in degree two and one of $-2,0,2$ in degree four. The four center scores sum to minus two, and the row scores sum to zero. Write $p$ for the number of degree-four rows of each nonzero sign. By [the neutral-row theorem](neutralfour.md), $p$ is positive.

## Bounding the center scores

Pair all moves at each center, leaving just one at each center of odd degree. Project both second-player strategies by [splitting the omitted pairs](contraction.md#removing-pairs). On the retained moves run the strategies against each other, starting either one with the [exact spare move](criticaltime.md#a-prescribed-red-edge). If there are no moves, just compare the two completions. The final center scores coincide in the two simulated completions and every row lies between minus six and six.

No center can finish at most minus eight in this comparison. The strict completion for Bob would then have its minimum among the centers. The completion for Alice would still be strictly won by Bob, with the same minimum covering all rows, a contradiction. Nor can a center finish at six or more, as strictness would require a minimum at most minus eight. Hence all center scores finish between minus six and four. Each retained move can be prescribed in either color, so the initial center scores also lie in this range.

As in [the neutral-row argument](neutralfour.md#the-main-board-and-the-two-strategies) now project away the degree-two rows, keeping at most one stub per center. To test Bob's second-player strategy, we can further omit degree-four rows in pairs of opposite scores, including two zeros. Keep $u$ neutral degree-four rows, where $u$ is zero or one according to the parity of their number. Keep first no nonzero rows and then one of each sign. In both tests Bob second must force a strict comparison on the centers and retained rows, with all retained rows finishing at zero if the minimum is minus two.

The [reader](evenfour.py) uses the recursion of [neutralfour.py](neutralfour.py) for these tests. The stubs go at the first $q$ centers, scores are ordered within the two groups with and without stubs, and degree parity is imposed throughout. For each value of $u$ there are 53 assignments before the strategy tests. Fifteen survive for each value, giving the same fifteen center vectors after sorting.

## Taking one column first

Denote the sorted initial center scores by $(z,x,y,w)$, also using these letters for the corresponding columns. Three of the vectors have $z+x\le-9$. On the board with all degree-four rows and stubs, Bob first pairs the two edges in columns $z,x$ at each row. This bounds all rows by four. If $z+x=-10$, the other two scores are both four. Pair any two stubs together in the first two columns, and pair the moves separately in the last two columns. This keeps the sum in the first two columns at minus ten and the others at four. If $z+x=-9$, the vector is $(-6,-3,3,4)$. Exactly one stub occurs among the first two columns. Bob opens with it and pairs the moves in each of the last two columns separately, leaving one move in column $y$ to be red. Again the sum in the first two columns is minus ten. Bob can enforce all pair splits by answering new pairs and renewing on a capture. One of the first two scores is at most minus six and they cover one another strictly. This forces a heavy win.

In all other cases $z=-6$ or $-5$. Bob first takes moves in column $z$ until it fills. While there is a move in a positive row he chooses one of those. Call a red move outside this column while it is still unfinished a departure.

If $z=-6$, one departure gives Bob a heavy win. If $z=-5$, two departures do so. At the specified departure the column has odd remaining size. Take one more blue there and pair the remaining moves there, giving score minus eight. Pair the moves separately in each other column, leaving at most one unpaired in each. Bob can ensure a blue in each pair. The other center scores were at most four, gained at most two on departures, and finish even, so each ends at most at six. This proves the claim.

Thus we may assume column $z$ finishes at minus six. Indeed for $z=-6$ its size was even and the last move there is red. For $z=-5$ its size was odd. With no departure it finishes on blue, and with one departure it finishes on red. In all cases the moves outside this column begin with Bob if $z=-6$ and Alice if $z=-5$. In the latter case one such red move may already have occurred. There is no second outside move before the column finishes.

## The remaining triples

At most $\lfloor p/2\rfloor$ of the positive rows received red in the first column by Bob's priority rule. Each such row still needs one blue in its other three positions to keep it at most at four. Every other row already has upper bound four. Bob wants to hit all these triples and keep the three remaining centers at most at four. This suffices for a heavy win.

For the strategy test start the three columns before any outside move, taking the triples determined when column $z$ fills. If there was a departure, its red is simply the prescribed first move of Alice in this test. The winning strategy must work against every possible first red.

Suppose there are $r$ triples. The other moves can be paired within each column, leaving only the parity of their number. Pairing is also possible each time Bob hits a triple and its other free positions become unrestricted. To see the sufficiency of this reduction, set such pairs aside and answer any opponent's opening there by its mate. Continue on the reduced board when the opponent returns to it. If the reduced board fills first the remaining pairs can all be split, even when Bob must open one of them.

The reader represents a triple still needing blue by the mask of its free columns. Unrestricted positions are a separate mask with one bit per column, toggled when positions are released. Initially the number of unrestricted positions in a column of score $s$ has parity $s-r$ modulo two. A red completing an unhit triple defeats the test. An unhit triple with a single free position must be covered at once. If a column exceeds four on a red turn or five on a blue turn Alice can keep it above four by taking its positions while possible. These cuts are sufficient to reject the affected states. Otherwise the recursion tries every move, skipping only exact duplicate masks.

Run `python3 evenfour.py`. The table gives an exclusive upper limit $R$ for the verified range of $r$, so the test succeeds for every $0\le r<R$. Search stops after testing $r=12$ at the latest.

| Center scores | $R$ |
| --- | ---: |
| $(-6,-2,2,4)$, $(-6,-2,3,3)$ | 9 |
| $(-5,-1,1,3)$, $(-5,0,0,3)$ | 10 |
| $(-6,-1,1,4)$, $(-6,0,0,4)$, $(-5,0,1,2)$ | 11 |
| $(-6,-1,2,3)$, $(-6,0,1,3)$, $(-6,0,2,2)$, $(-5,1,1,1)$ | 12 |
| $(-6,1,1,2)$ | 13 |

In particular $r\ge9$ is necessary. Since $r\le\lfloor p/2\rfloor$, this proves the theorem.
