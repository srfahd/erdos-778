# Bob wins case 314

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the last position after 13 and 14](narrow314.md) from the eleven-vertex third star stage. The following policy covers the remaining red 36 there. Together with [the first reduction](triangle314.md), [the 15 branch](fork314.md), [the 25 branch](pair314.md) and [the other continuations after 13 and 14](narrow314.md), this proves a win for Bob in all of 314. In 313 the remaining prefix is 13/9A and red 23, allowing the earlier split of row 0.

## The remaining path in 314

Start with the exact prefix
```text
14/9A 13/15 25/16 23/26 36/37
```
with no earlier splits. In each stage of the [reader](final314.cpp) the first string gives the history after 14/9A. For a red move from the second string take the blue answer in its four-character entry, then withdraw 9 and A. The third string lists the remaining red moves exactly. Use the table below for these. The table omits the entire displayed prefix. There is no waiting for additional splits.

| Further history | Answer and continue | Answer and withdraw |
| --- | --- | --- |
| Empty | 27/28 or 67/28 | |
| 2728 | 38/34 or 68/35 | |
| 27283834 | 67/24 up to symmetry | |
| 272838346724 | | 35/46, withdraw 0 and 2 |
| 27286835 | 17/18 or 38/24 | |
| 272868353824 | | 34/56, withdraw 0 and 2 |
| 272868351718 | | 38/45, withdraw 0 and 1 |
| 6728 | 18/35, 35/38 or 38/35 | |
| 67281835 | 17/19 or 38/17 | |
| 672818351719 | | See below |
| 672818353817 | | 27/45, withdraw 0 and 1 |
| 67283538 | 18/17 | |
| 672835381817 | | 27/48, withdraw 0 and 1 |
| 67283835 | 18/17 or 27/24 | |
| 672838352724 | | 34/56, withdraw 0 and 2 |

After 27283834 the scores at 7 and 8 agree, and the free graph is invariant under their exchange, so 68 also gives the 67 line. After 67283835 and 18/17 use 672818353817, since the two orders give identical red and blue sets. At 672818351719 the remaining responses are 09/45, 0A/09, 1A/09, 24/09, 38/09 and 45/56. Withdraw 0 and 1 in all six cases.

All withdrawn pairs have their internal edge occupied. Use [the same link rule](path317.md#two-withdrawals) on each, splitting double links and retaining each lone link as a single move. For 9 and A the current score sum plus the number of lone links is nonpositive. Otherwise the two individual upper bounds are at most four. Require nonpositive maximum plus minimum on the nine survivors, with an additional minimum at most minus four for either pair involving 0.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 final314.cpp -o "$work/check"
"$work/check"
```

The [reader](final314.cpp) checks the partition of red moves at the fifteen stages and the 7 and 8 symmetry. It verifies 446 ordinary withdrawals and twelve stronger ones using [the same recursions](chain317.md#verification) as for 317. One run recorded 99,001 and 18,980 open entries, 571,511 calls and 1,499 fixed replies.
