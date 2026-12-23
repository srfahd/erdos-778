# Protecting only selected rows in the three-vertex transfer

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case II up to the last ordinary spoke](lastv.md) and [the notation after that spoke](lastfight.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778). The core has order $m\ge7$ congruent to three modulo four. Assume Alice wins on $K_m$. Let $g>0$ be the even number of free core edges after Alice plays the last ordinary spoke.

**Theorem.** Bob wins in this continuation whenever
```math
 3g\le m-3+2T.
```
In particular he wins if at most $(m-3)/3$ core edges remain. A stronger condition depending on the remaining graph appears below.

## An exterior criterion

Recall that $v,p,q$ have scores $3,-1-T,-1+T$, with $T\ge0$. There are $b\ge1$ open negative rows and $a$ open positive rows. The pair $pv,qv$ is free when $j=1$ and already split when $j=0$. The parity condition is $T+a+b+j$ even.

Allow a specified nonempty set of $f$ positive rows to contribute three. Protect the other $d=a-f$ positive rows, requiring each to contribute at most one. Still require the comparison on the whole board with every core score provisionally replaced by zero. As a separate exterior game with Bob first these two tests can be attained **exactly when**
```math
 b+T>d.
```
In the actual application $a=b+3-c$ where $c$ is the number of earlier completed rows. Thus allowing $4-c-T$ chosen positive rows suffices whenever that number is positive. If no rows need relaxation, use [the earlier criterion](lastfight.md).

**Sufficiency.** Answer each red opening of a protected row immediately by its other edge, keeping all other plans unchanged. Even if Bob has to open a protected row, it then already has a blue. The total increase at $p$ from protected rows is at most $d$.

If the special pair is free, start with blue $pv$. Consider the first red move outside protected rows.

* If it is $qv$, start the procedure below.
* If it opens a negative row, take $qv$ blue too. Now $v$ scores one. Keep every positive row at most one from here on. This suffices since $p,q$ finish with sum minus two.
* If it opens a permitted positive row, leave $qv$ pending and start the procedure below. This red move increases $p$ by at most one, canceled by blue $pv$.

If the special pair was already split, start the procedure immediately. In all cases reaching it the unprotected moves so far have not increased $p$.

Open each negative row at $p$ in blue. If Alice takes its other edge, proceed to the next. If she makes any other move outside protected rows, take the other edge of the current row in blue. This gives a contribution minus three there. The score of $v$ cannot exceed three, every row contributes at most three, and $p,q$ cover one another. Keep protecting the designated rows through the end.

If Alice has taken the other edge in every negative row, it is Bob's turn. Take the remaining edges at $p$ outside protected rows whenever possible, still answering interruptions in protected rows. Thus Bob gets at least half the remaining unprotected incidences at $p$. The final score there is at most
```math
 -1-T-b+d\le-2,
```
hence at most minus three by parity. This again suffices. The sum at $p,q$ is always minus two since the exterior board has even size and each move touches exactly one of them.

