# One exceptional positive row suffices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the first-player core proposition](startcore.md). We improve its conclusion by taking $r=1$ throughout, and allowing Bob to protect up to
```math
 D=\max(b-2,b+T-3-j)
```
open positive rows. This works for either status $j$ of the special pair.

Choose $\min(D,a)$ protected rows, including all requested ones. This only weakens the required guarantee on the core strategy. Let $P$ consist of the remaining $f$ positives. Split each protected row immediately and ignore these rounds. The proof uses the same combination with the core, so it suffices to check the exterior with Alice first. Keep $v$ at most three, allow at most one all-red positive row, and ensure one of three outcomes.

* A negative row is blue twice.
* One column scores at most minus three.
* Vertex $v$ scores one and every positive row has a blue. In a light core outcome the sole minus two gives an overall score at most minus one at that vertex.

The two columns still cover one another. We use the [ordinary finish](startcore.md#finishing-the-rows) whenever at most two red moves in $P$ belong to rows without blue. With three such moves and Bob next, Bob may first take the mate of one of the singly red rows. There is such a row by parity. Then apply the ordinary finish.

## When the two columns agree

Suppose $T=0$, so $D=b-2$. If the first red opens a free special pair, split it. This gives the earlier nonexceptional case with $j=0$ and $T=1$, which allows $b-2$ protected rows.

If the first red opens a positive row in $P$, call its column $q$. Split the special pair when opened, ignoring this exchange. Bob attacks the negative rows at $p$ one by one. If Alice does anything other than take the pending mate, Bob takes it in blue and uses the ordinary finish. Otherwise Bob needs
```math
 k=(5-c+j)/2
```
blue edges at $p$ in $P$, since the column then scores at most $-1+j-b+a-2k=-3$. The count is integral by parity. Here $f=5-c\ge 2k-1$ and $1\le k\le3$. Take these edges consecutively, starting with the mate of the first red. They are available and at most two further red moves can intervene.

Otherwise the first red move is on a negative row in column $q$.

* If $j=0$, attack the other $b-1$ negative rows at $p$. A departure gives the same early finish. If Alice captures every opening, charge all protected rows at $p$ to get the upper bound $-b+(b-2)=-2$. The remaining moves at $p$ are on the $f$ rows of $P$ and on the initial negative row. Bob starts and takes half rounded up. Here $f=\max(0,5-c)$ is even and at most four. The column therefore finishes at most at minus three, with at most two intervening red moves.
* If $j=1$, answer immediately with $qv$. The columns are again at minus one. If Alice now opens or completes any negative row, take $pv$ and split every positive row. This gives the third outcome above.

Thus we remain in the second case, and the next red is either $pv$ or an opening in $P$. If it is $pv$ or a positive opening in column $p$, attack at $q$. If it is a positive opening in column $q$, attack at $p$. Attack the $b-1$ untouched negative rows as before. A departure gives a negative row blue twice and at most two red moves in $P$. If every opening is captured, Bob moves next and the chosen column has score at most $-1-(b-1)+(b-2)=-2$, including the allowance for protected rows. Now $f=\max(0,5-c)$ is zero or an odd number at most five.

**Attack at $q$.** Only the $f$ moves on $P$ still affect this column. If $f=0$, charge the true number $a\le b-3$ of protected rows for a bound of minus three. Otherwise take $(f+1)/2$ on consecutive turns, starting with the mate of the positive opening if present. This gives a bound of minus three and at most two further red moves.

**Attack at $p$.** Take the mate of the positive opening. This leaves an upper bound of minus three at $p$. There are $f-1$ untouched rows in $P$ and two extra moves at $p$, the mate of the initial negative opening and $pv$. Bob needs $(f+1)/2$ blues among these $f+1$ positions. Alice moves next. If $f\le3$, take the required positions consecutively. At most two red moves can intervene. If $f=5$ use the following finish.

## Four rows and two extras

In this finish Bob needs three blues among six positions at the chosen column. Four positions are on four permitted rows and two are extras affecting no positive row. Alice moves next. Bob takes two blue positions on the four rows on his first two turns. They are available since only two red moves can intervene. After the third red move consider the extras.

* If either has been played, Bob can take any remaining position in the column. At least one is available. At most two red moves have been made on the four rows.
* If neither has been played, split the two extras with each other. This gives the third blue. Bob has the turn, and there are at most three red moves on the four rows. Use the finishing rule above, first paying one pending mate if necessary.

The same counting works when Alice has already played her first move on one of the four rows.

## When one column is lower

For $T>0$ the earlier result already suffices unless $T=j=1$. Then $c$ is odd. Set
```math
 h=(5-c)/2,\qquad f=\max(0,2h).
```
We have $h\le2$. Keep $p$ as the lower column. If Alice opens the special pair, split it and relabel if necessary. The new shift is zero or two. Use the preceding result for equal columns or the earlier result at $j=0$ respectively, both allowing the current protected set.

If Alice opens in $P$, split the special pair if opened and ignore that exchange. Attack the $b$ negative rows at $p$. A departure gives the early finish. Otherwise take $h$ positions at $p$ in $P$. They exist since $f=2h$ and only one was possibly taken before the attack. At most $h$ moves have been made by Alice on $P$ when Bob takes the last one. The final bound at $p$ is
```math
 -1-T+1-b+a-2h=-3.
```

If Alice opens a negative row, reply at $v$ in that same column. If she now plays on any negative row, take the remaining special edge and split all positives. Otherwise she has completed the special pair or opened a row of $P$. Attack all $b-1$ untouched negative rows at $p$. A departure again gives the early finish.

* If Alice initially played at $p$, the first negative row and the special pair together contribute zero there. We need $\max(0,h)$ blues in $P$ by the same calculation. They are available and the same red count holds.
* Otherwise the initial negative row and the special pair can contribute two at $p$. We need $\max(0,h+1)$ blues counting $P$ and the remaining extra positions at $p$. After a red $pv$, one extra remains and at least $2h+1$ positions are available. At most $\max(0,h)$ red moves can intervene. After a red in $P$, both extras remain and again at least $2h+1$ positions are available. At most $h+1$ red moves can be made in $P$ before Bob secures the required blues. For $h=2$ use the four-row finish, counting the opening red. Otherwise the ordinary finish applies.

This proves the exterior guarantees and hence the result. In particular at most $\max(0,5-c)$ unprotected rows suffice.

## Check

Run `python3 -B startone.py` with assertions enabled to check [the finite endings](startone.py) for $T=0$, $j=1$ and $f=5$ after all negative openings are captured. It uses the first available blue choice in the attack column on a permitted row, except for the third blue in the four-row finish, where the extras may be used. The output is `80 80 288 192`. The two counts of 80 are for the cases of the attack at $q$. The last two distinguish whether the three red moves among four rows and two extras include an extra.
