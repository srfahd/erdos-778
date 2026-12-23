# The symmetric 26 continuation after 78

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](split19.md) after
```text
13/9A 78/14 24/25 15/16 26/23
```
allowing prior splits of 0 and 1 on 9,A. Bob wins. Before the splits, 0,1,2 have score two and free links exactly to 7,8,9,A. Among 3 through A the scores are
```text
-1 -1 -1 -1 1 1 -1 -1
```
and only 78 and 9A have been used. Thus labels can be permuted within each of the groups 0 through 2, 3 through 6, 7 and 8, and 9 and A. Always transport the earlier splits.

## The path

The first four stages of the [reader](sym78.cpp) record the history after the displayed opening, omitting earlier splits of 0,1,2 on 9,A. Use the second string first. Each six-character entry gives red, blue and an ordinary withdrawal of 9 and A as in [the earlier rules](fork213.md#how-to-read-the-tables). No such blue move uses the earlier splits, which remove double links and preserve the sum at 9 and A and every other score. Skip unavailable moves.

For the other moves, listed in the third string, follow these instructions.

* At the first stage use 07/08 or the rule below for 37. Relabel among 0,1,2 for any red move to 7 or 8, exchanging 7 and 8 as needed.
* After 0708 split a listed opening of row 0 on 9,A. Use 17/18 on 17 after exchanging 1 and 2 as needed. Otherwise use the rule for 37.
* After 07081718 use 27/37 on 27. Otherwise use the rule for 37.
* After 070817182737 only 47,57,67 remain. Permute 4,5,6 to obtain 47. Use the response from `high` and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1.

Encode the status of rows 0,1,2 on 9,A in ternary order starting with row 0 least significant. A digit zero means intact, one red to 9, two red to A. Read the corresponding two characters of `high`, indexing from zero.

## The rule for 37

Permute 3 through 6, and exchange 7 and 8 only at the first stage, so that the red move is 37. Use the first, second or third string of `options` for the first, second or third stage respectively. At the ternary index read the corresponding four characters, specifying blue and the pair for an ordinary withdrawal. At the first stage only 0 and 1 might already be split.

The two omitted codes 5 and 7 occur at the first stage. Row 0 and row 1 have split with opposite orientations. Normalize to 09/0A 1A/19 and answer 37 with 27. Use the last five stages, recording the exact history of the splits and using the second string first as before, now with arbitrary pairs for withdrawal.

* On 07 take 08 or conversely. Rows 0 and 1 are interchangeable here because both links of each to 9 and A are occupied and their scores coincide.
* After 0708 on 17 take 18. After 0807 there are no exceptions.
* After 07081718 on 47 take 57, permuting 4,5,6 first if needed. On the last remaining 67 take 58 and strongly withdraw 0 and 1.

## Verification

Run the [reader](sym78.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 sym78.cpp -o "$work/check"
"$work/check"
```
Use [the two earlier recursions](late213.md#verification), clearing the open cache before the stronger test. One run gave 308 ordinary withdrawals and 28 strong ones, 398,508 and 27,309 open entries, 1,012,238 calls and 90,252 fixed replies.
