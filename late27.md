# The 27 branch after a fresh neighbor

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

From [the 17 reduction](fresh17.md), Bob wins after
```text
13/9A 17/14 27/15
```
allowing prior splits of rows 0 and 1 on 9 and A.

The [reader](late27.cpp) gives ten stages by their histories after this opening. Use the same [verification and table conventions](pair17.md). The first five stages omit the prior splits, use four-character entries and withdraw 9 and A. The last five have no prior splits and use six-character entries. In both formats the third string lists the moves outside the ordinary exits. Use the following instructions only for these moves. A [strong withdrawal](late213.md#stronger-withdrawal) always removes 0 and 1 in the current labels.

Start the path
```text
47/25 57/67 16/18 07/78
```
exchanging 4 and 5 if it begins with 57. This is possible because both have negative spokes and blue links to 1 with all other edges unused. The same position after 47/25 may also be reached by interchanging red 27 and 47 for comparison.

The remaining move after the four rounds is 58. If rows 0 or 1 have split, use the answer for their ternary code in `table` as in [the 24 branch](pair17.md), then make a strong withdrawal. Otherwise take 08 and use these stages, omitting all rounds up to this point.

| Further history | Replies |
| --- | --- |
| Empty | 37/45 with strong withdrawal, or 28/45 |
| 2845 | 26/23 with strong withdrawal, or 24/26 |
| 28452426 | 59/36 or 5A/36 with strong withdrawal, or 56/23 |
| 284524265623 | 37/79 |
| 2845242656233779 | 09/39, 0A/34 or 7A/34 with strong withdrawal |

In the last line 0, 1 and 2 have identical scores of two and identical free neighborhoods consisting of 9 and A. Exchange their labels to represent 19 and 29 by 09 and to represent 1A and 2A by 0A.

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 late27.cpp -o "$work/check"
"$work/check"
```
One run gave 309 ordinary withdrawals including 125 specifying the pair, and 15 strong withdrawals with 638,957 open entries, 1,346,378 calls and 81,456 fixed replies.
