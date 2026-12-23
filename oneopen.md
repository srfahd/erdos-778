# A single open negative row with two centers left

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after the last ordinary spoke](lastfight.md).
The exterior scores at $v,p,q$ are $3,-1-T,-1+T$ with $T\ge0$.
There is one open negative row and $a\le3$ open positive rows.
Every open row has just its two moves to $p,q$ left. Every
completed row contributes at most one. Let $j$ indicate that
$pv,qv$ are free as opposed to split, so $j\equiv a+1+T\bmod2$.
Bob moves next.

**Lemma.** If the unfinished core is a two-center board from
[the classification](linked.md), Bob wins.

Denote its centers by $A,B$. In the core the score at every
other vertex is zero. Splitting the two edges of every column,
one at each center, would keep every other core score zero
and the sum at the centers minus two. This strategy works
second on the core and gives a strict outcome as these two
scores are even.

If the number of open positive centers is less than $1+T$,
apply [the selected-row test](criticalrows.md) protecting
just those centers. In a heavy outcome the maximum and the
minimum are both at centers, as needed there. If all open
positives are protected and their count is still less than $1+T$, the [ordinary test](lastfight.md)
suffices. Otherwise we may assume that $A$ is an open positive
center, and that either $T=0$ or $T=1$ with $B$ also open
positive.

## Finitely many moves

Keep all open rows, both centers and the optional pair
$pv,qv$. Keep every column of the core whose noncenter has
an open row. Of the remaining columns keep one if their
count is odd and none otherwise. Group the unused columns
in pairs and within each pair split the two edges at $A$
and the two at $B$. Each omitted vertex has final score at
most three, and these pairs make no change to the scores of
either center. The parity of the number of columns is
unchanged, so it still specifies the possible center scores.

Raise every completed exterior contribution to one. Include
a fixed score of three in the reduced game. A nonpositive
sum of extremes there suffices even after restoring the
omitted columns. Play first in the reduced game and answer
any interruption in a reserved pair with its mate. If only
pairs remain open one and renew on a capture. All pairs
split.

Run `python3 -B oneopen.py` with assertions enabled in the
repository. The [verifier](oneopen.py) uses the [ordinary
alternating recursion](lightcore.py). The centers have labels
3 and 4. For each value of $a,T$ just listed the checker
tries all subsets of the open noncenters as columns and
both parities of the number already completed. In the case
of an even total number of columns try both orientations
of the center scores, even if no column is retained.

| Row at $B$ | Tests | Failures |
| --- | ---: | ---: |
| Open positive | 36 | 0 |
| Open negative | 21 | 0 |
| Completed | 42 | 1 |

## The last case

In the sole failure $a=2$, $T=0$, $j=1$ and the core
scores of $A,B$ are respectively zero and minus two.
The row at $B$ is complete. There are an even number of
columns, all with completed rows. Write $N$ for the open
negative row.

Play blue $pv$. If Alice plays $pN$, take $qv$. Now
**split each core column individually** and split each
positive row between $p,q$. Concede $qN$. This is an odd
number of remaining moves with Alice next, so the pairs
and concession can be implemented by the [extra move
rule](adaptive.md#1-a-stronger-game). Then $v$ scores one
and $p,q$ have sum at most minus two. The centers have sum
at most zero. Since their final scores are odd one of
them is at most minus one. This covers $v$ and every other
core vertex, which also scores at most one.

On any other reply return to the reduction with a fixed
score of three. If the reply is on the core keep the
column just played and one other, which exists by parity,
then pair off all the rest. If the reply is exterior keep
no columns. The checker verifies the six other exterior
replies and the four moves on the two retained columns.
All ten positions pass.
