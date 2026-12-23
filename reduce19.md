# One position on eleven suffices for nineteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) use the [signed game](win18.md#1-scores). Bob needs the maximum score plus the minimum score to be nonpositive, with red edges contributing one and blue edges minus one at each endpoint.

**Conditional theorem.** A winning strategy for Bob in the following position implies a winning strategy on $K_{19}$. Use eleven vertices 0 through A. The unavailable edges are 01 through 06 and 12. The initial scores are
```text
2 2 2 -1 -1 -1 -1 0 0 0 0
```
Now add the red edge **13**, including its score at both endpoints. Bob moves next. The hypothesis permits arbitrary subsequent play.

**The hypothesis is now proved.** See [the full strategy](win19.md) including [29](red29.md) and [78](first78.md). For [13](split19.md) use the withdrawal of 9 and A where possible. The [17 case](stage215.md) is settled. The third position in the original reduction, with 9A in red, is [settled](line46.md).

## Why this position suffices for the auxiliary games

Use [the second star stage](lowstar.md). Of 48 red moves, 22 give the verified game on nine, and four take the game to [the completed third stage](cross378.md). The other 22 are the hypothesis, [the verified 17 case](stage215.md) and [the verified 9A case](line46.md) with multiplicities eight, eight and six, since one can independently exchange 1 with 2 and permute the two groups 3 through 6 and 7 through A.

Under the hypothesis both stages are therefore won. This handles both positive interruptions in [the high-center reduction](high17.md) by answering with a fresh blue spoke. In particular Bob wins $U_1$. Apply [the one-round reduction](oneround.md). It gives the following games, each with Alice next.

* P13 has a bonus of two at one vertex.
* Q15 has one preplayed red edge.
* M17 has both a bonus of two and a preplayed blue edge, which may meet the bonus.
* N15 is the pending case inside that M17 proof. An untouched clique has scores one and minus one at two vertices and zero elsewhere. Each of the two vertices has a link to the same withdrawn part. Their net contribution there must be nonpositive. Use [the pending strategy](q13.md#3-m15) with two extra fresh vertices.

P11, Q13 and the ordinary fifteen are [already proved](win17.md). The [linked reductions](linked19.md) also use the known Q11.

## The opening

Start 01/02. A fresh vertex has score zero and no occupied edge. Permute fresh vertices as necessary and use the [incident opening](q13.md#4-two-openings-on-seventeen) with two more fresh vertices. The second red moves of types 03, 12, 23 and 34 give M17 or Q15. These account for $16+1+16+120=153$ choices. On the other sixteen take 13/14 after relabeling.

In the following table the counts of direct exits refer to the games above. The other column gives the number of moves continuing with each indicated response. Counts are for a single representative of each history.

| Last round | Direct exits | Other choices |
| --- | ---: | --- |
| 13/14 | 152 | 14 to 15/35, one to 03/23 |
| 15/35 and withdrawal of 35 | 133 | None |
| 03/23 | 151 | 14 to 15/45 |
| 15/45 | 124 | 13 each to 26/12, 46/12 and 16/12 |
| 16/12 | 159 | Two to 06/56 |
| 06/56 | 145 | One each to 35/05 and 36/05, twelve to 07/05 |
| 35/05 | 157 | None |
| 36/05 | 157 | None |
| 07/05 | 91 | Eleven to 78/24, 55 to 89/24 |

Use [the early withdrawals](close17.md) for the first three rows and [the later withdrawal rule](after15.md#additional-withdrawal-rules) for the rest. The two choices after 16/12 are interchanged by swapping 0 and 3. Use the [next three rounds](after16.md#three-more-rounds) with both changes in the last row made **before** any withdrawal. The four endings outside the table are now available independently of the hypothesis.

* On 26/12 use [the linked reductions](linked19.md).
* On 46/12 use the same source, table alt. The twelve choices of type 67 receive [the new answer 24](answer67.md).
* On 78/24 and 89/24 use [two pending edges](diamond19.md) and [the four-hole argument](holes19.md), respectively.

This proves the implication.

## Checks

Run the following local checks in addition to the verifications in the cited results.
```sh
python3 -B reduce19.py
python3 -B linked19.py
python3 -B answer67.py
python3 -B diamond19.py
python3 -B oneround.py
```
For 17 run `sh check19.sh stage215`. For 9A, including two transfers from 17, run [the original calculation](leaves256.md#verification) and [the new endings](line46.md#verification).

The [reader](reduce19.py) verifies the nine table rows directly on the larger boards. Use its lists T0, T1, T2, T3 and T5 in order, followed by the four imported tables with the two replacements shown in the last row. Each entry specifies red, blue and then any withdrawals. At every terminal two untouched vertices outside the displayed labels can be set aside for the smaller checker. All crossings to these vertices split during each withdrawal, preserving both scores and every withdrawn sum. Return the two vertices to the surviving clique, increasing the terminal order by two.
