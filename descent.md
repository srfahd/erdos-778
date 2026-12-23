# Changing the first blue reply and deleting four vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [maximum-degree game](degree.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice starts in red. A tie goes to Bob. Use red degree less
blue degree as the score of each vertex, so Bob wants the final
maximum plus minimum to be nonpositive. Write $I_n$ and $D_n$
for a Bob win on $K_n$ with his first reply required to meet,
respectively miss, the first red edge. Labels in a line such as
01/02 13 denote a legal partial play in red/blue order.

## An incident reply

**Proposition.** Let $n\ge7$. If Bob wins on $K_{n-4}$, then
after 01/02 the only possible winning continuations for Alice
start with 13 or 34 up to symmetry. Thus the second red edge
must avoid both endpoints of 02. If $D_n$ holds then $I_n$
holds as well.

Indeed, write the first blue as 02. A second red touching it
is 03, 12 or 23 up to permuting unused labels. Take 13 in all
three cases. Use the pairs 02,13. Each pair has current sum zero and the only two
free edges among 0123 go between the two pairs. Split them in
red and blue. Split the two free links from either pair to each
other vertex. Thus each pair finishes with sum zero, all other
vertices receive zero from the crossings, and the untouched
$K_{n-4}$ with Alice next suffices. For 13 or 34 as Alice's
second red, interchange her two moves. This gives a legal play
with 02 disjoint from the new first red, so $D_n$ suffices for
these last two cases. Only the colors and free moves matter.

