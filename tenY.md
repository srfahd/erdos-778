# Two ten-vertex finishes for the third interruption

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed comparison in [the reduction for order twenty](upto21.md).
In each of the following games Alice moves next in red. Each red edge
adds one at both ends, each blue edge subtracts one. Bob can force
the maximum plus the minimum to be nonpositive.

| Route | Unavailable edges | Scores in vertex order | Required blue incidences for a ceiling of three |
| --- | --- | --- | --- |
| [07](sevenY.md) | 01 02 03 04 05 12 | 1 −2 0 1 1 1 0 0 0 0 | 1 1 2 3 3 3 3 3 3 3 |
| [16](y3.md) | 01 02 03 04 05 12 14 45 | 3 −1 0 1 −1 0 0 0 0 0 | 2 1 2 3 1 2 3 3 3 3 |

The first line is used after a withdrawal of 67 and blue 01. For the
second start after the blue 16, red 01, blue 07, red 67 sequence in
[the alternative reduction](y3.md). The unavailable edges are 01
through 07 and 12, 16, 67. The scores are $3,-1,0,1,1,1,-1,0$
through 7 and zero elsewhere. **Take 34.** Both scores there become
zero. Both edges to 0 have already been played and the crossings to
every other vertex can be split in pairs. This preserves the sum
zero and all outside scores. Use the order 0,1,2,5,6,7,8,9,A,B on
the survivors, where A and B denote the last two vertices. This gives
the stated second line.

## Verification

Run `sh check_tenY.sh`. In each case the strategy uses the same
[single or joint targets](tenL.md). Every final score is odd,
since the initial score plus free degree is odd. The last column
above is this sum less three, divided by two. Require three additional
incidences at one vertex or five additional incidences in total on
a pair, with no separate requirements on the pair. In the first case
a score at most minus three covers every maximum. In the second the
pair has sum at most minus four, covering either member, with its
smaller score at most minus three to cover every outside maximum.

The [script](check_tenY.sh) compiles [the driver](finish10.cpp) both
as a strategy generator and as a reader. The arguments of the reader
are the strategy file, the latest round for the choice of target,
ten signed scores and the list of unavailable edges. The generator
takes an additional search budget just after the round bound. Only
the reader is needed to validate a strategy. It uses [replayT.cpp](replayT.cpp)
and [replay_joint.cpp](replay_joint.cpp), with the same checks as in
[the four-clique finish](tenL.md) and no excluded red moves.

| Route | Latest round | Bytes | Red choices before commitment | Checked replies after commitment | Single targets | Pairs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 07 | 4 | 1,238,706 | 286 | 1,238,302 | 29 | 81 |
| 16 | 6 | 9,728,852 | 19,651 | 9,695,332 | 5,180 | 8,014 |

These counts describe one run. Each row, together with the linked
reduction, independently suffices for $Y_3$.
