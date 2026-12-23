# Two positions on fourteen suffice for the marked sixteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
for [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice takes red edges and Bob blue, adding one or subtracting one
respectively at both endpoints. Bob needs maximum plus minimum at
most zero. In a marked game $P_n$ a designated vertex has a bonus
of two. In $Q_n$ one red edge has been played. In both Alice plays
next.

**Theorem.** Suppose Bob wins these two games on fourteen vertices.
Bob moves next. The scores are listed starting at 0, with all further
scores zero.

| Game | Unavailable edges | Scores |
| --- | --- | --- |
| $Y_2$ | 02 03 04 12 | $3,-1,0,1,1$ |
| $Y_3$ | 02 03 04 05 06 12 | $3,-1,0,1,1,1,-1$ |

Then Bob wins $P_{16}$ and hence the ordinary game on twenty by
[the four-vertex transfer](adaptive.md#2-two-and-four-extra-vertices).
Here the names $Y_k$ refer to the displayed games with **fourteen**
vertices, two more than in [the earlier reduction](upto21.md).

## Bounds on twelve

When withdrawing a pair split the two crossings to each common free
neighbor. In this proof the free neighborhoods outside the pair always
agree. A nonpositive sum covers a maximum there. A sum of at most
minus four gives a score at most minus three, since final scores are
odd. In this latter case it suffices to obtain a **bound of three**
on the other vertices, allowing further disjoint pairs of nonpositive
sum. All bounds below start with Alice next on twelve.

**Four holes.** Count four occupied edges as red. Require maximum
degree at most three in the holes. Use [the four-hole corollary](diamond12.md#four-and-three-red-edges)
to obtain the bound.

In particular two red edges with an extra mark at $x$ incident to at
most one of them suffice. Split two spokes from $x$ to fresh leaves.
Charge these leaves one each. The four holes now include the split
spokes and have maximum degree at most three. The mark is covered by the
two new holes at $x$.

**One center and one red edge off it.** Suppose 0 has score three
and an odd number $h$ of occupied spokes. The only other occupied
edge is a red edge $f$ among the eleven leaves. At each leaf count
any free spoke as red and exclude $f$ in computing its external
score. Suppose every external score is at most one. Call a leaf
reduced if this score is at most minus one. The bound holds if

* $h=1$,
* $h=3$, or
* there are at least two reduced leaves.

The first two cases follow from the preceding rules. In the third,
choose two reduced leaves to keep. Split the free spokes until a
further red edge $g$ between leaves. The external bounds persist
in both orientations. From the leaves off $f,g$ and outside the two
chosen leaves, select two whose spokes are either both occupied or
both free. This is possible since at least five leaves are available.
Take their common edge in blue and withdraw them at sum at most zero.
Split the remaining spokes in pairs, keeping 0 at three. The nine
remaining leaves have only $f,g$ occupied. By the
[nine-vertex tests](holes19.md#removing-a-pair-and-completing-the-spokes)
Bob can get three blue incidences everywhere except two at each
chosen leaf. Indeed for disjoint edges one reduction suffices and
for adjacent edges one on the path or two outside suffice. This gives
the bound since $1+8-6=3$ and $-1+8-4=3$.

## Games used on fourteen

We often **wait** on a pair with free internal edge and sum minus
two. Split all its crossings, waiting for the first move elsewhere.
On its internal edge withdraw at zero before answering. On a move
among the other twelve take the internal edge, withdraw at minus four
and use the bound of three on the twelve.

For the marked twelve use [the order-sixteen proof](win16.md),
including its prescribed answer to a spoke. Two more possible first
replies there are useful. If red misses the mark, a blue spoke to
a fresh leaf allows immediate withdrawal of its endpoints, giving
$Q_{10}$. A blue spoke to an endpoint of that red gives the
[two-leaf game](even14.md#2-two-leaves-on-twelve) exactly. Thus
all three types of replies used in [the star and path](other12.md)
are available two orders higher.

Use the [one-round opening](upto21.md#one-round) with $m=14$.
It requires $Q_{14}$, [already proved](even14.md), and for the
mixed triangle the following games.

* The triangle Z withdraws to $P_{12}$. For S and the path use
  [the same replies](other12.md) with two extra fresh vertices,
  including the waiting rule above. When four holes remain after
  waiting they have maximum degree at most three and the scores are
  bounded by the hole degrees. This covers all except $Y_2$.
* For H take a positive mark at $x$, a subtraction of two at $y$
  and two red edges in either order. Bob moves next. The cases
  below also cover H01 after the second red spoke in the opening.

If one red edge is $ya$ with $a$ outside $x,y$, withdraw $ya$
as soon as this red is counted. Its sum is zero. Treat the second
edge as the next real red, using a crossing split or $P_{12}$.
If both reds miss $y$ and at most one meets $x$, join $y$ to a
fresh leaf and withdraw at minus four. Use the two-red bound with
a mark on twelve.

For $xy$ and a disjoint red $f$ take $xz$ with $z$ fresh. Wait on
$y,z$. If Alice takes $yz$, we have $P_{12}$ after red $f$, Bob
next. If she takes another edge $g$ on the twelve, $x$ meets at most
one of $f,g$, so the two-red bound again applies.

## The two high-center families

There remain $xy,xa$ and $xa,xb$ for distinct ordinary leaves
$a,b$. Use the [center of score four](upto21.md#the-center-of-score-four)
on fourteen with the same replies. We give the details to check the
larger orders and bounds.

The first family $U_k$ has $k$ positive and $k$ negative leaves at
one and minus one respectively. The second $U^-_k$ has $k$ positives,
$k-2$ negatives and $y$ at minus two. The center $x$ scores four
and only its spokes to positive and negative leaves are played.
Others are fresh. We start at $U_1$ and $U^-_2$ respectively.

Take a fresh blue spoke, except at $U^-_7$ where only $xy$ remains
at the center and Bob takes it. After an ordinary red spoke increase
$k$ by one. A red $xy$ in the second family gives $U_k$. This
leaves a red edge $f$ between leaves. Use signs just before $f$.

* If two negative leaves off $f$ exist, join them in blue and
  withdraw at minus four. Otherwise in the second family if $y$
  misses $f$ join it to a fresh leaf off $f$ and withdraw at minus
  four. Here $k\le4$, so there are at least $13-2k\ge5$ fresh
  leaves before $f$. In both cases use the one-center bound.
  On the remaining twelve the center scores three. For $U_k$ and
  for withdrawal of $y$ there are $2k-1$ played spokes and at least
  $k-1$ reduced leaves. In $U^-_k$ with two negatives removed there
  are $2k-3$ played spokes and at least $k-2$ reductions, counting
  $y$. At $k=7$ in this family the blue $xy$ instead leaves eleven
  played spokes and four reduced leaves.
* In the second family $f$ now touches $y$. A negative other endpoint
  gives $Y_2$ or $Y_3$. Otherwise $k=2$. On a positive take $xy$
  and withdraw the endpoints of $f$ at zero. On a fresh leaf withdraw
  the endpoints of $f$ at zero before answering. We have $P_{12}$
  after one spoke round or after that round and another red spoke.
* In the first family if $f$ joins negatives then $k=1$ or 2.
  Withdraw its endpoints at zero before answering. This gives
  $P_{12}$ after one red spoke, or after a spoke round and another
  red spoke. Otherwise $k=1$ and one endpoint is negative. If the
  other is fresh take its spoke in blue and withdraw the endpoints
  of $f$ at zero, giving $P_{12}$ after one spoke round.

Finally $f$ may join the positive and a negative in $U_1$. Label
the center 0, the positive 1 and the touched and untouched negatives
2 and 3. This gives scores $3,2,0,-1$ and holes 01, 02, 03, 12.
Take 04 with 4 fresh. Wait on 3, 4. If Alice takes 34, the twelve
have only 01, 02, 12 unavailable, scores $2,2,0$ on these vertices
and Bob next. This is the mixed triangle of $P_{12}$ after 01/02
and red 12. Otherwise there are four holes on the twelve, the
triangle and the latest red. These have maximum degree at most three.
This proves the theorem.

## Checks

Use the checks of the cited results and run
`python3 -B mark16.py` with assertions enabled. The
[enumerator](mark16.py) checks the mixed triangle, all 88 moves
in each star and path, all 4,095 unordered red pairs in H and
all continuations after the blue spoke in each family. It checks
the score and hole hypotheses, including every move on the twelve
in the waiting rules. Each star and path has 66 waits. The path
has ten instances of $Y_2$. In H the two high-center families
occur 12 and 66 times respectively. Among leaf moves in the first
family the final triangle rule applies twice, and in the second
family the two outstanding games occur once and twice respectively.
