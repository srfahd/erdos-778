# A reduced attack in groups of eight

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use complete groups of eight with current sum zero and the requirement of
nonpositive final sum against every continuation. Assume Alice to play.
She can use any wholly unplayed block of crossings between two such
groups, in isolation. Indeed each blue reply must be in that block
since otherwise some group would have positive sum on the ensuing Alice
turn. At that point Alice could preserve the positive sum by always taking
the edge of greatest incidence with that group.

Measure current scores in units of two and suppose they are integral,
as holds after complete blocks if they started at zero. In each group
choose a vertex of greatest score $p$. Label the other seven in increasing
order of score $d_1,\ldots,d_7$. Put $m_i=p+d_i$. Say the group is safe
if the three smallest margins dominate either $(0,2,2)$ or $(1,1,2)$
coordinatewise.

**Crossing lemma.** If the two groups are safe and $m_4\ge 5$ in each,
Alice can keep them safe. Neither maximum decreases. Their sum grows
by at least one.

In each group retain the leader and the three smallest other vertices.
Pair the remaining four as $d_4,d_7$ and $d_5,d_6$ using the initial
rank labels.
Split the edges from any retained vertex to the four omitted on the other
side in two pairs. For the eight pairs of moves between retained and omitted vertices on
each side, the two omitted partners on a common retained vertex must
follow the pairing of omitted vertices given above. The two omitted pairs on each side give a two-by-two array of blocks
of size two by two. In the two diagonal blocks split moves in each row.
In the two off-diagonal blocks split moves in each column.
This gives every omitted vertex at least one red edge. Every split gives net change zero at
each retained vertex. Play first on the remaining four-by-four board
and answer each blue interruption in a pair by its mate. If that board
finishes first the remaining pairs can be split even with Alice next,
by the ordinary spare move rule.

Fix a dominated profile in each group. On the four-by-four board use
[fouractive.cpp](fouractive.cpp). With $d$ red edges at a vertex its
score changes by $d-2$. The check asks that neither original leader
decreases, their sum increases by at least one and the three new margins
at each original leader are safe after sorting. These tests are monotone
in the three input margins. Every omitted score can fall by at most
three, so every omitted margin stays at least two. This gives the
required conclusion if the original leaders remain maximal. Otherwise
using a new leader only increases the common term in all margins. The
original leader itself is safe as a nonleader if its margin is at least
two. This holds since the original maximum was already positive by the
sum zero and the initial margins, and the new maximum strictly exceeds
it.

The check needs only three profile combinations by symmetry. It runs
exact minimax, trying every blue choice and requiring some red choice.
The ternary key records both colors of every edge, and the table is
cleared between cases. Run
```sh
c++ -O3 -std=c++17 fouractive.cpp -o /tmp/fouractive
/tmp/fouractive
```
The three runs visit 93,131, 66,675, and 66,297 nonterminal states.

## Initial leaders

A preliminary elimination tournament can produce arbitrarily large
safe leaders from zero scores. Choose one potential leader per group.
When two compete, Alice opens at both leaders. At least one of them
is missed by the reply. Keep its group and call this the winning
leader. The reply used a nonleader in that group. Alice takes a
second link at the winner. The winner and the affected nonleader
have six and seven remaining links respectively. Pair all remaining
links within their rows as well as the other six rows, leaving a
single at the affected nonleader. Bob is next. Alice answers any
opening of a pair by its mate. On the single she starts the
remaining pairs and can split them all. Thus the winner gains one
and a nonleader loses one, with all other scores in that group
unchanged.

From $2^t$ groups obtain one winner after $t$ rounds of this
tournament. Its score is $t$ and all seven nonleaders are
nonpositive with sum $-t$. The second smallest is at least $-t/2$,
so for $t\ge4$ the winner is safe.
Winners from distinct tournaments have all their crossings available.

## Preserving the fourth margin

Fix the two pairs of omitted vertices in each group at
the beginning of each crossing. The sum of each such pair is unchanged at the end of
this crossing, as each gets exactly two reds in every two-by-two block
and one red per retained opponent. The sum on the four retained vertices is constant
as well. All these assertions apply at completion of the block.

