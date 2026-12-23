# Using the openings as well as the replies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [interleaved column theorem](columnmix.md), the threshold
can be reduced to
```math
             t\ \ge\ \frac{-k\min d-S}{2}.
```
This includes arbitrary $S\ge0$. Use the same game and notation.
As before it suffices to treat $k\ge4$, asymmetric initial scores
and $F\le0$.

Set $B=-\min d$. Now $N_i=(B-d_i)/2$ is a nonnegative integer
since $\max d\le B$. Use these opening counts as before. If no
choice of $y$ wins by the first count, then $S=0$ and every
$C_y=(B+d_y)/2$, hence $N_y+C_y=B$. We have $B\ge3$ since on
$[-2,2]$ a common-parity multiset summing to zero is symmetric.

Form a multigraph with one edge for each column opened so far,
joining the labels of its first red and first blue. This graph
is $B$-regular. If every label has a single distinct neighbor
then the neighbors form pairs $i,y$ with $N_i=C_y$. Thus each
pair has $d_i=-d_y$, contradicting asymmetry.

Choose a label $y$ with at least two distinct neighbors. Use
**all** $B$ columns in which the first round used $y$, in either
color. In each, just one other label has been taken. Every
$i\ne y$ therefore has at least one free link in this family,
and at most one label has just one, by $2(B-1)>B$. Pair two
free links at each label having at least two. Take the exceptional
link first if present and respond to any blue opening of an intact
pair with its mate. Complete this family, then take $y$ at the
first opportunity in every remaining column of the batch.
This gives $r_i\ge1$ throughout while securing every possible
link at $y$, so the same positive pair sums prove $F>0$.

## A strict difference from sequential play

For every even $k\ge4$, start with one score $1-k$ and $k-1$
scores equal to one. If Alice must finish each column before
starting another, Bob can prevent $F>0$ for every horizon.
Indeed every $H_j$ in the [sign test](columnheat.md) starts
nonpositive, and the same is true after each rounded update.

With interleaving, Alice can force $F>0$ exactly for $t\ge k/2$.
Each score changes by at most $t$, so $F$ can increase by at
most $2t$ from $2-k$. For sufficiency, open $k/2$ columns at
the unique negative label. Among the $k-1$ positive labels
choose one that received no first blue reply. Take it next
in each column. It reaches $1+k/2$, and the lowest any label
can finish is $1-k/2$. This gives the strict comparison, which
persists on opening subsequent columns at the same leader.

For an independent finite check run `python3 -B columnbatch.py`.
The [script](columnbatch.py) uses ordinary minimax on the two
families of rules, testing every positive horizon up to $k/2$
for this example at $k=4,6$ and also for $(-3,-1,1,1,1,1)$ and
$(-4,-2,0,2,2,2)$. In each list the sequential checks all give
Bob a win, while the interleaved checks give him a win only
below $k/2$. The total numbers of distinct positions over
these eleven separate tests are 8,062 for the sequential rules
and 19,978 for interleaving.
