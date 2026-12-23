# An exact reduction for arbitrary initial color counts

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [outside board](reserve.md) of [Erdős 778(iii)](degree.md)
with $k\ge2$ even exterior vertices and Alice next. Bob wants to
keep each surviving row nonpositive and ensure $F_X\le0$, comparing
the extremes on the exterior vertices. We impose **no condition
on the difference between blue and red edge counts in the core**.

Remove all $t$ fresh rows. On the remaining outside board, called
the residual board, use the actual current scores and let Alice
start. The residual test asks whether **one fixed pairing** of
the exterior vertices lets Bob keep every remaining row and
every pair sum nonpositive at the end of this game. The strategy
must work for all the pairs simultaneously. It may be adaptive.

**Theorem.** Let $D$ bound the absolute values of the initial
exterior scores. On the residual board let $E$ count free edges
and $h$ bound the free degree of each exterior vertex. Take
nonnegative integers for these bounds and $L$. Set
```math
 M=D+h,\quad B=kM+1,\quad
 T=(k+1)M+4E+L+4,\quad N=T+M .
```
For $t\ge kN+4B$, Bob succeeds if and only if the residual test
passes. If it fails, Alice can force a positive row or both
$F_X>0$ and an exterior maximum greater than $L$. In particular
the size of the test is independent of the number of fresh rows.