For a group define
```math
 L=m_1+m_2+m_3,\qquad W=d_4+d_7+L/2 .
```
By zero sum,
```math
 \sum_{i=5}^7(p-d_i)=L+m_4 .
```
In particular $p-d_7\le(L+m_4)/3$. Using $W=m_4-(p-d_7)+L/2$
and $0\le L\le3m_4$ gives
```math
               2m_4/3+L/6\le W\le 5m_4/2.
```
Maintain $p\ge9$, safety and $W\ge6$. These hold after the tournament
with $t=9$, since the fourth smallest margin is at least $3t/4$ and $L\ge 2t$.

The crossing lemma applies directly if $m_4\ge5$ on both sides.
On either side with $m_4\le4$, choose the input profile of that side
as follows. Put $A=d_4+d_7=W-L/2$, $B=d_5+d_6=2p-L-A$.
Since $L\le12$ and $A\le m_4\le4$, we have $B\ge2$.
Each omitted pair of sum at least two will have both final margins
at least two relative to the true final maximum, since its sum stays
fixed. Hence any dominated profile works when $A\ge2$.

For $A\le1$, we have $L\ge10$ and thus $m_4=4$ and
$(m_1,m_2,m_3)$ dominates either $(2,4,4)$ or $(3,3,4)$.
Use $(0,2,2)$ in the former case and $(1,1,2)$ in the latter.
Each of the three active margins ends at least two higher than in
the test, so at least two. The omitted vertex of original rank four
loses at most three, giving final margin at least one.
The old seventh has margin at least $p+(A-d_4)\ge 2p-4$ at the start
since $A=W-L/2\ge0$, so at least two at the end.
The former leader if replaced is also safe. This proves safety and
the height bound after the crossing in all cases.

Use primes for quantities in sorted order after the crossing.
Suppose $W'<6$. In every group, $d_7\ge(d_6+d_7)/2$ gives
```math
 W\ge p-(d_5-d_4)/2
```
by the zero-sum identity. Consequently
$d'_5-d'_4\ge 2p'-2W'>6$. Each vertex has changed by at most
three in absolute value, since every omitted vertex has a split pair
in its row or column and retained scores change by at most two.
The four lowest vertices must therefore be the same before and after.
Write $t$ for the gain
of the original leader and $\delta=p'-p\ge t\ge0$. At the end let
$D_i$ denote the score of the vertex originally at rank $i$.
Put $u=d'_4-D_4\ge0$. Either this vertex is still the fourth, or the
former lower active triple replaces its largest new score by $D_4$ to
give the three new smallest. Since the retained four kept their sum,
```math
                  L'=L+3\delta-t-u .
```
Also $d'_7\ge D_7-(\delta-t)$. Indeed only if that vertex is the new
unique leader need we check this, and then the original leader contributes
$p+t$ to the upper three other vertices. Using $D_4+D_7=d_4+d_7$ gives
```math
 W'-W\ge u-(\delta-t)+(3\delta-t-u)/2=(u+\delta+t)/2\ge0.
```
This contradicts $W\ge6> W'$ and proves preservation independently at the two ends.

With $h$ winners of disjoint such tournaments, play every crossing
between winners. The largest final score in ordinary units is at least
$18+h-1$, by summing the gains over $\binom h2$ crossings and taking
the average. With this greatest score denoted by $H$, the three
smallest scores in each winning group have margins over $-H$ at least
$(0,4,4)$ or $(2,2,4)$, respectively. All vertices in the other groups
have lost at most $8\cdot9$ from the tournaments alone. The tournament
only exposed links from any eventual winner to those groups it faced.

Each winning group played precisely 9 whole crossing blocks in its
tournament. Thus its remaining rectangle to the other vertices is missing
exactly 72 complete columns, possibly different columns for different
groups. Its width has the same parity as the original width. A weighted
loss bound proportional to the sum of positive column weights on each
remaining rectangle still holds with the larger sum over all columns,
using zero additional score in missing columns.
