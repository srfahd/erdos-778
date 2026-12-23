# Lifting the two center interruptions to fourteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices).
We reduce $Y_2,Y_3$ on **fourteen** from
[the marked sixteen](mark16.md) to smaller games, in particular
[the three finishes A, B, C on twelve](doublecenter.md).
Here are the starting positions, both with Bob next. Unlisted scores
are zero.

| Game | Missing edges | Scores starting at 0 |
| --- | --- | --- |
| $Y_2$ | 02 03 04 12 | $3,-1,0,1,1$ |
| $Y_3$ | 02 03 04 05 06 12 | $3,-1,0,1,1,1,-1$ |

On withdrawing a pair split the two crossings to each common free
neighbor. The internal edge is already played. A crossing with no
mate is a single. Charge one to each surviving endpoint of a single.
Unless specified otherwise split singles in pairs and concede the last
if necessary, so the pair sum increases by at most the parity of the
number of singles. A sum bound of minus four allows us to use a
ceiling of three elsewhere, apart from disjoint pairs of nonpositive
sum. This follows by odd parity.

## The ceiling on twelve

The center 0 has $h$ occupied spokes. At most one other edge $f$ is
occupied, counting as red. Alice plays next. At each leaf count one
for any free spoke and exclude the contribution of $f$ when computing
the external score. A reduced leaf has external score at most minus
one. Assume all external scores at most one except when explicitly
allowing a high leaf at three.

