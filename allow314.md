# A previous split at 1 in case 314

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 314](triangle314.md) at the third star stage. After 14/9A Bob also wins with the two edges 19 and 1A already split, with or without a previous split of 09 and 0A. This extends the [win in 314](final314.md). Rounds can be commuted when comparing positions.

Normalize the split at 1 to 19/1A by exchanging 9 and A throughout if necessary. Number the three statuses of 0 by 0, 1, 2 in order for untouched, 09/0A and 0A/09. Keep splitting row 0 at the start if opened. Use the same [ordinary and strong withdrawals](pair314.md#stages), allowing 01 besides 02 as a strong pair. Throughout, the ordinary exits specified by four-character entries in the earlier tables still work. Those answers miss 9 and A, and the extra split removed two links which the withdrawal of 9 and A would split. Skip red moves already unavailable.

## The new 23 continuation

On red 23 send the old 1, 2, 3 to 3, 1, 2 respectively and leave all other labels fixed. The resulting position is 34/9A 39/3A followed by red 13. Indeed the three original red leaf edges 12, 14 and 23 become 13, 34 and 12. Take 15. Use the seven stages of the [reader](allow314.cpp) after this opening, omitting any prior split on row 0. Use the second string first. Every six-character entry gives red, blue and an ordinary withdrawal of 9 and A, with blue avoiding either endpoint. The third string gives all other choices.

* At status 1 use 23/35 or 35/1A and withdraw 67. At status 2 on 23 take 56 and withdraw 78.
* At status 0 on 23 take 35, then on 25 take 26. On 36 take 5A and withdraw 78. On 56 take 8A and withdraw 56.
* At status 0 or 2 on 35 take 36. On 23 take 6A at status 0 or 56 at status 2 and withdraw 78. Otherwise continue with 16/17 37/38 18/56. On each of the six remaining choices take 1A at status 0 or 19 at status 2. Withdraw 78 on red 45 or 46, and the endpoints of the red move on 57, 58, 67 or 68.

## Other continuations

Use [the earlier partition](triangle314.md) for all moves other than 23. The [fresh-row reductions](freshrow.md) already allow a split at 1. Opening row 2 now transfers to [317](path317.md) with the split on the new 2 after exchanging 1 and 2. The triangle path on 24 allows the extra split, as its final stage accounts for all combinations at 0, 1 and 2.

In [the 15 branch](fork314.md) the two paths beginning with 13/17 and 26/27 both reach stages already allowing the split at 1. The permutation of 6, 7 and 8 fixes both links of the split. At the transfer from [the 25 branch](pair314.md), the exchange of 1 and 2 brings the extra split to 2 at a stage allowing all three rows. The transfers in [the 13 branch](narrow314.md) to the 15 branch and to the triangle also preserve coverage, since the transferred split at 1 is allowed there. The transfer on red 19 is unavailable.

Here are all changes in the 25 and 13 branches outside the four-character tables. Write B for the prefix 13/15, and omit 14/9A throughout.

* After B 56/17 23/27 37/38 on 28 take 2A and withdraw 56.
* After 25/16 26/27 23/28 78/24 13/34 36/35 15/17 on 37 use a strong withdrawal of 02. Give the status of row 2 the values 0, 1 and 2 as for row 0. Read the corresponding blue move below, indexed first by status of 0 and within each line by status of 2.

```text
0A 09 39
18 18 38
39 38 38
```

* After B 25/16 26/27 23/28 78/35 36/24 34/37 on 17 take 0A, 18 or 39 by status of 0. Use a strong withdrawal of 02.
* After B 25/16 26/27 17/18 23/28 38/35 58/36 on 37 take 0A, 24 or 46 by status of 0. Use a strong withdrawal of 01.

### The two paths to 24

After 25/16 26/27 28/23, with or without B before it, on 24 use the earlier rules if 2 is untouched, starting with 29. Keep splitting row 0 if opened. For red moves at 1 change the answers as follows. Use ordinary withdrawals.

| Prefix | Red | Blue | Pair |
| --- | --- | --- | --- |
| Without B | 13 or 15 | 17 | 9A |
| Either | 18 | 17 | 9A |
| Without B | 17 | 49 at status 2 and 2A otherwise | 67 |
| With B | 17 | 2A | 56 |

On red 2A take the blue move below and make a strong withdrawal of 02. If 2 was already split when Alice took 24, exchange 9 and A throughout if needed to give the split 2A/29. This gives the same position as after 24/29 and red 2A. Allow either orientation at 1 in this table alone.

| Status of 0 | Without B, 19/1A | With B, 19/1A | Without B, 1A/19 | With B, 1A/19 |
| ---: | --- | --- | --- | --- |
| 0 | 37 | 17 | 09 | 09 |
| 1 | 17 | 34 | 17 | 34 |
| 2 | 17 | 34 | 13 | 17 |

### Red 36

After B 25/16 23/26 on red 36 use 3A and withdraw 78 at status 0 or 56 at status 1. At status 2 take 37 and keep using the four-character exits of [the last table](final314.md). Outside those exits use the following instructions. The histories start after 36/37. A pair involving 0 is strong, any other withdrawal ordinary.

| History | Continue | Answer and withdraw |
| --- | --- | --- |
| Empty | 67/28 | 27/6A, pair 01 |
| 6728 | 18/35 or 38/35 | 35/38, pair 01 |
| 67281835 | 38/17 | 17/58, pair 67 |
| 67283835 | 18/17 | 27/2A, pair 67 |
| 672818353817 | | 27/45, pair 01 |

After 67283835 and 18/17 the last line applies by interchanging two red moves.

## Verification

Run the [reader](allow314.cpp) in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 allow314.cpp -o "$work/check"
"$work/check"
```
Use [the two earlier recursions](late213.md#verification), clearing the open cache before the strong withdrawals. One run gave 283 ordinary and 30 strong tests, with 168,890 and 252,942 entries and 755,711 calls and 130,569 fixed replies in total.
