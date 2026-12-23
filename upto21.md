# Marked games at fourteen and fifteen and reductions for orders twenty and twenty-one

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) use the
[signed comparison](win16.md#1-a-marked-game-on-twelve-vertices-suffices).
Alice claims free edges in red and Bob in blue. Add one to the score
at each red endpoint and subtract one at each blue endpoint. Bob needs
the sum of the maximum and minimum final scores to be nonpositive.
All games below have Alice next unless stated otherwise.

Let $m=12$ or $13$. Consider the following three games on $m$ vertices.

* W has two adjacent preplayed red edges.
* D has one preplayed red edge and a bonus of two **off** the edge.
* X has one preplayed red edge and a bonus of two **on** the edge.

**Conditional result.** Bob wins on $K_{m+8}$ if he wins W, D and X
on $m$. In particular no larger auxiliary games are needed as hypotheses.
For $m=12$ there is an alternative to X, described below. This is a
reduction, with no assertion of a win in the hypotheses.

The ordinary marked game P has a bonus of two and no preplayed edges.
The game Q has one preplayed red edge. We use $P_{m-2}$ and $Q_m$,
already available from [the marked ten](joint.md),
[the marked eleven](fifteen.md), [Q12](even14.md) and [Q13](q13.md).

## One round

Use the [one-round opening](oneround.md) in $P_{m+2}$, writing $a$
for the mark. On a first move avoiding it take a fresh spoke and
withdraw its endpoints, giving $Q_m$. On $ab$ take $ac$ with $c$
fresh. On a further spoke $ad$ take $bd$, withdrawing $b,d$. This
gives H01 below. On $bd,de$ take $bc$ and withdraw $a,c$, and on
$cd$ take $ad$ and withdraw $c,d$, giving $Q_m$ throughout. Letters
$d,e$ denote fresh leaves. Each withdrawn sum is zero. Split both edges
to each common free neighbor, answering the first red there with its
mate. The [spare rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
applies throughout.

The remaining move $bc$ gives the triangle with scores two on $a,b$
and zero on $c$, Bob next. Use [the mixed rule](win16.md#3-changing-the-reply-to-bc)
for one round, starting with the blue $cd$. It gives the following
tasks on $m$ with the same labels and two or three extra untouched
vertices compared with that proof.

* Its triangle Z withdraws two zero vertices and gives $P_{m-2}$.
* Its star S and path P both consist of two adjacent red edges and
  one preplayed blue. They follow from W by treating that blue edge
  as free in the simulation. If the simulated Bob plays it, take an
  extra real blue move, keeping the latter free in the simulation.
  Every actual red move remains available. Extra blue edges can only
  decrease final scores.
* H has adjustments $+2,-2$ at $x,y$ and one preplayed red edge $z$.
  The four cases H01, H02, H12, H23 have $z=xy,xa,ya,ab$
  respectively, now writing $a,b$ for other vertices. H01 and H02
  follow from X and H23 from D by deleting the negative adjustment.
  In H12 withdraw $y,a$ at once, giving $P_{m-2}$.

The two-leaf game on $m+2$ used in [the uniform reduction](pad18.md)
has missing edges $cu,cv$, scores one on $u,v$ and zero otherwise.
On $uv$ we get the same triangle with Bob next as above. On a move
missing both leaves take $uv$ and withdraw $u,v$. On $ut$ with $t$
fresh take $uv$ and withdraw $c,v$, allowing exchange of the leaves.
Both give $Q_m$. This proves both required hypotheses on $m+2$,
including the prescribed first spoke reply in P. Apply
[the reduction with W and D](pad18.md#eliminating-m-for-every-order-in-the-theorem)
to finish. By [the alternative 46 table](reply46two.md), outside H23
the only uses of D needed here are the two positions after red 89 and 9A.

## An alternative on twelve

For $m=12$, H23 follows already from X and [the transfer rule](shift12.md)
without D. Indeed consider Alice's next red move $f$. If it is $xy$,
interchange the order of $z,f$ to start from H01 with red $z$ still
to play. In all other cases one of the two conditions of the transfer
rule holds. So W and X suffice for the marked fourteen and the two-leaf
game there.

Here is a different sufficient list. Keep W on twelve. For these two
fourteen-vertex games, one may replace X by just R and $Y_3$ in the
following table of positions on twelve. Together with W and D these
suffice for order twenty. [A direct proof](marked14.md) now gives
both fourteen-vertex games unconditionally. The other two entries are intermediate cases.
The last section before the checks also gives an alternative on ten
to the $Y_3$ hypothesis. All missing edges and
scores are specified, with unlisted scores zero. The turn is important.

| Game | Missing edges | Scores from vertex 0 | Next |
| --- | --- | --- | --- |
| R | 01 02 13 | $2,0,-1,1$ | Alice |
| V | 01 02 03 12 | $3,2,0,-1$ | Bob |
| $Y_2$ | 02 03 04 12 | $3,-1,0,1,1$ | Bob |
| $Y_3$ | 02 03 04 05 06 12 | $3,-1,0,1,1,1,-1$ | Bob |

**Update.** [The proof of L](twelveL.md) gives [R](twins12.md). The [fresh-spoke proof](sevenY.md) and [alternative 16](y3.md) each give $Y_3$. Thus W and D alone on twelve suffice for twenty.

Indeed V is R followed by red 03, using the new order $0,3,1,2$.
Similarly $Y_2$ is the path P of the mixed rule followed by red 04,
in order $0,3,1,2,4$. Since the path is available from W, these two
continuations require no further hypotheses.

To prove sufficiency, in all the H games count the preplayed red edge
and Alice's next move as an unordered pair. The [transfer rule](shift12.md)
covers 2,045 of 2,145 choices. For $xy,ab$ take $xa$ in blue, obtaining
R in the order $x,a,y,b$. For $xy,xa$ and $xa,xb$ the score of $x$ is
four. We next show that these two cases require only V and $Y_2,Y_3$.

## The center of score four

Write $U_k$ for the twelve-vertex analogue of the [high center](high17.md).
The center $x$ scores four, $k$ positive leaves score one and $k$
negative leaves score minus one. The other $11-2k$ leaves are fresh.
Only the spokes from $x$ to positive and negative leaves are occupied.
Bob moves next. This starts at $k=1$ for $xy,xa$.

Use also $U^-_k$ with just $k-2$ negative leaves instead of $k$,
one special leaf $y$ of score minus two with $xy$ **free**, and
$12-2k$ fresh leaves. Bob again moves next. This starts at $k=2$
for $xa,xb$.

In both families take a fresh spoke, giving the center score three.
Only at $U^-_6$ are no fresh spokes left, in which case take $xy$,
making $y$ score minus three. If Alice plays an ordinary fresh spoke
we advance to the next index in the same family. If she takes $xy$
in the second family, we obtain exactly $U_k$ of the first family.
This leaves only red edges $f$ between leaves. Use signs on leaves
from just before $f$, counting the new blue spoke as well.

**A pair of sum minus four.** If two negative leaves untouched by
$f$ exist, join them in blue and withdraw them. Here a negative leaf
means a leaf of score minus one with its spoke played. In $U^-_k$,
if that test fails and $f$ misses $y$, join $y$ to an untouched fresh
leaf instead and withdraw them. Indeed the failed test implies $k\le4$
so $11-2k\ge3$ fresh leaves remained just before $f$.

Each chosen pair has sum minus four, and identical free neighborhoods
outside it, including at the center. Split its crossings as usual,
then split the remaining free spokes in pairs. Their number is even
since an odd number of spokes have already been played and the
withdrawal removes zero or two free spokes. Thus $x$ finishes at three.
On the nine surviving leaves, only $f$ is occupied. Outside those
nine each leaf has contribution at most one, including any initial
adjustment. Three blue incidences at each in the nine give final score
at most $1+8-6=3$. The [fixed check](u9.cpp) below establishes this
with Alice next. One of the two withdrawn scores is at most minus
three since both are odd. This covers any maximum outside the pair,
and the pair sum covers any maximum inside.

**Other moves in $U_k$.** If $f$ joins two negatives, the failed test
implies $k=1$ or $2$. Withdraw both at zero before answering, leaving
$P_{10}$ after one red spoke, or after a red spoke, a blue spoke and
a second red spoke. The latter is a possible red continuation of the
[verified spoke reply](even14.md#1-three-replies-on-the-marked-ten).
In every other case $k=1$ and $f$ joins a negative to either a fresh
or a positive leaf. For a fresh leaf, take its spoke in blue and
withdraw both endpoints of $f$, leaving $P_{10}$ after the verified
spoke reply. For a positive leaf this is V, with the positive leaf
first after $x$, followed by the touched and untouched negatives.

**Other moves in $U^-_k$.** Here $f$ touches $y$. If its other endpoint
is a negative, necessarily $k=2$ or $3$, giving exactly $Y_k$ with
$x,y$ followed by this negative, the positives and any remaining
negative. Otherwise $k=2$. On a positive take $xy$ and withdraw $y$
with that positive. They have sum zero and the remaining task is
$P_{10}$ after the verified spoke reply. On a fresh leaf withdraw the
endpoints of $f$ at sum zero before answering. Again we have $P_{10}$
after the spoke reply and a second red spoke. This proves the reduction.

## Replacing the last center interruption by a position on ten

For $Y_3$ a win on ten also suffices. Require a win on the ten with
only $01,02,03,04$ occupied, scores $2,-1,1,1,1$ on 0 through 4 and
zero elsewhere, Alice next. This is W on ten after one additional red
spoke and a blue spoke. The hypothesis only asks for this continuation.

On the twelve answer $Y_3$ by 01. The center 0 now has score two and
five free spokes. Vertices 1 and 6 have scores minus two and minus one.
Let the next red edge be $f$.

* On 16 take 26. Withdraw 26 at sum minus two. This leaves the stated
  game on ten with positive leaves 3, 4 and 5.
* If $f$ misses 1 and 6 take 16, withdrawing its endpoints. Their sum
  is minus five. Concede 26 against the sum, bringing vertex 2 to at most
  one before counting $f$.
* If $f$ meets 6 but misses 1 take $1t$, with $t$ fresh and off $f$,
  withdrawing $1,t$ at sum minus four. Split $0t$ with $2t$. Each of
  0 and 2 pays at most one.
* If $f=1h$ misses 6 take 16. Withdraw 1 and 6 at sum minus four,
  splitting 26 with $6h$. Here $h$ is one of 3, 4, 5 or a fresh leaf.

In all cases split every unlisted double crossing at the other
endpoint. In the last three cases split the remaining spokes in
pairs, conceding the last if necessary. The center finishes at most
at three. Indeed it has five remaining spokes if neither $f$ nor the
special split used a spoke, four if one did, and both cannot occur.

On the nine leaves in the second and third cases the only possible
missing edge is $f$. All scores are bounded by one before counting
that edge. Use the same fixed check as before, conceding an arbitrary
edge if the nine are fresh. In the fourth case the nine are fresh
but $h$ may have score three, counting $f$, the exceptional split
and its spoke. The other eight leaves still have external scores at
most one. The second fixed check supplies four blue edges at $h$
and three everywhere else. This proves the claimed replacement.

## Checks

Keep assertions enabled and run

```sh
python3 -B upto21.py
work=$(mktemp -d)
c++ -O3 -std=c++17 u9.cpp -o "$work/u9"
"$work/u9"
```

The [transition check](upto21.py) starts at one representative mixed
triangle in each order. The counts for H01, H02, H12, H23, triangle,
path and star respectively are
```math
(12,120,110,495,10,90,90),\qquad (13,143,132,660,11,110,110).
```
It classifies the 2,145 unordered red pairs and tests every continuation
after the chosen spoke at each stage of the two families separately.
It finds two moves to V in $U_1$, one to $Y_2$ in $U^-_2$ and two to
$Y_3$ in $U^-_3$. The alternative hypotheses themselves are not checked.

The [driver](u9.cpp) uses [direct verification](tenof12.md#direct-verification)
on nine vertices, with slack equal to the free degree less twice the
required blue degree. It starts with 12 red, so 35 moves remain, in
the first case and with all 36 moves free in the second. Both lines
must say `verified`. The cumulative counts of checked red choices and
cache misses were 8,672,243 and 469,187 after the first, then
16,828,709 and 901,877 after the second.
