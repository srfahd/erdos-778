# The 47 branch after a fresh neighbor

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

From [the 17 reduction](fresh17.md), Bob wins after
```text
13/9A 17/14 47/15
```
allowing prior splits of rows 0 and 1 on 9 and A.

The [reader](late47.cpp) uses the [table and split-code conventions](pair17.md). The first twelve stages omit prior splits and use ordinary withdrawals of 9 and A. The last two stages specify the pair and include the actual prior splits. Apply the following instructions only on the red moves in the third string at each stage. The first string gives the history after the displayed opening.

On 27 take 25, which by exchanging the order of the red moves 27 and 47 reaches [the 27 branch](late27.md) after 47/25. Otherwise take 57/07 and use these stages, omitting 57/07 in the history column. Split a listed row 1 in the second line or row 2 in the last line.

| History | Replies |
| --- | --- |
| Empty | 16/18 or 27/67 |
| 1618 | 27/67 |
| 2767 | 16/18 or 26/25 |
| 27671618 | 26/25 up to symmetry |
| 27672625 or 276716182625 | 24/28 |
| 276726252428 | 16/18, 78/23 or 23/58 |
| 2767161826252428 | 78/23 |
| 2767262524287823 | Red 37 with table `plain` |
| 27671618262524287823 | Red 37 with table `early` |
| 2767262524282358 | Red 56 |

In 27671618 the labels 4, 5 and 6 all score minus one and have precisely their edges to 0, 1 and 7 occupied. Permute them to represent 24 and 25 by 26. The round 16/18 can be commuted across 27/67 or across 26/25 and 24/28 as indicated, comparing only scores and free edges at the same turn.

On 37 use the answer for the actual split code in the indicated string. Use [the stronger withdrawal](late213.md#stronger-withdrawal) of 0 and 2 for `plain` or 0 and 1 for `early`.

On 56 use the answer for the actual code in `table` and strongly withdraw 0 and 2 except at codes 0, 5 and 7. At code 5 exchange 9 and A throughout to get code 7. At codes 0 and 7 take 29. Use the last two stages, recording the prior splits just before 56/29. On the two red moves outside the exits at code 7 use 35/89 and 79/08, strongly withdrawing 0 and 1 in both cases.

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 late47.cpp -o "$work/check"
"$work/check"
```
One run gave 455 ordinary withdrawals including 54 specifying the pair, and 44 strong withdrawals with 727,154 open entries, 1,563,899 calls and 220,694 fixed replies.