On ten vertices, with the center's score plus the parity of its
remaining degree at most three, split its spokes in pairs, conceding
the last if necessary. With $f$ present and no high leaf, or $f$
absent and at most one high leaf, [the nine-vertex tests](upto21.md#checks)
give the ceiling. Get three blue incidences at each vertex on the
nine, increasing to four at a high leaf.

On twelve assume the same bound on the center, no high leaf and
$f$ absent. Concede one spoke if an odd number are free, treating
it as played. Split free spokes until the first red edge between
leaves. Remove two leaves off this edge by taking their common edge
in blue. Choose two with the same spoke status, both played or both
free. Such a pair has sum at most zero. If both spokes are free we
can split them together, since the free spokes can be paired anew.
Apply the ten-vertex rule.

With $f$ present and no high leaf we use the following rules.

**Three or five spokes.** For center score at most three, if
$h=3$ or if $h$ is odd with two reduced leaves, use
[the bounds on twelve](mark16.md#bounds-on-twelve).
For $h=5$ with center score at most three and one reduced leaf $r$,
on a red spoke take a different free spoke away from $r$, giving
two reductions. On a further red edge $g$ between leaves consider
the endpoints of $f,g$.

* If the edges are disjoint or $r$ is among their endpoints, withdraw
  two leaves off $f,g,r$ with identical spoke status, as in the
  two-reduction proof. The same [nine-vertex checks](holes19.md#removing-a-pair-and-completing-the-spokes)
  only need the one retained reduction in these cases.
* Otherwise the two edges form a path missing $r$. If two of the
  five played spokes end off the path and $r$, join their leaves in
  blue and withdraw them at sum at most zero. On ten this gives
  five holes with maximum degree at most three and a reduction at
  $r$. Use [the single reduction](reduced10.md).
* Otherwise all three path vertices and $r$ have played spokes.
  Join two leaves with free spokes in blue and withdraw them.
  Count the spoke to $r$ as blue and the other four as red. This
  is the first ten-vertex test of [the four-hole proof](holes19.cpp),
  with the path among the four red neighbors.

**Four spokes.** For $h=4$ and center score at most two no
reduction is needed. After a red spoke join and withdraw two leaves
with played spokes off $f$. Three spokes and $f$ remain on ten,
covered by [the four-hole lemma](paths18.md#four-holes).
Alternatively concede an edge between two fresh leaves and use
[the five-hole theorem](fiveholes.md).

On a red leaf edge $g$, if any endpoint of $f,g$ has a free spoke,
choose one leaf with played spoke and one with free spoke, both off
$f,g$. Join them in blue. Their sum is at most minus one. Concede
the one unmatched spoke, keeping the sum nonpositive and the center
at most three. On ten the five holes have maximum degree at most
three and cannot form a diamond. Indeed that would put both $f,g$
among the three remaining played neighbors. Apply
[the five-hole theorem](fiveholes.md).

If all endpoints have played spokes, join and withdraw two leaves
with free spokes. On ten there are four occupied spokes and the
two edges $f,g$ among their leaves. Two blue incidences at the
center and three at the rest suffice. Use the two tests called
`four` below.

## A high leaf on twelve

Here $h=4$, vertex 0 scores two, there is no $f$ and we allow one
high leaf $z$ with external score three. A different leaf $y$ with
its spoke played scores minus one.

If $0z$ is free and Alice takes any other edge, take $0z$. There
is no high leaf. A red between leaves gives $h=5$ with a reduction
at $y$. A spoke gives $h=6$ with center score two and the leaves
intact. Both give the ceiling. If Alice takes $0z$ instead,
join $y,z$ in blue and withdraw them at zero. The center scores
three with three occupied spokes on ten. Use the ten-vertex rule.

Otherwise $0z$ is occupied. Name the other two played neighbors
besides $y,z$ as $p,q$. On a red missing $y,z$ join and withdraw
$y,z$ at zero. Vertex 0 on ten scores two with two occupied spokes,
or three with three if the red was a spoke. Use the ten-vertex rule.

On a red at $y$ missing $z$ join and withdraw two fresh vertices.
On the ten get two blue incidences at 0 and $y$, four at $z$ and
three at the rest. The two tests called `high` cover whether the
red goes to a played neighbor of 0 or a fresh leaf.

On any red at $z$ choose $p$ off this edge and take $zp$. From now
on use $z$ as the center. It scores three with eight free spokes.
Split these until a red edge $f$ misses $z$. Among the seven vertices
outside $0,y,z,p,q$ choose two missing $f$ with the same spoke status
at $z$. Join and withdraw them at sum at most zero. Split all remaining
spokes at $z$ in pairs. On the other nine exactly four edges are
occupied, $0y,0p,0q,f$. Get two blue incidences at $0,y,p$ and
three at the rest. Indeed excluding $f$ and charging all free spokes
as red, the three scores are at most $2,0,0$ with respectively three,
one and one unavailable edges besides $f$. Thus the upper bound at
each is $7-4=3$. At $q$ we get $2+7-6=3$ and at the others
$1+8-6=3$. Use the `nine` tests.

## The third interruption

In $Y_3$ take 07 as in [the smaller game](sevenY.md). On red 16 or
17 take the other. Split all remaining crossings from 6 and 7 and
wait for a move off the splits. We are then in one of the first two
cases below, just as if Alice had played directly on 67 or on the
other twelve after 07.

* On 67 withdraw 67 at zero and take 01, reaching
  [game C](doublecenter.md).
* On a red edge $e$ among the twelve, take 67 and withdraw at minus
  four. Before counting $e$, on twelve the center scores two with
  four occupied spokes to 2 through 5. There is also 12. Scores
  are minus one at 1, zero at 2 and one at each of 3 through 5.
  If $e$ is a spoke use the ceiling on twelve with five occupied
  spokes and reductions at 1 and 2. Otherwise withdraw 1,2
  immediately. Their sum is minus one if $e$ misses both and zero
  if $e$ touches either. The singles are 01 and the mate of $e$
  if it touches 1 or 2. The center now scores three with three
  played spokes. Either $e$ remains on the nine leaves or only the
  surviving endpoint of $e$ can score as high as three externally.
  Use the ten-vertex rule.
* On an immediate $qt$ for $`\{q,w\}=\{6,7\}`$ with $t$ outside
  0,1,6,7, take $1w$. Withdraw $1w$ at minus four with singles
  01 and $2w$. Vertex 0 scores at most three with five played
  spokes. Only $qt$ is played among the leaves and $q$ is reduced,
  so the ceiling on twelve applies.

## The second interruption

Take 01 in $Y_2$, as in [the smaller game](y2.md).
Let the first red be $e$. Write fresh labels up to symmetry.

* If $e$ avoids 0 and 1 take $1w$ with $w$ fresh. Withdraw $1w$
  at minus four with singles $0w,2w$. This leaves three occupied
  spokes and $e$, giving the ceiling on twelve.
* On 13 or 14, say $1z$, take $2z$ and withdraw $1z$ at zero with
  no singles. With the other of 3 and 4 denoted by $t$, this leaves
  the prescribed spoke reply of [the marked twelve](win16.md) in
  order $0,t,2$ followed by fresh vertices.
* On 15 take 34 and withdraw 34 at zero, reaching
  [game A](doublecenter.md).
* On 05 take 16.

After 05/16, if Alice does not take 06 then take it and withdraw
16. The sum is minus five if her move missed both, minus four
otherwise. The singles are 26 if free and the mate of her move if it
joins 1 or 6 to a leaf $z$ outside 2. Vertex 0 scores two with
four occupied spokes, or three with five if her move was a spoke.

With zero or one single all external scores are at most one.
On a spoke the leaves are intact. Otherwise among leaves at most the
latest red is played. Use the ceiling on twelve.

With two singles let $L$ be the one to $z$. Keep both singles as
links, needing one blue. Only $z$ has external score three and the
leaves are intact. On red $L$ take 26, giving the reduction at 2 in
the high-leaf rule. On every other red take $L$, conceding 26 if
necessary. There is now no high leaf. Either a red spoke has taken
the center to three with five occupied spokes and the leaves intact,
or the center scores two with four and there is at most one red
between leaves. Again the ceiling applies.

## The continuation 06/07

On 06 take 07. Until the first red $a$ off 0 answer any further red
spoke with a fresh one. The center stays at three. Let $N$ be the
blue neighbors from 7 onwards including 7, all scoring minus one.
Before $a$ the scores on 1,2,6 are minus three, zero and zero.

* If $a$ misses 1 take $1t$ with $t$ one of 3, 4, 5 off $a$.
  Withdraw $1t$ at minus four with singles $2t,6t$. There are
  $3+2|N|$ occupied spokes, one red edge $a$ on the leaves and
  $|N|$ reduced leaves, as needed.
* If $a=1z$ and all of $N$ is touched, this is 17 with $`N=\{7\}`$.
  Take 34 and withdraw 34 at zero, reaching [game B](doublecenter.md).
* Otherwise choose $w$ in $N$ off $1z$ and take $1w$. Withdraw
  $1w$ at minus five with three links $2w,6w,zw$. At least one
  must be blue. Charge the links as red. If $z$ is another member
  of $N$, no high leaf remains, so simply split two links and
  concede the third. The leaves are intact.

In the last case suppose $z$ is high. There are $h=5+2j$ occupied
spokes and $j$ reduced leaves, all with played spokes, for
$j=|N|-1$. The leaves are intact. Keep the three links. On another
red spoke answer with a free spoke away from $z$ if possible.
If the blue spoke hits $z$ the high leaf disappears and we finish
as above. Otherwise $j$ increases by one, with the same description.
Now consider the first red off the spokes.

On either of $2w,6w$ take $zw$ and concede the last link. This
removes the high leaf. On $zw$ split the other links and use the
current blue move as follows. If $0z$ is free take it. We have
an even number of occupied spokes, center score two and no high
leaf. Otherwise take $zp$ for $p$ in 3,4,5 distinct from $z$.
Count $zp$ as the red edge among leaves. The blue score change
cancels the extra two at $z$ relative to this count and gives a new
reduction at $p$. For $h=5$ this supplies one reduction and for
larger $h$ at least two.

There remains a red $f$ between leaves.
If $h=5$ and $f$ misses 2 and 6, take 26 and withdraw 26. It has
sum minus two before its two links to $w$, which we split together.
Split $zw$ with $zx$ for $x$ fresh off $f$. This lets $w$ gain at
most one, so the sum on $1w$ stays at most minus four.
On ten the holes are the three spokes to 3,4,5 and $f,zx$.
The split gives zero at $z$ and charges one at $x$, so all
scores are bounded by these hole degrees. The maximum degree is
at most three and the fresh $x$ excludes a diamond. Use the
five-hole theorem.

In all other cases take $zw$, eliminating the high leaf.
The two remaining links can both be conceded against the sum
of $1w$. For $h=5$ keep them as separate moves instead. Here $f$
meets 2 or 6. Apply [the two-link bound](mobile.md) with both
link endpoints among the played neighbors of 0. For $h=7$ use
[the seven-spoke bound](hseven.md) with the one reduced leaf.
For larger $h$ there are at least two reductions. This finishes
the two interruptions.

## Checks

In addition to the checks in the cited results, keep assertions
enabled and run
```sh
python3 -B center14.py
work=$(mktemp -d)
c++ -O3 -std=c++17 center14.cpp -o "$work/check"
for test in nine four high
do
    "$work/check" "$test"
done
```

The [enumerator](center14.py) checks 84 moves after 07 in $Y_3$
and 61 inside moves after each of 16 and 17. There are three
arrivals at C, 20 five-spoke cases, 21 with two reductions and
162 second withdrawals. In $Y_2$ it checks 86 first moves and
84 second moves after each of nine moves at 0. It also checks
the continuations through the first edge off 0 after 06/07.
There are nine arrivals each at A and B.

The [degree driver](center14.cpp) uses
[the fixed recursion](tenof12.md#direct-verification) with initial
slack equal to free degree minus twice demand.
In `nine` give labels 1,2,3 to $y,p,q$. The additional edge $f$
has eight listed possibilities, retaining both orders of 1 and 2
for the edges to 3 and to a fresh leaf. In `four` all four spokes
end at vertices 1 through 4, with the path 12,13 or the matching
12,34. In `high` use the same spokes with $y,z$ at 1,2, and
additional edge 13 or 15. All runs must print `verified`.
From fresh caches the numbers of red choices and cache misses were
5,688,164 and 310,227 for `nine`, 153,288,642 and 7,121,827 for
`four`, and 402,530,878 and 17,664,305 for `high`.
