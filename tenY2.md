# Removing two positive leaves in the second interruption

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In $Y_2$ of [the marked reduction](upto21.md), only 02, 03, 04,
12 are unavailable. The scores on 0 through 4 are $3,-1,0,1,1$,
the other seven zero. Bob moves next. Write a slash between red
and blue moves, so an initial unpaired edge below is blue.

**Lemma.** In both lines of the table, Bob can win the signed
comparison by playing 34 at the end of the line.

| Line before blue 34 | Unavailable edges on survivors in new labels | Scores after renaming |
| --- | --- | --- |
| 01 15 | 01 02 12 13 | $2,-1,0,1,0,0,0,0,0,0$ |
| 01 05/16 06/07 17 | 01 02 03 04 05 12 14 15 | $3,-2,0,1,0,0,0,0,0,0$ |

In both cases 3 and 4 score one each and have only their edges to
0 occupied. Taking 34 makes both scores zero. Split both edges
from these vertices to each other common free neighbor. Both
endpoints are covered by the nonpositive pair sum, and all outside
scores get zero from these splits. Renumber the survivors in the
order 0,1,2,5,6,7,8,9,A,B where A and B are the final two labels.
This gives the stated games, both with Alice next. Use
[interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices).

Run `sh check_y2.sh`. The [script](check_y2.sh) regenerates and
checks the two strategies with [separate builds](finish10.cpp) as
in [the previous two finishes](tenY.md#verification). The required
additional blue incidences for a ceiling of three are respectively
$(3,1,2,3,3,3,3,3,3,3)$ and $(2,0,2,3,2,2,3,3,3,3)$. Every
final score is odd. Bob chooses a vertex at which to add three
to the requirement or a pair with a joint increase of five in the
total. Thus one score is at most minus three, and on a chosen pair
the sum is at most minus four, covering a maximum there as well.

| Line ending | Latest round | Bytes | Red choices before commitment | Checked replies after commitment | Single targets | Pairs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 15 | 6 | 23,531,816 | 8,023 | 23,519,139 | 1,345 | 3,072 |
| 17 | 7 | 3,758,406 | 11,540 | 3,739,549 | 2,990 | 3,909 |

The numbers describe one run. Acceptance by the reader with no
excluded moves is the test. The first strategy can also vary with
the search history. A run reusing the search cache of earlier positions
gave a different verified tree of 23,976,308 bytes.
