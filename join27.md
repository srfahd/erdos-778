# Joining 28 with one continuation of 58

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 continuation](other27.md). After
```text
13/9A 27/14 24/25
```
allow prior splits of rows 0 and 1 on 9 and A. Bob wins against red 28. Against red 58 he takes 15 and wins except possibly against an immediate 08, 26 or 57.

Use the ten stages in the [reader](join27.cpp), recording moves after the displayed opening and omitting prior splits. The second string gives ordinary withdrawals of 9 and A, avoiding blue moves touching these vertices as in [the earlier tables](twored213.md). Skip red moves already unavailable. The third string lists the remaining red moves.

Aside from the three exceptions above, follow
```text
28/26 56/23       07/37 47/15 57/67 16/35
58/15 28/26 56/23 08/38 48/68       16/35
```
Split row 2 on 9 and A if listed after 56/23. In the first line at that point 7 and 8 both have score one and identical free links to all other vertices, so exchange them to represent 08 by 07.

The two paths agree up to exchanging 7 and 8 after the last red 16. Indeed in the first the scores before answering 16 are
```text
3 2 2 -2 0 -1 -1 2 1 -1 -1
```
ignoring splits. The remaining free edges within 0 through 8 are
```text
08 17 18 34 35 36 38 45 46 48 58 68 78
```
and all links to 9 and A outside the split rows are still free. In the second line the same data hold after exchanging 7 and 8. After 35 use the [threshold-four test](late213.md#stronger-withdrawal) on all eleven directly, recording earlier splits before 07/37.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 join27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the threshold-four tests. One run gave 342 ordinary withdrawals and 27 direct tests with 317,292 open entries, 658,314 calls and 116,977 fixed replies.
