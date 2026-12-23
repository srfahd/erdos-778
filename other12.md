# The star and path on twelve

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
for [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider
the two positions on twelve vertices from
[the mixed rule](win16.md#3-changing-the-reply-to-bc), with Alice next.

| Game | Unavailable edges | Scores on 0, 1, 2, 3 |
| --- | --- | --- |
| S | 01 02 03 | $1,1,-1,1$ |
| P | 01 02 13 | $2,0,1,-1$ |

All other scores start at zero. Here P is the path, distinct from
the marked games with numerical subscripts.

**Proposition.** Bob wins S. For P only red 04 up to symmetry
is needed. This is $Y_2$ in [the marked reduction](upto21.md) in
the order 0, 3, 1, 2, 4. In particular S and the indicated lines
of P do not require W.

[The second interruption](y2.md) now supplies this last case.

## Waiting at two negative vertices

Write $f$ for the red move. Use this rule in S when $f$ misses 0
and 2, and in P when it misses 0 and 3. Let $w$ be fresh. Take
$0w$ in S and $1w$ in P. In each case $w$ and the original
negative vertex have identical free neighborhoods outside their
pair. Their sum is minus two and their internal edge is free.

Split their two crossings to every common free neighbor. Wait
until Alice plays outside the splits. The current position on
the other ten is the [marked ten](joint.md) after the following
moves, red before blue.

| Game | Mark | Red/blue | Next red |
| --- | --- | --- | --- |
| S | 1 | $f$/01 | 03 |
| P | 0 | 02/01 | $f$ |

The first response is one of the
[verified replies](even14.md#1-three-replies-on-the-marked-ten).
In S it is the spoke if 1 lies on $f$, and far otherwise.
In P it is the spoke. If Alice takes the internal edge of the
pair its sum is now zero. Bob is next on the ten, so the verified
reply suffices.

If instead she plays on the ten, Bob takes the internal edge.
The pair now sums to minus four. The three holes on the ten
before her move were 01, 03, $f$ in S and 01, 02, $f$ in P.
They had maximum degree two since $f$ missed 0. Every score
was at most the degree in the holes. Thus we now have four
holes of maximum degree at most three, still with scores bounded
by the hole degrees. Alice is next. The
[four-hole lemma](paths18.md#four-holes) gives three blue edges
at every vertex, so the scores finish at most at $9-6=3$. The
two odd scores of the pair include one at most minus three, and
its sum covers a maximum there.

## Immediate withdrawals

In the following rows take the indicated blue edge and withdraw
the pair by splitting its crossings as before. Its internal edge
is already played, its sum is zero and its free neighborhoods
outside the pair agree. The last column gives the marked ten
or one of its verified replies with the labels in the order
of that test. Permute fresh vertices throughout. In S exchange
1 and 3 when necessary.

| Game | Red | Blue | Withdraw | Task and order |
| --- | --- | --- | --- | --- |
| S | 04 | 13 | 13 | spoke 042 |
| S | 12 | 23 | 02 | mark 1 |
| S | 24 | 04 | 24 | near 103 |
| P | 03 | 04 | 13 | spoke 024 |
| P | 23 | 03 | 03 | mark 2 |
| P | 34 | 14 | 34 | spoke 021 |

This exhausts the remaining moves except P with red 04 as claimed.

Run `python3 -B other12.py` with assertions enabled for the
[enumeration](other12.py), using [the earlier helpers](upto21.py).
Both games have 63 first moves, of which 45 use the waiting rule.
For each it checks the internal move and all 42 alternatives.
The immediate withdrawals occur 18 times for S and ten for P.
The remaining eight cases of P all give $Y_2$.
