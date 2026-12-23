# After 15 and 16 in the 27 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 continuation](other27.md). After
```text
13/9A 27/14 24/25 15/26
```
allow prior splits of rows 0 and 1 on 9 and A. Bob wins except possibly against an immediate 17 or 68.

## The path

The [reader](shift27.cpp) gives stages starting at 15/26. Use the second string first. The first eleven stages use [four-character exits](twored213.md), withdrawing 9 and A. These omit any earlier splits, avoiding all blue moves on links to 9 and A. Skip red moves already unavailable. The remaining 81 stages use [six-character exits](fork213.md#how-to-read-the-tables), specifying the pair and recording all previous splits on 9 and A. The third string lists the moves outside the exits.

Aside from 17 and 68, follow 16/17, possibly preceded by 07/08. In the rest of the proof omit everything through 16/17 and record this earlier 07/08 after it if played. Split rows 0, 1 or 2 on 9 and A whenever listed. Also split 07 and 08, or 23 and 28, whenever listed, taking the mate of whichever Alice plays. These last two splits are recorded in that order if both have occurred. Write $P$ for their record, possibly empty.

On 18 use the following rules.

* With row 1 already split take 45. Use [the threshold-four test](late213.md#stronger-withdrawal) on all eleven directly.
* Otherwise take 19. Use the six-character stage with $P$ followed by the actual prior splits on rows 0 and 2 in that order and then 18/19. On a listed opening of row 0 or 2 answer by its mate and use the new stage with this split recorded. On 1A exchange red 18 and red 1A for comparison. This gives the preceding case with row 1 already split by 1A/19.

## Remaining moves after 18/19

Use [strong withdrawals](late213.md#stronger-withdrawal) as follows.

If $P$ is 0807 or 2823 the only outstanding moves are 89 and 8A, without any splits on 9 and A. Represent 2823 by 0807 using the exchanges of 0 with 2 and 3 with 7. Indeed before either red move the scores after 0807 and 18/19 are
```text
2 3 2 0 -1 -1 -1 -1 2 -2 -1
```
and the only free edges from 0, 1 and 2 within 0 through 8 are 23 and 28. After 2823 the scores at 3 and 7 exchange and the free edges there are 07 and 08. Take 45 and strongly withdraw 0 and 1 in the representative.

Otherwise $P$ is 08072823. Strongly withdraw 0 and 2 after the following answers. The vertices 3 through 7 all have score minus one and identical free incidences outside their complete graph. Thus any listed red from these vertices to 8 may be named 38.

| Prior splits on 9 and A | Remaining choices |
| --- | --- |
| None | 38/45, 89/35 |
| 09/0A or 29/2A only | 38/46, 8A/36 |
| 0A/09 or 2A/29 only | 89/34 |
| Both rows 0 and 2 split, opposite red endpoints | 89/35 |

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 shift27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the threshold-four tests. One run gave 2,664 ordinary exits including 2,342 specifying a pair, 162 direct tests and 12 strong withdrawals with 903,459 open entries, 1,604,814 calls and 69,812 fixed replies.