Here and below [interleaving](adaptive.md#1-a-stronger-game)
implements all splits. A red move on a pair of edges is answered
by its mate. If only pairs remain at a blue turn, Bob opens a pair
and renews whenever Alice takes the outstanding mate.

The same restriction holds at **every** order $n\ge7$ at which
Alice wins but does not win at $n-4$, in particular the least
Alice win above three if one exists, by [the small games](adaptive.md).
Against any prescribed 02 in that situation the two red moves
are either disjoint from one another or form a path with center 1.

## Additional restrictions on the third red

Suppose Bob wins on $K_{n-4}$. In the two remaining incident
cases, Bob can take **12**.

* After 01/02 13/12 any third red touching 1 or 2 loses.
* After 01/02 34/12 the same holds for any third red touching
  2 provided $I_{n-4}$ holds.

For the first line the only such moves are 14,23,24 up to
symmetry. The first three rows of the following table give
the blue answer, two pairs to remove and the possible extra
label where earlier crossings are already played. For the
second line 23,24 are equivalent and covered by the fourth row.

| Start | Red | Blue | Pairs | Extra label |
| --- | --- | --- | --- | --- |
| 01/02 13/12 | 14 | 34 | 12,34 | 0 |
| 01/02 13/12 | 23 | 03 | 01,23 | none |
| 01/02 13/12 | 24 | 03 | 01,24 | 3 |
| 01/02 34/12 | 23 | 24 | 23,01 | 4 |

In each row both pairs have sum zero and the extra label, if
present, scores zero. The internal edge of each pair is played,
an even number of free edges join the pairs and each surviving
vertex has zero or two free links to each pair. The same splitting
argument therefore gives a win on the remaining $K_{n-4}$.

The only other case in the second line is 25. Take 36 and
remove 01,25. Both pairs have sum zero and their two remaining
mutual edges can be split. All links from the pairs to the other
vertices are free. The untouched remainder except for 34/36
is covered by $I_{n-4}$. This hypothesis is automatic at the
least Alice win above three, if any. Indeed by the small games
that order exceeds thirteen. At $n-4$ Bob wins and, if he can
do so with the disjoint reply, he can also use the incident
reply by the proposition applied with $n-4$ in place of $n$.

There is an alternative if Bob wants to force use of a new
vertex. Start with 01/02 13/34 or 01/02 34/14. For a third red
within 01234, the only possible exceptions are respectively
03 and 13. Here are all the other answers, using the same
two-pair verification as in the table above.

| Start | Red | Blue | Pairs | Extra label |
| --- | --- | --- | --- | --- |
| 01/02 13/34 | 04 or 12 | 14 | 02,14 | 3 |
| 01/02 13/34 | 14, 23 or 24 | 12 | 12,34 | 0 |
| 01/02 34/14 | 03 | 13 | 02,13 | 4 |
| 01/02 34/14 | 04 | 13 | 02,14 | 3 |
| 01/02 34/14 | 12 | 03 | 01,34 | 2 |
| 01/02 34/14 | 23 | 03 | 03,14 | 2 |
| 01/02 34/14 | 24 | 13 | 14,02 | 3 |

## A disjoint reply

Suppose now that $n\ge8$ and $I_n$ holds. After 01/23, if the second red meets
23, interchange the two reds and use $I_n$. The only remaining
types are 04 and 45. The following sufficient conditions apply
separately, using arbitrary winning continuations in the two rows.

| After 01/23 | Sufficient winning position after 01/02 |
| --- | --- |
| 04 | 13/24 or 13/45 |
| 45 | 34/25 or 34/56 |

In both rows the listed blue answer in the incident position
misses all red vertices. Interchange the two blues and relabel.
The result, with Alice next, is now a winning continuation
of the required disjoint position. For each of the
two specified incident prefixes 01/02 13 and 01/02 34, the
answers listed exhaust the possibilities missing the whole
red support. They either use vertex 2 or miss it, and all
other unused labels are interchangeable. This does not claim
that a winning incident strategy will choose such answers.

There is an additional reduction in the second row. On 45
take **04**. If the third red misses 0145, take **15**.
The pairs 01,45 each have sum zero and the two free edges
between them can be split. Split their two links to every
other vertex separately as before. This leaves precisely the
third red and blue 23 on $K_{n-4}$ with Alice next. Thus it
suffices to know $I_{n-4}$ if this red meets 23 and $D_{n-4}$
if it misses 23. In particular under $D_{n-4}$ Alice cannot
continue with three reds matching each other and all avoiding
blue 23. Under both smaller wins she has to meet 0145.

The same conclusion holds for 04 in the first row. Take
**14**. If the third red misses 014, take **05** with 5 a
fresh label, including freshness with respect to the last red.
The pairs 05,14 have sum zero and two free edges between
them. Split as before to leave only the third red and blue
23 on the smaller board. Thus for **both** possible second
reds avoiding 23, if $I_{n-4}$ and $D_{n-4}$ hold, Bob
can force the third red of any winning continuation to touch
the first or second red.

## Why keeping all the remaining rows nonpositive fails

Here is a limitation on a direct reduction from 01/23 to the
untouched graph on $m=n-4\ge3$ vertices. Suppose Bob requires
at each of those $m$ vertices a final score contribution of
at most zero from its row of four links to 0123. Then Alice
can defeat him, making vertex 0 score at least $n-3$.
In particular Bob cannot guarantee the row bound and victory
together, even if his strategy on the ordinary vertices may
depend on the exterior play.

Alice works through the rows one at a time, starting each
with the link to 0. Bob must reply in that row. Otherwise
she plays the row out and gets at least three reds there,
violating his requirement. She next takes a link to 2 or 3,
whichever remains available, and again Bob must answer in
that same row. Consequently each row splits evenly.

Write $d_i$ for the current scores after these $2m$ rounds.
Let $b,c$ be the counts of second red links at 2 and 3.
Then
```math
 d_0=m+1,\qquad d_0+d_1=2,\qquad
 d_0+d_2=2b,\qquad d_0+d_3=2c,\qquad b+c=m.
```
After interchanging 2 and 3 suppose $b\le c$, so $c\ge2$.
The free internal edges are 02,03,12,13. Take 02.
If Bob takes 03, take 12 and allow him 13. The final pair
sums at 0 are then $2,2b+2,2c-2$, all positive.
Otherwise take 03 and allow him any remaining internal edges.
Even charging 12 and 13 as blue, the pair sums are now
$2,2b+2,2c+2$, again positive. In either case 0 finishes
at least $m+1$ and every remaining vertex outside 0123 has
score at least $-(m-1)$ because its row split. Thus 0 has
positive sum with every other vertex, proving the claim.
