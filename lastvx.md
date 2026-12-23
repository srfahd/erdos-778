# Changing to case II after some early splits

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [last ordinary spoke theorem](lastv.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Suppose Bob has already used some of the first-player core strategy. The core is still in progress at an Alice turn. All exterior scores and available edges are those of case II, with the following changes.

1. At $y$ both remaining edges have already split. The same is allowed at $x$. The two edges $pv,qv$ may also have split.
2. Any number of ordinary rows except at least two may have split their edges to $p,q$. Call these rows split. No ordinary spoke has been taken.

**Extension.** Bob still wins unless Alice takes the last free ordinary spoke while the core has a free edge.

This covers a change from III on red $vy$ and blue $qy$ after early splits at $p,q$. Indeed $y$ has one red spoke and the split given by red $py$ and blue $qy$.

## Choice of the next spoke

Follow [the same rules](lastv.md#before-the-core-fills), with the following refinements. If Alice takes the spoke in a split row, this row is now full. In taking his reply to any ordinary spoke, Bob chooses a fresh row whenever possible, otherwise a split row. A blue spoke at a split row just closes it at minus one. The immediate win is unchanged, as the remaining free ordinary spokes are still odd in number before the winning response. Every ordinary row has either the split at $p,q$ or a blue spoke in that argument.

Write $a,b$ for the open positive and negative counts. Initially $a\le1$ and $b=0$. Each round at the spokes while there are at least two fresh rows creates an open negative, and no open negative is closed before the immediate win. With fewer fresh rows, $a-b$ can increase by one only when Alice takes the spoke of the very last fresh row. Thus $a\le b+2$. If still $b=0$, all initially fresh rows are still fresh.

## Retaining a lone spoke

The heavy case is unchanged. For the light case again increase all core scores to zero before counting exterior edges. The number of fresh and split rows combined is odd. Pair off split rows, splitting their two spokes. Each such pair has opposite final scores and makes no further change to $v$.

If the number of split rows is even the [eight original groups](lastv.md#retaining-at-most-five-rows) apply. In particular with $b=0$ there are at least three fresh rows since there are at least two and their count is now odd.

If that number is odd, retain one split row with score zero and only its spoke free. Use the same groups but with **one fewer fresh row** retained. This requires two fresh rows if $b=0$ and none otherwise. The removal of open rows and the proof for $|t|$ large are unchanged. Any full row scores at most one.

Run `python3 -B lastvx.py` with assertions enabled to reproduce the additional 152 games using [the same recursion](lastv.py). This uses the same labels with a final ordinary vertex and its lone edge at 0. The number of visits for each triple, summed over its nineteen choices of $j,t$, is as follows.

| Fresh | Positive | Negative | Positions |
| ---: | ---: | ---: | ---: |
| 2 | 0 | 0 | 5,940 |
| 2 | 1 | 0 | 33,890 |
| 2 | 2 | 0 | 272,254 |
| 0 | 0 | 1 | 401 |
| 0 | 1 | 1 | 1,668 |
| 0 | 2 | 1 | 6,911 |
| 0 | 3 | 1 | 37,711 |
| 0 | 0 | 2 | 1,544 |

All comparisons are nonpositive under the verified strategy.
