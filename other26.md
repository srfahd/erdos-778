# More replies after 26 in the 27 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 26](corner26.md). Bob wins after
```text
13/9A 27/14 24/25 26/23
```
and red 15 or 17, allowing prior splits of rows 0, 1 and 2 on 9 and A. This includes red 15 after 07/08 or 08/07. Thus only red 57 with or without an earlier 07/08 remains in that reduction.

Use the twelve stages of the [reader](other26.cpp), recording moves after the displayed opening and omitting prior row splits. The second string gives ordinary withdrawals of 9 and A as in [the earlier tables](twored213.md), avoiding blue moves touching these vertices. Skip red moves already unavailable. The third string lists all red moves outside those exits.

## The policy

On 17 take 28, then on 15 commute the red moves to get 15/28 and red 17. On an initial 15 take 28. Record any earlier 07/08 or 08/07 after 15/28 instead. In what follows omit 15/28, split any listed rows 0, 1 or 2 and also split 07 and 08 if listed. Let $P$ denote the record of this last split, either empty, 0708 or 0807.

* With $P$ empty take 18 on 16 or 17. On the listed 08 take 07, moving this split back to give $P=0807$ followed by 16/18 or 17/18.
* With $P$ empty or 0708, on 18 take 16. Use the corresponding stage, inserting any subsequent split of 07 and 08 before 18/16. On 17 use the transfers below.
* With $P=0807$, represent any red 16, 17 or 18 by 16, taking 18. Indeed 6, 7 and 8 all have score zero and identical free links to the other vertices. This also covers both earlier transfers from $P$ empty, and a transfer via 18/16 by exchanging 6 and 8. On a subsequent red 17 use the transfers below.
* With $P=0708$, on 17 follow 17/18 78/37 38/47 then red 57. Encode earlier splits as in [the preceding proof](corner26.md#red-45). Use the corresponding two-character answer in `answers` in the reader, indexed from zero, and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 2.

## The transfers on 17

Use [the previous proof on 18](shift27.md#the-path) at the following positions with Bob next. Here the histories in the middle column begin after 13/9A 27/14 24/25 15/26 16/17 in that proof. Carry all earlier row splits along.

| Current history after 15/28 | History in the earlier proof | Exchange |
| --- | --- | --- |
| 181617 | 282318 | 7 and 8 |
| 0708181617 | 0807282318 | 7 and 8 |
| 0807161817 | 0708232818 | 3 and 6 |

Indeed 0, 1 and 2 have scores 2, 4 and 2, with no free edges to 3 through 8 except for 07 and 08 in the first line. The graph on 3 through 8 is complete. In the first line 7 and 8 have scores two and zero, in the second line three and minus one. In the last line 6 and 7 have score one. All other scores among 3 through 8 are minus one. After the exchanges these are exactly the earlier positions.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 other26.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the stronger tests. One run gave 369 ordinary withdrawals and 27 strong withdrawals with 53,271 open entries, 96,618 calls and 20,235 fixed replies.
