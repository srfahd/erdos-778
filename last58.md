# Completing the 58 branch after 27 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 58](piece27.md). After
```text
13/9A 27/14 24/25 58/15 26/23
```
allow prior splits of rows 0, 1 and 2 on 9 and A. Bob wins against 57 or 07/08 followed by 57. Thus the whole 58 branch is won.

Use the stages of the [reader](last58.cpp), recording moves after the displayed opening. Use the second string first. The first six stages give [four-character exits](twored213.md), withdrawing 9 and A and avoiding blue moves touching these vertices. Skip red moves already unavailable. The remaining 27 stages use [six-character exits](fork213.md#how-to-read-the-tables), specifying the pair and including earlier splits.

On red 57 take 28. Split rows 0 and 2 on 9 and A if listed in the third string at any stage. Without 07/08 the remaining possibility is red 07. Answer with 08 and commute the rounds to record 07/08 before 57/28.

At this point 3 and 4 have score minus one and identical free links to all other vertices. Neither row at 3 or 4 could have split. The following instructions cover all other entries in the third string.

* Follow 17/37 47/78 18/34 and apply [the threshold-four test](late213.md#stronger-withdrawal) on all eleven directly.
* Follow 78/37 47/67 and use the six-character stage for the actual splits recorded in order of rows immediately after 57/28.
* On 37 take 47, exchanging 3 and 4 for red 47. The remaining entries are red 17 and 78. Exchange 3 and 4 again and commute the red moves. This gives the first two paths respectively just after their red 47, including any previous splits.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last58.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the threshold-four tests. One run gave 878 ordinary withdrawals including 702 specifying a pair and 27 direct tests with 19,453 open entries, 31,931 calls and 13,032 fixed replies.
