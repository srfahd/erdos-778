# After splitting row 1 in the 17 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and conventions on eleven](twored213.md). After
```text
13/9A 17/14 19/1A
```
allow any earlier split on row 0. Bob wins after 07/08 or 08/07. He also wins after 07/08 followed by 45/16. In particular these assertions concern exact positions, allowing the rounds to be reordered whenever they yield the same scores and free edges.

Use the 21 stages of the [reader](spoke213.cpp), recording any split of row 0 immediately before 07/08 or 08/07. The stage histories omit the displayed prefix. At each stage use the second string first, with ordinary withdrawals as in [the six-character tables](late213.md). The third string lists all remaining red moves. Use the instructions below, splitting row 0 whenever 0A is listed unless a different response is explicitly given.

## Three transfers

Write T for
```text
13/9A 17/14 18/15 45/16 07/08
```
with optional prior splits on rows 0 and 1. This is stage 151613176718 of [the third-stage fork](fork314.md). Indeed give 7 the positive label 3, 3 the negative label 4, 8 the negative label 5, and 4, 5, 6 the negative labels 6, 7, 8. This gives red edges 14, 13, 15, 67, blue edges 9A, 16, 17, 18 and all the required spokes. The fork at this stage allows both earlier splits.

* In stage 0708 on 45 take 16. Exchange 5 and 6 for 46. Then use stage 07084516. The two stages with a split on row 0 followed by 07084516 are also covered.
* In stage 0A090708, name any of 15, 16 or 18 as 15, permuting 5, 6 and 8. They all score minus one and have only their spoke occupied. Take 16 and in the new stage on 46 take 18. This gives T by swapping 5 and 8. In fact the two red moves after 17 become 18 and 46, so also exchange 5 and 6 to make the latter edge 45.
* In stage 0A090807, on 18 take 15 and on the subsequent 45 take 16. Exchange 7 and 8 to give T.

## Playing at 2

After 0807 or 0A090807 take 15 on 24. After this answer take 26 on 25. For the other choices see the rules on 0A above and the withdrawals below.

* In stage 080724152526 take 46 on 0A, 16 or 2A, and 2A on 28. Use [the stronger withdrawal of 0 and 1](late213.md#stronger-withdrawal).
* In stage 0A09080724152526 take 18 on 16. Both 0 and 1 finish at two with no free edges. On the other nine the reader checks the maximum plus minimum bound with a maximum of at least two used in the test. This allows either threshold two or four.

After 0A090708 take 15 on 24. Exchange 2 and 7 for 47, since each has red links to 0 and 1 and all other edges free. In stage 0A0907082415 take 26 on 27. The remaining instructions give the further histories after this stage and 27/26.

| Further history | Replies |
| --- | --- |
| Empty | 25/28 or 67/25 |
| 2528 | None |
| 6725 | 57/78 |
| 67255778 | 18/45, 28/45 or 47/79 with stronger withdrawal. On 58 take 47 and continue |
| 672557785847 | 16/34 with stronger withdrawal |

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 spoke213.cpp -o "$work/check"
"$work/check"
```

As in [late 18](late213.md), clear the open cache between different types of test. In the first two, the reader takes the larger of two and the upper bound on the maximum in its immediate comparison. This can only strengthen the ordinary check. One run gave 719 ordinary exits, one withdrawal with both vertices at two and eight stronger withdrawals, with 651,423 open entries, 1,252,854 calls and 341,319 fixed replies.
