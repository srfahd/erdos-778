# Four possible defects require a row of nonzero score

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the residual game](twoactive.md) suppose Bob can force a strict win playing second but cannot force a heavy win playing first. Suppose also that the possible locations of the negative vertex in light colorings form a set $D$ of size four. By [the four-center theorem](fourinner.md), the active graph is bipartite with one part $D$. Call these four vertices centers and the others rows.

**Theorem.** At least one row has nonzero initial score. In particular there must be both a positive row and a negative row.

The sum on the centers starts and ends at minus two, since every edge touches one center and a light coloring exists. Likewise the row sum is zero. Assume all row scores start at zero. Each row then has degree two or four by parity. Call the latter full rows. Their number $t$ is positive by [the degree-two theorem](subdivision.md).

## The main board and the two strategies

Omit pairs of edges to degree-two rows separately at each center, leaving at most one single move or stub per center. Keep all full rows. The number of stubs $q$ is zero, two or four. Stubs affect only their center. On the main board consisting of the centers, full rows and stubs, use the following test for $h=2,4,6$, writing $a,b$ for the minimum and maximum on the centers and retained rows.

* Require $a+b\le-2$ and $a\le-h$.
* If $a=-2$, require also that all retained rows finish at zero.

By [split-pair projection](contraction.md#removing-pairs), Bob second has a strategy $S$ forcing the test for $h=2$, and Alice second has a strategy $T$ preventing the test for $h=4$. Indeed the degree-two rows finish between minus two and two, and every full light outcome has its only negative vertex at a center.

We will sometimes project further. Two rows with equal remaining neighborhoods and opposite current scores may be omitted together by splitting their two edges at each remaining center. Their final scores are opposite. Thus $S$ still forces the test for $h=2$. In a heavy outcome a minimum attained at an omitted row would have its opposite as a score, contradicting strictness. Also $T$ still prevents the test for $h=6$, since all row scores stay between minus four and four. The $h=4$ guarantee for $T$ will be used only on the main board, without these further omissions.

## Initial possibilities

First keep one full row if $t$ is odd and none if $t$ is even. Run the two further projections against one another with the [exact spare move](criticaltime.md#a-prescribed-red-edge), or simply apply both guarantees to the fixed scores if no moves remain. The test for $h=2$ holds and that for $h=6$ fails, so the final center scores lie between minus four and two. There are at most two moves at each center. Thus their initial scores lie between minus six and four.

For a stronger test keep $k=1$ full row for odd $t$ and $k=2$ for even $t$. The reader [neutralfour.py](neutralfour.py) puts the stubs at the first $q$ centers, numbered from zero. It tries every initial center vector $c$ with the required parity, bounds and sum, sorted in each of the two groups with and without stubs. The first strategy test asks if Bob second can force the test for $h=2$. The survivors must also have no first-player strategy for Bob forcing the test for $h=6$.

| $k$ | $q$ | Vectors | First test | Surviving vectors |
| ---: | ---: | ---: | ---: | --- |
| 1 | 0 | 7 | 2 | none |
| 1 | 2 | 35 | 14 | $(-4,0,1,1)$, $(-4,2,-1,1)$, $(2,2,-3,-3)$ |
| 1 | 4 | 11 | 6 | $(-4,-2,2,2)$, $(-4,0,0,2)$ |
| 2 | 0 | 11 | 6 | $(-4,-2,2,2)$, $(-4,0,0,2)$ |
| 2 | 2 | 35 | 14 | $(-3,-3,2,2)$, $(-1,1,-4,2)$, $(1,1,-4,0)$ |
| 2 | 4 | 7 | 2 | none |

If two centers start at two, Bob on the main board pairs the moves at those centers separately. Their move counts are even. At each full row pair its two edges to the other two centers. Those other centers have either two stubs together or none, so pair the stubs if present. Bob first can split all pairs. The two other centers then have sum minus six, so one is at most minus four and they cover each other's scores strictly. The rows have at least one blue each, hence score at most two. This forces the test for $h=4$, impossible.

## Forcing both replies at the same center

In each of the six remaining cases let $z$ be the center with score minus four. We keep both second-player guarantees on a sequence of even boards. Delete a red and a blue move at $z$ in each step, updating their row scores. The red is always in a previously untouched full row. If the blue is also in a full row we get a pair of rows with the same three remaining centers and scores one and minus one. A blue stub instead creates a single extra row of score one. This can happen at most once. All center scores remain unchanged.

While $z$ has moves left there are at least two by parity, so at least one is in an untouched full row. Choose such a red move $e$ and let $f$ be a winning reply for $S$.

**Claim.** The reply $f$ must be at $z$.

Here is the finite check of the claim. If the blue is at a different center $x$, update the scores and project away all untouched pairs of previously played rows. If the blue touches a row in such a pair, keep both members of that pair. Always keep the extra row if present, the row of the red move and the row of the blue move if any. From the remaining untouched full rows project away pairs until at most one is left. The possible blue moves are exhausted by the following list.

* A move in the row of $e$ or in another untouched full row.
* A stub at $x$.
* A move in the positive or negative member of a previous pair.
* A move in the extra row.

To check all stages we need only the bit recording the extra row. Its presence removes the stub of $z$ and reverses the parity of the number of untouched full rows. The reader tries every listed possibility including previous pairs even when they might not yet exist. On each of the resulting 131 reduced boards Bob second fails the test for $h=2$. This contradicts the projected guarantee for $S$ and proves the claim.

Now start the main-board continuation with $f$ blue instead. Any reply by $T$ has to be at $z$. Otherwise Bob takes one more move at $z$ and pairs the rest there, giving score minus six. He pairs the moves at each other center separately, leaving at most one unpaired there. Each such center started at most at two, has received at most one red, and gains at most one further unit if all these pairs split. Bob can enforce a blue in every pair by responding to any new pair and playing freely otherwise. All rows finish at most at four. This forces the test for $h=4$.

Furthermore Alice can choose $e$ as her winning reply to $f$. All available moves at $z$ in untouched full rows are interchangeable. If her winning reply was the stub, take $e$ instead and interchange their names in her continuation. The final center scores are unchanged. The score of the row of $e$ can only increase, which preserves failure of the test for $h=4$. This proves the assertion even when $f$ itself is a stub, in which case every remaining choice at $z$ is already in a full row.

Consequently after the pair $e,f$ both second-player guarantees hold on the same board. The order $e,f$ supplies $S$, the order $f,e$ supplies $T$. Continue until $z$ has no moves left. Its fixed score is minus four, so the tests for $h=2$ and $h=4$ now agree. Run the strategies together with the exact spare move, or compare their guarantees directly if the board is empty. This is impossible.

## Checking the finite steps

Run `python3 neutralfour.py`. The output gives the table above and ends with `6 131 0`. Each row is stored by its current score and the bit mask of its available centers. Stubs use a separate mask. Recursive evaluation tries every legal move, identifying only duplicate row types, until the board is full. Bob seeks a true test and Alice a false one.
