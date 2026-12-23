# Two first replies on twelve vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
for [Erdős 778(iii)](https://www.erdosproblems.com/778). The notation
W, D, R and $Y_3$ on twelve is from [the marked reductions](upto21.md).

**Proposition.** Suppose Bob wins W with the following two restrictions.
In W only 01 and 02 have been taken, both in red, and Alice plays next.

* Against another spoke 03, Bob plays a fresh spoke or joins any one
  of 1, 2, 3 to a fresh vertex.
* Against 23, Bob plays one of the diagonals 03 and 12 of the path
  with successive vertices 1, 0, 2, 3.

The choices are up to symmetry. Then Bob wins R and $Y_3$. Thus this
single hypothesis implies the marked and two-leaf games on fourteen
used in [the reduction](upto21.md), and adding D suffices for order
twenty. These are conditional statements. We have no proof of W here.

**Update.** [The proof of L](twelveL.md) now gives R without any hypothesis. The diagonal response below is no longer needed.

## Two special continuations

If a position with Alice next is winning for Bob, he can also win when
we preplay one extra blue edge and still let Alice move next. Keep it
free in the simulation. If the simulated Bob plays a real blue edge
take any spare real blue, again leaving it free in the simulation.
All actual reds are available in the simulation. At the end complete
it hypothetically. Every simulated blue is real blue, and the extra
real blue can only help.

Write L for the twelve with all six edges of the four-clique 0123
unavailable, scores one on 0 through 3 and zero elsewhere, **Bob next**.
After the path response of W preplay the other diagonal in blue.
Now let Alice take 13. The four red edges form a cycle and the two
blue diagonals cover each vertex once. Thus Bob wins L.

For $Y_3$ use the spoke response of W. For a blue spoke arrange that
the reds are 03, 04, 05 and Bob took 06. Preplay 12 in blue and let
Alice take 02. For a blue edge from leaf to fresh vertex arrange
that the reds are 02, 03, 04 and Bob took 12, giving 2 either the
role of an old leaf or the new one as required. Preplay 06 in blue
and let Alice take 05. Both ways give exactly $Y_3$, with scores
$3,-1,0,1,1,1,-1$ at 0 through 6, zero elsewhere, Bob next.

## Reducing R to L

In R the unavailable edges are 01, 02, 13. The scores are $2,0,-1,1$
at 0 through 3 and zero elsewhere, Alice next. Unused labels can be
permuted. Withdraw a pair by splitting its crossings to every common
free neighbor. The two vertices always have identical free neighborhoods
outside their pair. The internal edge is already played except in
the last rule below. Answer every split at once and interpret all
other moves on the remaining edges. The [spare rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
permits these responses to be interleaved.

The following rows leave the [marked ten](joint.md) or one of its
[three verified replies](even14.md#1-three-replies-on-the-marked-ten).
The last column names the vertices in the order of those tests, starting
with the mark. In each row the withdrawn sum is zero.

| Earlier red/blue | Red | Blue | Withdraw | Task and order |
| --- | --- | --- | --- | --- |
| none | 04 | 03 | 13 | spoke 042 |
| none | 12 | 23 | 12 | mark 0 |
| none | 14 | 12 | 02 | near 314 |
| none | 24 | 03 | 13 | near 024 |
| none | 34 | 12 | 02 | spoke 341 |
| none | 45 | 03 | 13 | far 0452 |
| 23/03 | 04 | 12 | 13 | spoke 042 |
| 23/03 | 14 | 12 | 02 | near 314 |
| 23/03 | 24 | 12 | 01 | near 324 |
| 23/03 | 34 | 12 | 01 | spoke 342 |
| 23/03 | 45 | 12 | 01 | far 3452 |
| 03/04 | 12 | 23 | 12 | spoke 034 |

On initial 23 take 03. The only next red missing from the table
is 12. It gives L immediately.

On initial 03 take 04. Now 2 and 4 can be exchanged. Besides the
last row the following possibilities remain.

* On 24 withdraw 2 and 4 at sum zero **before answering**. This gives
  the marked ten after 03/01 and red 13, with mark 0. Bob can use
  the verified spoke continuation.
* On a red avoiding both 2 and 4 take 24. Withdraw this pair at sum
  minus four. The remaining ten have four unavailable edges, the triangle
  013 and the latest red. The scores are at most the degrees in these
  four edges, and their maximum degree is at most three. By the
  [four-hole lemma](paths18.md#four-holes) Bob can obtain three blue
  edges at every vertex, so these ten scores finish at most at
  $9-6=3$. The withdrawn pair contains a score at most minus three,
  since the final scores are odd. Its sum handles any maximum there.
* On 23 or 25 take 34. Use the rule below.

### Waiting on the internal edge

After 23/34 or 25/34 use the pair 1, 4. Its two scores are zero
and minus two. Both have played exactly their edges to 0 and 3.
Split the common crossings and leave 14 free. The other ten have
exactly the position of the marked ten with mark 0 after 03/02 and
red 23 or 25 respectively. They have three unavailable edges, forming
a triangle or a path of length three. Their scores are at most the
degrees in these edges.

Wait until Alice plays outside the crossing splits. If she takes 14,
the pair has sum zero and Bob is next on the ten. He wins by the
verified spoke continuation. If she plays in the ten, Bob takes
14. The pair now has sum minus four and Alice is next on the ten
with four unavailable edges of maximum degree at most three. Use
the same four-hole lemma and parity argument as above. This proves
the proposition.

## Checks

Run `python3 -B twins12.py` with assertions enabled. The [script](twins12.py)
uses [the earlier helpers](upto21.py). It checks both diagonals and
all three types of spoke reply. It tests all 63 first moves of R
and all 61 second moves for each of 03 and 23. Of the 183 resulting
paths, one gives L, one the mark, and 34, 32, 56 give spoke, near,
far respectively. The other paths give 42 immediate four-hole tests,
one withdrawal before answering, and 16 applications of the waiting
rule. For each of these 16 it checks both red 14 up to symmetry and
all 42 possible moves on the ten.
