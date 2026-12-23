# Changing the protected rows as the core is played

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep [the notation after the last ordinary spoke](criticalrows.md). In particular $P$ is the set of $a=b+3-c$ open positive rows, $b\ge2$ negative rows are open, $p$ has score $-1-T$ with $T\ge0$, and $j$ indicates whether the special pair $pv,qv$ is still free. Each earlier positive split and the split special pair if any contribute one unit in absolute value to the shift, so $T\le c+1-j$.

A strict core strategy means one forcing $F(z)\le-2$ with Alice next in the remaining core, where $z$ is the final core score vector. In a heavy outcome with $F(z)=-2$, call a row **critical** if it attains the maximum or is the unique minimizer. No rows are called critical in any other outcome.

**Two sufficient conditions.** Either condition below gives Bob a win in the full game.

1. For one strict core strategy, at most $b+T-1$ distinct rows of $P$ are ever critical over all its possible plays.
2. At a core position with Alice next call a row of $P$ **required** if every strict continuation permits at least one outcome making it critical. Take a strict core strategy and consider its plays one at a time. Include the starting position, each position after a blue core reply and the completed core. Suppose along **each single play** the union of required rows has size at most $b+T-1$ when $j=0$, or at most $b-1$ when $j=1$.

At completion, required means critical. The second test allows different sets of required rows on different plays. Its proof can change the core strategy upon the first contact with a row outside the current required set. Both tests only need the values of the specified core positions, and do not require knowing Alice's future play.

## Allowing one contribution of three

If the core outcome is heavy and just one row $i$ might gain three rather than at most one, it suffices that $i$ is not critical. Indeed
```math
 F(z+2\mathbf1_i)\le-2.
```
For a tight heavy outcome this follows since the maximum does not increase and at least one minimum is unchanged. For $F(z)\le-4$ a change of two at a single coordinate can increase at most one extreme, since the range is at least six. A heavy core has maximum at least two by the sum of minus two, so the modified vector has a minimum at most minus four. Thus the comparison with the rows holds and covers $v$ as in [the earlier proof](criticalrows.md#applying-the-criterion).

All exterior moves touch exactly one of $p,q$. Their scores therefore finish with sum minus two in the independent exterior game. We keep $v$ at most three. For a light outcome we use either a negative row blue twice or a score at most minus three at $p$ to cover every row and $v$. An additional easy finish is $v=1$ with every row at most one.

As before, answer each red core move by the core strategy in use. Ignore these rounds in the exterior instructions, keeping track of the updated core position. If the exterior game ends first, use [the spare move convention](adaptive.md#1-a-stronger-game) on the core. It has even remaining size at this point, so the simulated and actual colors agree at completion.

## First test

Put $D=b+T-1$. If $a\le D$ use [the ordinary test](lastfight.md). Otherwise protect $D$ rows including all potentially critical rows. The number of remaining positive rows is $f=4-c-T\le4$. Whenever Alice opens a protected row, take its mate immediately. If Bob must open one himself, it already has a blue. Omit these exchanges until the remaining moves are exhausted.

Use [the special pair and negative row threats](criticalrows.md#an-exterior-criterion). Thus start with blue $pv$ if $j=1$. If Alice opens a negative row while $qv$ is pending and no permitted row has been touched, take $qv$ blue too and protect all positive rows from now on. This gives the easy finish. Otherwise proceed to the negative rows after the first permitted move or after red $qv$. When $j=0$, proceed directly to the negative rows. In this procedure at most one permitted edge has been taken, in red.

Open each negative row at $p$ and if Alice ever fails to take its other edge, complete that row in blue. There is now a contribution minus three. At most two permitted rows have been touched. From now on protect all fresh positives. Of two pending positives each containing one red, Alice can complete at most one in red if Bob takes the other pending edge as soon as she completes one. If she has already completed one, the other rows were untouched. This guarantees at most one contribution three.

If Alice has taken the mate of every negative opening, Bob moves next. Secure
```math
 k=(5-c-T-j)/2
```
blue edges at $p$ on permitted rows. This number is integral by parity. For $j=0$, $f$ is odd and $k=(f+1)/2\le2$. For $j=1$, $f$ is even and $k=f/2\le2$. Take these edges consecutively on Bob's turns, taking first the mate of a red $q$ edge in a permitted row when available. They exist since prior red moves there number at most $j$ and $f\ge 2k-1+j$. At this point Alice has taken at most $j+k-1\le2$ permitted edges. Apply the same rule for at most two pending rows to allow at most one contribution three. Whatever happens afterwards,
```math
 z_p\le -1-T-j-b+a-2k=-3,
```
where here $z_p$ denotes the final exterior score. This proves the first test.

## Second test

If $j=1$, open $pv$ and answer **every** red opening of a positive row by its mate until Alice takes $qv$ or opens a negative row. In the latter case take $qv$ and secure the easy finish as before. In the former, recalculate $a,c,T$ and relabel $p,q$ if necessary to put the smaller score at $p$. There are now no special moves, and the bound $b-1$ on required rows is sufficient for the new bound $b+T-1$ since $T\ge0$. Use the suffix of the core strategy already being followed.

Thus assume $j=0$ and use the current counts. Again write $D=b+T-1$. If $a\le D$ use [the ordinary test](lastfight.md). Otherwise $a-D=4-c-T$ is one or three. As before we need $k=(a-D+1)/2$, either one or two, blue incidences at $p$ on positive rows if all negative openings are captured.

Start by opening the negative rows at $p$. When Alice opens a positive row, test whether it is required in the **current** core position.

* If required, take the other edge of the positive row and continue.
* Otherwise, take the other edge of the pending negative row in blue. Switch to a strict core strategy in which the positive row just touched cannot be critical. Protect all other positive rows from now on. This wins since there is a row contributing minus three, and only the permitted row could contribute three.

If Alice opens another negative row while one is pending, take the pending mate in blue and protect all positive rows. On a capture continue to the next negative row.

If all negative openings were captured, at most $D$ positives have been touched since all of them were required on the same core path. There are at least $2k-1$ untouched positives. Bob starts by taking an edge at $p$ in one of them. When $k=1$ this suffices. Protect all remaining positives. When $k=2$, proceed as follows until a second blue incidence at $p$ is secured.

* If Alice takes the other edge of the row just opened by Bob, take $p$ in another untouched row.
* If she opens a row at $q$, take its $p$ edge.
* If she opens a row at $p$ and the row is required now, take its $q$ edge and repeat.
* If she opens a row at $p$ and the row is not required now, take $p$ in another untouched row. Switch the core strategy to guarantee that the row just opened in red cannot be critical, and allow it alone to contribute three.

Whenever needed that other row exists. At most $D$ distinct rows have been opened in red as required rows on the path so far. Besides these, only the first blue opening and at most one newly permitted row need be excluded, and $a\ge D+3$ in this case. After securing the second blue at $p$, keep every other positive row at most one. The bound at $p$ follows from the same calculation with $j=0$. This proves the adaptive test.
