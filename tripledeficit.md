# At least eight unmatched triples in the presence of positive full rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the hypotheses and conclusions of [the four-center theorem](fourinner.md). Let $p,q$ count full rows of initial score two and minus two, respectively. A triple is a row of degree three. Match positive and negative triples with the same support as far as possible.

**Theorem.** Suppose $p\ge q$. At least four triples remain unmatched. If $p>0$, at least eight remain unmatched.

The number remaining is even by the sum of the initial scores on rows. The [matched-triple theorem](matchedmix.md) excludes zero. If $p=q=0$, [the single unmatched pair theorem](oneunmatched.md) excludes two. Assume $p>0$ and exactly $2m$ unmatched triples remain, for $1\le m\le3$. Put $h=p-q$. The unmatched triples have total score $-2h$, so $m+h$ are negative and $m-h$ are positive.

Use the [bound on full rows](fourbound.md). There are only ten possible sorted center vectors at $p>0$, given by the first nonzero pair test there. Use the **original strict test** on the main board with degree-two rows reduced to stubs. In particular, if the minimum is minus two then every retained row must finish at zero. This guarantee for Bob second survives deletion of opposite row pairs with the same support, including pairs of zero rows, as in [the matched-triple proof](matchedmix.md).

Delete every matched pair of triples and all but zero or one neutral full rows according to parity. Replace the unmatched positive triples by singles at their respective columns, since each finishes at least at minus two. Split identical singles in pairs throughout. The number of surviving stubs at a column is determined by the parity of the initial score and of the number of moves there on retained rows.

* If $h=0$, delete all opposite full pairs and test the board with just the $m$ negative triples and the possible neutral row. On each survivor test the same board with one opposite full pair retained instead, possible since $p=q>0$.
* If $h>0$, delete the $q$ opposite full pairs. Omit $h-1$ remaining positive full rows, each together with a different negative triple. Split their moves at the three common columns and leave the fourth move of the full row as a single at its column. The final row scores of the omitted pair sum to $2-1\pm1\ge0$, so no minimum in that pair can support strictness. This leaves one positive full row, $m+1$ negative triples and the possible neutral row.

The [reader](tripledeficit.py) tries every multiset of missing columns for the remaining negative triples. Within tied blocks of center scores put the missing counts in nonincreasing order. Both neutral parities are tested.

| Condition | $m$ | Boards | Additional tests with an opposite full pair |
| --- | ---: | ---: | ---: |
| $h=0$ | 1 | 56 | 20 |
| $h=0$ | 2 | 132 | 48 |
| $h=0$ | 3 | 244 | 92 |
| $h>0$ | 1 | 132 | 0 |
| $h>0$ | 2 | 244 | 0 |
| $h>0$ | 3 | 416 | 0 |

All additional tests and all tests with $h>0$ fail for Bob second. This proves the theorem.

## Checks

The [minimax recursion](tripledeficit.cpp) uses the same rules as [the reader for matched triples](matchedmix.md#alices-strategy-on-the-smaller-boards), allowing absolute scores up to six on the rows.

When some row can no longer finish at zero, record the extremes attained by completed rows outside $[-2,2]$. If a completed row has reached four, only a minimum at most minus six can matter. If it has reached six all row scores can be ignored except the six. As before a dummy completed row of score two records the impossibility of all zero rows if no other marker is needed. Release any unfinished row confined to the interval between the smaller of minus two and the current completed minimum, and the larger of two and the completed maximum. Its moves are singles whose identical pairs can be split and omitted. This preserves the heavy test which is now necessary and sufficient.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 tripledeficit.cpp -o "$work/check"
python3 tripledeficit.py "$work/check"
```
The output gives the six rows above, with `True` for $h=0$. It ends with `1384 10902965` for the distinct tests and cache misses including recomputations.
