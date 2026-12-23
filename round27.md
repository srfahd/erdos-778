# Completing the 15 branch after 27 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 15](shift27.md), allowing prior splits of rows 0 and 1 on 9 and A. Bob wins after
```text
13/9A 27/14 24/25 15/26
```
and red 17 or 68. These were the two remaining cases for 15.

The [reader](round27.cpp) gives stages starting after this displayed opening. Use the second string first. The first eight stages use [four-character exits](twored213.md), withdrawing 9 and A and avoiding blue moves touching either of these vertices. Skip any red move rendered unavailable by a prior split. The remaining thirteen stages use [six-character exits](fork213.md#how-to-read-the-tables), specifying the pair and including earlier splits.

Exchange 9 and A before using any of the latter stages or the final tests so that the record of rows 0 and 1 in that order is one of
```text
empty   090A   191A   090A191A   0A09191A
```
In particular if both rows have split toward opposite endpoints then name the red endpoint in row 0 as A. A direct test uses [the threshold-four test](late213.md#stronger-withdrawal) on all eleven vertices.

## Outside the exits on 17

The third string lists the moves not covered by the exits. Follow
```text
17/16 67/18 07/68 78/47
```
then on 57 take 37 and use the direct test.

On 46 take 57. If the record is 090A, 191A or 090A191A, use the direct test here. Otherwise continue through the six-character stages beginning with this path. These record any prior splits at the end of each stage history.

* On 58, 59 or 5A take 56 and use the direct test.
* Follow 56/08 28/23 37/79. On any remaining move outside the exits take 39 and use the direct test.

## Outside the exits on 68

Follow
```text
68/16 67/07 18/17 28/48
```
splitting row 1 if listed after 18/17. Use the six-character stage for 28/48 with the prior splits recorded at the start of this path. On a listed 58 take 23 and return to the four-character stage ending in 58/23. On 38 take 46 and [strongly withdraw](late213.md#stronger-withdrawal) 1 and 2. Only the empty record and 0A09191A can reach this point.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 round27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the threshold-four tests. One run gave 593 ordinary exits including 326 specifying the pair, 22 direct tests and two strong withdrawals with 133,585 open entries, 245,503 calls and 19,129 fixed replies.
