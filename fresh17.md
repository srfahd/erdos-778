# A fresh neighbor after 13

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and conventions on eleven](twored213.md). Start with
```text
13/9A 17/14
```
allowing prior splits of rows 0 and 1. This also covers 17/9A 13/14 whenever the same earlier splits are allowed.

**Reduction.** Bob has a policy covering all continuations unless Alice next plays one of
```text
24   27   28   47   48   78
```
ignoring possible splits of rows 0 and 1.

Use the seven stages in the [reader](fresh17.cpp). Each stage gives its history after the displayed opening, omitting prior splits of rows 0 and 1. Use the second string first. Each four-character entry specifies red and blue followed by an ordinary withdrawal of 9 and A as in [the previous tables](twored213.md). The prescribed blue replies avoid 9 and A. Skip red moves made unavailable by splits. The third string lists all red moves outside these exits.

## First stage

Split any listed row 0 or 1. For the other choices outside the six exceptions proceed as follows.

* On 07 take 08, or conversely. If row 1 was split, name its orientation 19/1A and use [the split-row proof](spoke213.md). Otherwise relabel the red endpoint as positive 3, the blue endpoint as negative 8 and the old 3 through 6 as 4 through 7. After 07/08 this gives [14/9A 13/15](narrow314.md), completed in [the final step](final314.md). After 08/07 additionally send the new 8, 5, 6 to 5, 6, 8 to give [14/9A 15/16](fork314.md) up to renaming the negative labels.
* On 15 take 16, exchanging 5 and 6 for red 16. Exchange 4 and 5 and commute the rounds to reach stage 1716 of [the preceding reduction](twored213.md). This works with row 1 already split. The ordinary exits do not need a blue link to 9 or A, and the next stages after 56/18 or 58/18 already allow this split.
* On 18 take 15. On 45 take 16, exchanging 5 and 6 for red 46. On 56 take 15. Use the stages below.

## Later stages

| History | Remaining replies |
| --- | --- |
| 1815 | 45/16 up to symmetry |
| 4516 or 5615 | 07/08, 08/07, or take the unused link from 1 to 4, 5, 6 on 18 |
| 45160807 or 56150807 | Split row 0, or take the unused link from 1 to 4, 5, 6 on 18 |
| 18154516 | Split row 1, or 07/08 or 08/07 |

In the first row the remaining choices are 45, 46 and 56. Complete all three blue links from 1 to 4, 5, 6. These three have identical negative spokes and the red edge among them can now be named 45. The same relabeling applies on 18 in the second and third rows. Hence the history after a reply to 18 is the last row, including 08/07 if already played.

When both 18 and 45 have occurred, splitting 07 and 08 gives [position T](spoke213.md#three-transfers), allowing the exchange of 7 and 8 since both have red links to 1.

Finally consider 07/08 in the second row before red 18. Send 4, 5 and 6 to 6, 4 and 5 in the 5615 case to make the earlier red edge 45 and the two blue links 14 and 16. If row 1 was split, use [the 07084516 stages](spoke213.md), naming its orientation 19/1A. Otherwise give 7 the positive label 3 and send the old 3 through 6 to 4 through 7. The result is stage 13155617 of [the third-stage reduction](narrow314.md), with any prior split on row 0.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fresh17.cpp -o "$work/check"
"$work/check"
```
The [verification rules](twored213.md#verification) apply. One run gave 253 ordinary exits with 1,339,632 open entries, 2,975,032 calls and 500,595 fixed replies.
