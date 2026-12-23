# The 26 continuation after 27 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 continuation](other27.md). After
```text
13/9A 27/14 24/25 26/23
```
allow prior splits of rows 0 and 1 on 9 and A. Bob wins except possibly against the following red choices, allowing earlier splits of rows 0, 1 and 2.
```text
15, 17 or 57
07/08 followed by 15 or 57
08/07 followed by 15
```

The [reader](corner26.cpp) gives stages starting at 26/23. Use the second string first. The first eight stages give [four-character exits](twored213.md), withdrawing 9 and A and avoiding blue moves touching these vertices. Skip red moves already unavailable. The remaining three stages give [six-character exits](fork213.md#how-to-read-the-tables), specifying the pair and including earlier splits.

Apply the following instructions to the remaining moves in the third string. On 07 take 08, or on 08 take 07. Let $P$ denote the record of this split, either empty, 0708 or 0807. Split rows 0 and 2 if listed in the first eight stages. Set aside the stated exceptions.

* On 58 take 15 and commute these rounds to 58/15 26/23 followed by any earlier splits, including 07/08 if played. These positions are covered by [the proof after 58](piece27.md#red-26) and [its last case](last58.md).
* On 28 or 78 take 35. After the listed splits only red 45 remains. In the case of 28 represent $P=0807$ by $P=0708$ exchanging 7 and 8. Indeed without $P$ the two vertices have score one after red 28 and identical free links to all other vertices, including no links to 2.

## Red 45

Encode the status of rows 0, 1 and 2 by ternary digits, row 0 least significant. A digit zero means intact, one means red to 9, two means red to A. Exchange 9 with A if necessary to put the code among
```text
0 1 3 4 5 9 10 11 12 13 14 15 16 17
```
Use the corresponding two-character answer in the call to `check` with $P$ and the earlier move 28 or 78. Except at `--` apply [the threshold-four test](late213.md#stronger-withdrawal) on all eleven directly.

The two exceptions are after 28/35. With $P=0708$ and code 5 take 29. Use the six-character stage with 0A/09 and 19/1A recorded just before 28/35.

For the other exception $P$ is empty and the code zero. Take 34 and use the six-character stage ending in 45/34. Outside its exits proceed as follows.

* On 29 or 2A take the mate. Moving this split before 28/35 gives code 9 after exchanging 9 and A if necessary. Its prescribed answer was 34, so the direct test applies.
* On 37 or 38 take 36 and use the direct test. As before, 7 and 8 are interchangeable.
* On 39 or 3A call the endpoint 9 and take 2A. Use the stage ending in 39/2A. On 0A or 1A take 3A and use the direct test.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 corner26.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the direct tests. One run gave 356 ordinary withdrawals including 92 specifying a pair and 57 direct tests with 1,524,812 open entries, 3,111,845 calls and 119,052 fixed replies.