For the easy direction, pair the fresh links according to the
successful pairing within each row. Split these edge pairs
and follow the residual strategy. They coexist by the
[interleaving rule](adaptive.md#1-a-stronger-game), with spare
blue moves only helping. The same holds for free moves in
the core. The partner of an exterior maximum certifies the
comparison.

For necessity Alice can confine play to the outside, simulating
departures by Bob [as before](reserve.md#keeping-rows-in-reserve).
We may assume Bob answers every red move in a row of score zero
in the same row. Otherwise Alice can finish the now positive
row for a violation. If $k=2$ she can split every fresh row this
way before playing the residual board. If she wins by a positive
sum on its single pair, she may also ensure a maximum greater
than $L$ by opening all fresh rows at the same endpoint, since
$t>D+h+L$. So take $k\ge4$.

The [sharper threshold](#a-threshold-independent-of-the-number-of-unplayed-residual-links)
below suffices without $h$ or $E$. In terms of the excess $w$
of red over blue in the core, truncated below at zero, it reads
```math
                 t\ge k(17D+10k+17w+4)+4+L.
```

## Obtaining one pairing before residual play

Open $N$ rows at each label, leaving these $kN$ rows pending.
Let $m_{ij}$ count openings at $i$ answered at $j$, and put
$C_j=\sum_i m_{ij}$. We claim that either Alice already has her
strategy or there is a pairing with $m_{ij},m_{ji}\ge T$
for every pair.

Choose a prospective leader $y$. Alice can get it in red in
all these rows except the $C_y$ answered at $y$, by taking
it next wherever available. Each $l\ne y$ already has $N$ reds.
If $r_l$ further reds are obtained at $l$, counting also
additional rows opened at $y$, then the final sum on $y,l$
will be at least
```math
                  -2M+2(N-C_y+r_l).
```
Here we charge the entire residual board adversely. Choose a
deficient $y$ if any $C_y<N-M$, in which case this suffices.
Otherwise $C_y\le N+(k-1)M$ for every $y$. In either case
the leader obtained in this way will score at least
$kN-2(N+(k-1)M)-M>L$, using $k\ge4$ and the choice of $N$.
Extra rows opened at $y$ only help.

Keep pending the rows where the first red or the first blue
was at $y$. To get all the desired sums positive it suffices to
obtain
```math
             b_l=\max(0,C_y+1-N+M)\le B
```
extra reds at each $l\ne y$. In the pending rows the link to
$l$ is free in $N+C_y-m_{yl}-m_{ly}$ cases.

Suppose for some $y$ these individual availabilities are all
at least $b_l$. In $4B$ extra rows open at $y$. For all but
possibly one other label, at least $2B$ of its links remain free
there, since just $4B$ replies have been made. For each such
label pair $2B$ of its free links into $B$ pairs and play out
these extra rows. Alice answers a blue move opening an intact
pair with the mate, moving freely otherwise. Each pair gets a
red link. Every move called for is legal since Bob has to stay
within the row and each row has even size on Alice's turns.

For the possible exceptional label take the needed extra reds
as second moves in the pending rows, where $y$ was already
played. Finish all rows as planned. Hence if this fails to
supply Alice with a win there is for each $y$ a label $l$ with
```math
      N+C_y-m_{yl}-m_{ly}<C_y+1-N+M .
```
Thus $m_{yl}+m_{ly}\ge2N-M$. Each count is at least $T>N/2$.
Since no label served as an opening more than $N$ times, the
resulting partners are unique and mutual.

## Leaving an equal number of rows for each orientation

Keep exactly $T$ of the above rows in each orientation of each
pair. Close the other $kM$ rows, preserving every pair sum.
Indeed in a row opened at $i$ and answered at $j$ from a
different pair, first take the mate of $j$. Continue to answer
any blue move at a label whose mate is free by taking that mate.
Whenever all used labels are paired, restart at any free label.
Just before a blue move there is exactly one label used without
its mate, so this gives opposite colors to each pair. The same
rule from a paired state covers the rows opened on partners.

At this point the retained rows also contribute zero to every
pair sum. They have one red and one blue in each row. Surplus
fresh rows remain untouched. Call all these rows together the
reserve.

## Simulating a strategy on the residual board

Suppose the test fails. For the pairing just found, follow a
winning Alice strategy on the residual board. Real play in this
section refers to the outside game. Each simulated red is real.
Bob might refuse to play an edge of the simulation. We show
that after at most $E$ blue replies either a residual row can
be made positive or some pair has **positive real sum** on
an Alice turn.

After a simulated red take the actual blue response, which
exists because of the reserve. If it is free in the simulation
use it. Otherwise take a fictitious blue edge there if one
is available. A fictitious blue edge is still free in reality.
Each can carry at most one mark, specifying a pair incident
to that edge.

* A blue move in the reserve creates a mark for the pair at
  the chosen label.
* A blue move taking a fictitious edge releases the mark on
  it if present.
* For a new or released mark at $P$, choose the next fictitious
  edge incident to $P$ if possible, and put the mark on it.
  Otherwise discard the mark. When no mark needs placing,
  play any available simulated blue.

If the simulated board has just filled with red, process the
real blue move with no new fictitious edge. The number of
actual blue moves here is at most $\lceil E/2\rceil$.
The case of an initially empty board needs no replies.

For any pair $P$ whose marks have never been discarded, its
real sum is at least its simulated sum. In fact each blue in
the reserve at $P$ costs one unit, compensated by a distinct
fictitious blue still free in reality and incident to $P$.
In this count the earlier rows and the first moves in the
retained rows contribute zero on each pair. The real scores
of residual rows are also at least their simulated scores.

At the first discarded mark for $P$ all residual incidences
there are already simulated. The simulated sum on $P$ is
therefore frozen and even, since all the fresh rows were
removed whole. If positive, it is at least two. The real sum
is then at least one, losing only this one mark, and we stop
immediately. Otherwise the simulated sum on $P$ can never be
positive. Thus when the simulated strategy wins, either we
have already stopped, a residual row is positive on Alice's
turn, or a winning pair has lost no marks and is positive
in reality. This proves the assertion.

## Using the reserve after a positive sum

Write the positive pair as $`P=\{y,z\}`$. Use only the retained
and surplus rows untouched by Bob during the simulation. At
most $E$ reserve rows are excluded. Outside the rows now being
used, the total contribution to the final score at each label,
including its initial score, has absolute value at most
```math
                        W=M+kM+E .
```
This allows for all residual edges, all $kM$ rows previously
completed and all excluded reserve rows.

At least $2T-E$ retained rows were opened on $P$ and remain
untouched since then. In each, all other labels are free.
Finish those rows first, pairing available links vertically
at each $l\notin P$ as before to get at least $T-E$ new red
links there. In the other retained rows under consideration
take $y$ next and finish the rows. Open all untouched surplus
rows at $y$. This does not decrease the sum on $P$.

Among the retained rows under consideration $y$ is blue at
most $T$ times, and every $l\notin P$ is red at least
$2(T-E)$ times, counting at least $T-E$ original openings
at $l$. Thus after all moves, even allowing for everything
outside these rows and the surplus rows, we have
```math
        d_y\ge kT-E-2T-W>L,\qquad
                  d_y+d_l\ge 2T-4E-2W>0 .
```

Finally in the remaining outside game at each turn take an
edge with the most endpoints in $P$. The sum on $P$ cannot
decrease over any round, nor on a last red move. Thus $y$
finishes above $L$ with positive sum with every other label,
and $F_X>0$ follows. This completes the proof.

In particular the [full-game consequence](reserve.md#consequence-for-the-full-degree-game)
applies with $t\ge kN+4B$ using $L=\lceil m/2\rceil+k$ in
the definitions above, replacing the criterion there by the
residual test. The potential proof there uses only the row
bounds and the initial number of core red edges.

## A threshold independent of the number of unplayed residual links

Write $b$ for blue minus red in the core at the outset and put
$w=\max(0,-b)$. The theorem also holds with the following
parameters, without a bound on either $E$ or $h$.
```math
  M=3D+2k+2w,\quad G=2w+1,\quad B=kM+1,\quad
  N=2D+3G+M+w+1,\quad t\ge kN+4B+L.
```
In the residual test it suffices to try only pairings $P$ with
```math
                 d_i+d_j+n_{ij}\le0\qquad(\{i,j\}\in P),
```
where $n_{ij}$ counts rows initially at score zero with exactly
one free link to $i,j$. For each such pairing, retain only the
internal edges and those nonfresh rows that either have negative
score or contain an unpaired link, meaning a free link whose
partner in its row is unavailable. At most $2w$ such rows
are needed. Keep all initial scores when removing rows.
As usual a row already positive settles the matter for Alice.

### Finishing links without a large loss

On any remaining outside board, Alice to move, she can preserve
the sum on a chosen pair $Q$ while losing at most $k$ at
any one label. Indeed pair the remaining links separately at
each exterior endpoint, leaving at most one loose link per
label. Pair the loose links of $Q$ and the remaining internal
edges touching $Q$ just once in a single list, again leaving
at most one loose item. If the internal edge of $Q$ is free,
take it first. Otherwise take the loose item of the list first
if present. Answer any blue move opening an intact pair by
its mate, moving freely otherwise. The possible loss of one
unit on the list is allowed only after gaining two on the
internal edge of $Q$. On each label at most one link and at
most $k-1$ internal edges can cause a loss.

### Getting the stronger pairing

For $k\ge4$ use the opening argument with the new $M$ and $N$. In place of
charging every residual edge adversely, use the finishing
rule above after the fresh rows. For any one exceptional
label $l$ in the $4B$ argument we can afford first to play
```math
                       c_l=\min(n_{yl},2D+1)
```
rounds on distinct zero rows counted by $n_{yl}$, taking the
unique free link to $y,l$ in each. Bob must reply in that
row, giving an increase of one in the sum each time.
Use the finishing rule with $`Q=\{y,l\}`$. This costs at most
$2D+1+k$ per label besides the initial scores, within $M$
in total. If no exceptional label is needed use any $Q$.
As before any $C_y<N-M$ gives a win immediately. In all
other cases $C_y\le N+(k-1)M$ since their sum is $kN$.
The leader chosen in either case finishes with at least
$t-2(N+(k-1)M)-M>L$, including all extra rows.

Thus in the individual availability tests we may replace $b_l$
by the smaller requirement
```math
  b'_l=\max\left(0,C_y+1-N-
             \left\lceil\frac{d_y+d_l+c_l}{2}\right\rceil\right).
```
The $4B$ rows still give $B$ extra reds at every nonexceptional
label. At the single possible exception $b'_l$ suffices by
the increase just proved. Failure for every $y$ therefore
gives partners with
```math
       m_{yl}+m_{ly}\ge2N+
              \left\lceil\frac{d_y+d_l+c_l}{2}\right\rceil.
```
Since both counts are at most $N$, we have $d_y+d_l+c_l\le0$.
This excludes truncation at $2D+1$, proving the stronger
pairing condition. Each count is at least $N-D>N/2$, so
the partners are unique and mutual.

For $k=2$ there is no zero row with just one free link. If the
single pair sum is positive, open all fresh rows at the same
label and then use the finishing rule. Otherwise the stronger
pairing already exists.

### Bounding the active rows

Let $I$ be red minus blue on internal edges. Initially the
sum of all exterior scores is $S=b+I$, and the sum of all row
scores is $b-I$. The stronger pairing implies $S\le0$, so
$b\le I\le-b$. There are at most $I-b$ negative rows.
The number of zero rows containing an unpaired link is at
most $`\sum_{\{i,j\}\in P}n_{ij}\le-S`$. This gives at most
$I-b-S=2w$ retained nonfresh rows as claimed. In the case
$k=2$ all other nonfresh rows are complete, so playing the
fresh rows first as above and then the residual game now
suffices, since $h\le k-1+2w$.

A winning Bob strategy on this smaller board extends by splitting
the omitted links in their pairs within each row. It remains
to prove the winning alternative for Alice if none of the
smaller boards for the indicated pairings admits such a
strategy.

### Retaining unequal numbers of rows

Return to $k\ge4$. For each pair $`\{i,j\}\in P`$ keep **all**
the $m_{ij}+m_{ji}$ openings answered at the partner. Close
the exceptional rows exactly as before. Their number is
```math
   \sum_{\{i,j\}\in P}(2N-m_{ij}-m_{ji})\le -S/2\le w.
```

In the simulation use only the retained nonfresh rows and
the internal edges. The omitted nonfresh rows join the
reserve, but will not be used for additional red openings.
The parity at a frozen pair is unchanged because whole linked
pairs have been omitted. Stop as soon as any real pair sum
or row score is positive. Until then $b+I\le0$ still holds
with the current $I$. If there have been $g$ blue moves in
the reserve during the simulation, the sum of the retained
nonfresh row scores is $b-I+g$, since only these departures
have changed the total score on the other rows. Hence
```math
                  b+g\le I\le-b,\qquad g\le 2w.
```
Including the possibly decisive reply there are at most
$G$ departures. This bound guarantees the availability of
reserve edges throughout, even if the simulation takes many
more than $G$ rounds.

### The final attack

Use the matched rows and surplus fresh rows untouched during
the simulation. Then finish everything else by the finishing
rule for the positive pair $`Q=\{y,z\}`$. The final contribution
per label outside the rows used in the attack is at least
$-W$, where $W=M+w+G$. Indeed before the finishing rule,
charge the initial scores, at most $w$ closed exceptional rows,
already played portions of at most $2w$ retained nonfresh
rows, $k-1$ internal incidences and at most $G$ contaminated
reserve rows. This costs at most $D+w+2w+k-1+G$ at any
one label. The finishing rule costs at most $k$ more.

At least $2(N-D)-G$ matched rows on $Q$ remain untouched,
so in these rows each $l\notin Q$ gets at least $N-D-G$
red links by the vertical pairs. Each such $l$ also has at
least $N-D-G$ original red openings among the other untouched
matched rows. As before take $y$ next in those rows and first
in the untouched surplus rows. Thus $y$ is blue at most $N$
times in all the rows used for the attack, and the sum on $Q$
does not decrease. This gives
```math
    d_y\ge t-w-G-2N-W>L,\qquad
    d_y+d_l\ge 2(N-2D-2G)-2W>0\quad(l\notin Q).
```
This proves both the threshold and the stated reduction
of the test.

## Bounding the remaining game in terms of the excess alone

For **each proposed pairing**, the remaining test has an even
smaller form. It can be decided by elementary checks followed,
if necessary, by a game on at most
```math
                   3w\text{ vertices and }2w^2+w\text{ edges}.
```
This bound applies to the residual test itself, regardless of
the number of fresh rows. It does not bound the number of
candidate pairings.

Use a vertex for each pair of labels and for each residual
row. The score $s_x$ at such a vertex is its pair sum or
its row score. A free edge joins its two corresponding
vertices, allowing a loop within a label pair. A loop counts
twice at its vertex. The goal for Bob is to finish with all
scores nonpositive. We have
```math
           \sum_x s_x=2b,\qquad s_x\equiv\deg(x)\pmod2.
```
The first identity counts each previously colored outside
edge twice. The parity follows from the even size of a row
and the even sum of all initial degrees in a pair of labels.
Removing entire fresh rows preserves both relations.

**Cancel parallel edges in pairs**, including pairs of loops
if present. This preserves the winner. Bob can extend a
winning strategy on the smaller game by splitting the removed
pairs. Conversely simulate his winning strategy on the larger
game. Whenever it takes one of the removed edges respond with
the other in the simulation. Thus it eventually plays in the
smaller game whenever a reply there is required. After the
smaller game finishes, any unused pairs can be played out
with the simulated Alice ensuring at least one red edge per
pair. On each pair still unused she answers a blue opening by
its mate, moving freely otherwise. Any such contribution is
nonnegative, so the scores on the smaller game must also be
nonpositive. Both displayed relations persist after cancellation.

On the resulting simple graph with possible loops, reject the
pairing if any of the following necessary conditions fails.

1. All scores are nonpositive. Indeed Alice can preserve any
   one score by maximizing incidences there on each turn. In
   particular $b\le0$.
2. No edge has both ends among the vertices of score zero,
   including a loop. After taking that edge Alice has at
   least one positive score there even after a reply, since
   no identical edge remains. She can then preserve it.
3. For each negative vertex $x$, let $z_x$ count neighbors at
   score zero and let $a_x$ be one if $x$ has a loop and zero
   otherwise. Then
   ```math
                         z_x+a_x\le -s_x .
   ```
   Alice can take the edge from $x$ to each such neighbor in
   turn. Bob has to respond at that neighbor, or Alice can
   preserve its new positive score. By simplicity the response
   misses $x$, and by the second condition it also misses every
   other zero vertex. This gains $z_x$ at $x$. If a loop at
   $x$ is present, take it next for a further net gain of at
   least one. Again Alice can preserve what she has gained.

4. No edge joins two vertices both of score $-1$ and both
   carrying a loop. Alice would take that edge, leaving after
   any reply one of the two vertices at zero with its loop
   still available. Taking that loop gives a positive score
   even after the next reply.

There are at most $2w$ negative vertices, since the total
deficit is $2w$. At most $2w$ edges meet the zero vertices by
the second and third conditions. Every nonisolated zero vertex has
degree at least two by parity, so at most $w$ of them remain
after deleting isolated vertices. Edges between distinct
negative vertices number at most $\binom{2w}{2}$. The edges
to zero vertices and the loops together number at most $2w$,
again by the third condition. Thus
```math
                    |E|\le 2w^2+w.
```
Now use ordinary minimax on the remaining graph. When $b=0$
there is no remaining edge, recovering the
[balanced criterion](exactpairs.md).


### A core with exactly one more red edge

When $b=-1$ the four checks are already sufficient. Delete
isolated vertices of score zero. With a single negative vertex
of score $-2$ only a possible loop there remains, which is safe.
Otherwise there are two negative vertices $x,y$, both at $-1$.

Any remaining zero vertex must be adjacent to both $x,y$.
There can be only one such vertex, by the third condition,
which also excludes both loops in this case. Parity excludes
the edge $xy$, so Bob simply splits the two links.

If no zero vertex remains, parity requires $xy$ and the
fourth condition allows at most one loop. With no loop the
only edge is safe, and with one loop Bob splits the two edges.
Thus no game search is needed for either $b=0$ or $b=-1$
once a pairing is proposed.

### Two more red edges in the core

For $b=-2$ one further round suffices. Apply the four checks
above after cancellation and discard isolated zero vertices.
If they pass, Bob wins precisely when for **every** red choice
he has a blue reply after which the same four checks still
pass. If there are fewer than two edges, test the final
scores directly.

We give a finite proof. Run the [enumerator](pairkernel.py)
with Python 3.10 or later.

```sh
python3 -B pairkernel.py
```

Use deficits $-s_x$. The positive deficits form one of the
five partitions of four. There are at most two nonisolated
vertices with deficit zero, each with a nonempty even set
of neighbors among the positive deficits. Enumerate these
sets independently, then every subset of possible edges on
the positive deficits, including loops. The preliminary
check on the links alone uses only the bound on neighbors
of deficit zero, which adding internal edges cannot repair.
Check all four conditions and the parities of the degrees.
Keep the lexicographically least sorted edge list under
all permutations preserving deficits.

On each representative compare unrestricted minimax with
the one-round test. Both use a universal choice of red and
an existential choice of blue. The former uses only final
deficits to decide the game and has no pruning based on
the four checks. The results agree on all cases.

| Positive deficits | Representatives | Bob wins |
| --- | ---: | ---: |
| 4 | 2 | 2 |
| 1,3 | 6 | 6 |
| 2,2 | 7 | 7 |
| 1,1,2 | 24 | 19 |
| 1,1,1,1 | 30 | 15 |
| Total | 69 | 49 |
