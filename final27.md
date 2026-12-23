# Completing the 27 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 27](other27.md). Allow prior splits of rows 0 and 1 on 9 and A. Bob wins after
```text
13/9A 27/14 24/25
```
and red 57. Thus the whole 27 branch is won. Indeed the earlier reductions are completed by [47](edge27.md), [07 and 08](either27.md), [15](round27.md), [26](last26.md), [28](join27.md) and [58](last58.md).

Use the eight stages of the [reader](final27.cpp), recording moves after the displayed opening and omitting prior row splits. The second string gives ordinary withdrawals of 9 and A as in [the earlier tables](twored213.md), avoiding blue moves touching these vertices. Skip red moves already unavailable. The third string lists all red moves outside those exits.

Follow
```text
57/26 07/67 16/08 17/15 56/18
```
then 28/47 and red 78, or 78/47 and red 28, or 47/78 and red 28.

All three give the same board up to relabeling. Indeed the first two differ only in the order of the reds. In the first the scores ignoring previous splits are
```text
2 2 3 0 -2 -1 -1 3 0 -1 -1
```
and 4 and 8 have identical free links to the other vertices. In the third line the scores at 4 and 8 are exchanged and all free edges unchanged, so exchange 4 and 8.

Encode prior splits by ternary digits, row 0 least significant and then row 1. Zero means intact, one means red to 9, two means red to A. Read the corresponding two-character answer in `341A190A2334093423`, indexed from zero, and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 final27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the stronger tests. One run gave 260 ordinary withdrawals and nine strong withdrawals with 173,777 open entries, 317,530 calls and 88,821 fixed replies.