**Necessity for these tests.** If $d\ge b+T$, Alice first opens $T$ untouched protected rows at $p$, one at a time after the first blue. This is possible since $b\ge1$. Each requires an immediate reply. Match the $b$ negative rows to different remaining protected rows. Match the special pair if present to a permitted positive row. Match all leftover positive rows in pairs, possible by parity. As in [the earlier argument](lastfight.md#necessity-for-the-two-tests), include the first blue in these matches, responding to it now, and split each matched pair in each column. Thus $p,q$ both score minus one. A negative row blue twice would violate the protected bound on its mate. Hence the minimum is minus one. Either $v$ scores at least three, or the special pair is blue twice and its mate scores three. Both tests cannot hold.

## Applying the criterion

The prescribed strategy in the core, with Alice next there, guarantees a strict Blue win. Its final core vector $z$ has even entries, sum minus two and $F(z)=\max z+\min z\le-2$. A light outcome has just one minus two and all other entries zero. All other outcomes are heavy, with minimum at most minus four and maximum at least two.

For the permitted set $S$ of size $f$, it is sufficient that
```math
 F(z+2\mathbf1_S)\le-2
```
for every heavy outcome of that strategy. Indeed, the new maximum is at least two, so the new minimum is at most minus four. The actual row contributions increase these modified bounds by at most one. Hence the core has a nonpositive comparison and a minimum at most minus three, covering $v$. As before $p,q$ cover each other. A light outcome is settled by the exterior comparison itself. Interleave the two strategies as in [the earlier proof](lastfight.md#blue-strategy).

In particular it suffices to protect all possible heavy maxima and at least one minimum in every heavy outcome. Protecting only the maxima may miss an increase at the minimum.

## Counting the rows

If no light outcome is possible, protect every positive row by splitting its edges, split $pv,qv$ if present and split the negative rows too. Bob can initiate splitting by opening one pair and renewing when Alice takes its mate. A heavy core suffices. Likewise if Bob can force a heavy win by starting in the remaining core, start there and play the exterior splits with Alice first. Both parts have even size and the same pass convention applies.

Otherwise let $s_i$ be the present core score and $l_i$ the remaining core degree. Put
```math
 U_i=(l_i+s_i)/2,\qquad W_i=(l_i-s_i)/2.
```
Final core scores belong to $[-2W_i,2U_i]$. The two arrays are integral and have sums $g-1,g+1$, respectively. Existence of a light coloring implies $W_i\ge0$ everywhere. All $U_i$ are nonnegative except for **at most one possible minus one**.

Put $`X=\{i: U_i\ge1\}`$ and $`Y=\{i: W_i\ge2\}`$. Among open positive rows protect precisely those in $X\cup Y$. Every allowed row has core score between minus two and zero in every outcome, so all heavy maxima and minima are protected. If the set allowed is nonempty, it suffices that $d<b+T$. If it is empty this inequality also suffices by the earlier criterion.

Write $g=2s$. Let $\epsilon=1$ if a negative $U_i$ occurs and zero otherwise. Then
```math
 |X\cup Y|\le 2s-1+\epsilon+s.
```
In fact Bob also wins at equality in this count. Then $X,Y$ are disjoint, $|Y|=s$, every positive $U_i$ is one, and the final core maximum is at most two.

* If $U_i=-1$ and $l_i>0$, start in the core with a blue edge at $i$, forcing its score at most minus four.
* If two vertices of $Y$ are adjacent in the free core graph, start with their common edge. Outside the preceding case each has $U_i=0$ and degree at least two. After any red answer another blue at one of them gives a score at most minus four.

Either start gives a heavy win. In the remaining case $Y$ is independent and each of its $s$ vertices has degree at least two. There are exactly $2s$ edges, so each has degree two and every edge joins $Y$ to its complement. At most one unit of $W$ is outside $Y$. Consequently some vertex of $X$ has $W_i=0$ and degree one. Indeed $|X|=2s-1+\epsilon$, and in the only case $|X|=1$ the degree-two vertex in $Y$ needs two distinct neighbors.

Now Alice could open the remaining core at that degree-one vertex, making its score two. She can split the two edges at each vertex of $Y$ as first player by opening one such pair and renewing after a capture. No score falls below minus two. This contradicts the strict core strategy with Alice next.

Thus it suffices that $3s-1+\epsilon\le b+T$. Since $b=(m-3)/2$ this proves the theorem, and improves the right side to $m-1+2T$ if every $U_i$ is nonnegative.

## An obstruction to separating the outcomes

For a residual core the availability of a strict win as second player need not imply the ability to force either a heavy win or a light win as first player. Here is a local example. Take free edges $01,02,03,14,24,34$ in that order, indexed from zero. The initial scores are $(-1,0,0,0,-1)$, with any other vertices isolated at zero. Bob moving second can split the two edges at each of $1,2,3$, guaranteeing a strict win. The only heavy winning blue triples of indices are $012,345$. The light ones are $015,024,123,045,135,234$.

If Bob moves first, Alice answers on the same side of the bipartition at the same degree-three vertex to prevent a heavy win. To prevent a light win, by symmetry suppose Bob opens with index zero. Alice takes index five. Only $024$ remains possible, so she can prevent it on her next turn. The example concerns the residual game alone. It does not assert that a specified full-game strategy reaches this state.

## Checks

Run `python3 -B criticalrows.py`. The [test](criticalrows.py) searches the exterior game up to six pairs with $0\le T\le a+b+j+4$ of the indicated parity. The 295 positions give 19 failures of the two tests and 376,145 searched states with fresh caches. It also checks the equality argument on six labels with two or four free edges. Reconstruct the present scores from each possible light coloring and retain the cases attaining the count bound. In all 2,040 distinct cases Bob can force a heavy win as first player or cannot force a strict win as second player. Finally the test checks the six-edge example. The proofs do not use the enumeration.
