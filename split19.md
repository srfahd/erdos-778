# A previous split at 1 at the second stage

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](twored213.md). After 13/9A split any openings of rows 0 and 1 on 9 and A. This handles 19 and 1A by returning to the same policy with row 1 split.

**Reduction.** The only moves still requiring a response, up to relabeling, are 29 and 78. They may arise with the earlier split of either row, both or neither. [The case of 29](red29.md) is now settled, leaving only 78.

The labels 4, 5 and 6 are interchangeable, as are 7 and 8. On 07 take 08 and relabel the red fresh endpoint 3, the blue endpoint 8 and the old labels 3 through 6 as 4 through 7. This gives 14/9A at the third stage, covered by [314](final314.md) or by [314 with a split at 1](allow314.md).

Use the following earlier policies. In every case skip moves unavailable due to earlier splits.

* On 14 take 15 as in [the two-red table](twored213.md). Its four-character exits work because an earlier split removes exactly two links which the withdrawal of 9 and A would split. The sum on that pair and every other score are unchanged. The two direct tests account for all prior splits at 0 and 1. The transfer to 14/9A 15/16 at the third stage is valid by [the same extension](allow314.md). On 25 the [fork](fork213.md) already handles earlier splits on 0 and 1 in the six-character tables and the direct tests. On 16 the [three-neighbor proof](second213.md) does likewise, including both [late 18](late213.md) and [immediate 18](end213.md).
* On 17 take 14 as in [the fresh neighbor proof](fresh17.md), completed by [the last exceptions](last17.md). On 23 take 14 as in [the triangle](red23.md). On 24 take 15 as in [the 24 proof](red24.md), completed by [its last exceptions](last24.md). On 27 take 14 as in [the 27 proof](red27.md), completed by [its last exceptions](final27.md). Each allows the two earlier splits.
* For 37 or 47 use [the other fresh links](outer213.md). For 39, 49 or 79 use [the links to the withdrawn pair](links213.md). These are all immediate withdrawals of 9 and A with blue avoiding either endpoint, hence also valid with row 1 split.
* For 34 or 45 use [the negative pair withdrawals](negative213.md). The reader below adds the six tests with row 1 split by 19/1A after exchanging 9 and A if necessary. Transport the status of row 0 as well.

## Verification

Run the [reader](split19.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 split19.cpp -o "$work/check"
"$work/check"
```
Use [the same recursion](twored213.md#verification). One run gave six exits with 249,989 entries, 383,792 calls and 1,084,282 fixed replies.
