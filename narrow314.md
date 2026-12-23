# One position after 13 and 14

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the four-prefix reduction](triangle314.md) for cases 313 and 314, the red pair 13 and 14 can occur in either order. The following policy leaves just one position in this branch, up to relabeling, with no free choice of earlier row splits. The order of play at the start is written 14/9A and red 13. After this red move the scores and remaining edges agree with 13/9A and red 14. Take 15.

**Remaining position.** The only unresolved path here is
```text
14/9A 13/15 25/16 23/26 36
```
with Bob to move and no earlier split of row 0. Together with [the 15 and 25 branches](pair314.md) this leaves this position and the 13 plus 23 prefix in the four-prefix reduction.

## Reading the stages

Each stage in the [checker](narrow314.cpp) gives a history after 14/9A, with earlier row splits omitted. For red moves in the second string use the four-character entry giving the red move and the blue answer. Withdraw 9 and A. Prior splits remove double links that this withdrawal would split, leaving the sum on this pair and all other scores unchanged. No blue answer of this kind needs an earlier link.

The third string lists the remaining red moves. Split any indicated opening of the rows in the middle column below and stay in the same stage. An earlier split may make a listed move unavailable. The table shortens the history by omitting the common 13/15.

| Further history | Split rows | Remaining choices |
| --- | --- | --- |
| Empty | None | Transfers on 16 and 19, or 56/17 or 25/16 up to symmetry |
| 5617 | 0 | 18/16 to a transfer or 23/27 |
| 56172327 | None | 37/38 |
| 561723273738 | None | 28/24, withdraw 5 and 6 |
| 2516 | None | 23/26 or 26/27 |
| 25162627 | None | 17/18, 23/28 or 28/23 |
| 251626271718 | None | 23/28 or 28/23 to the triangle |
| 251626272823 | 0, 2 | 17/18 to the triangle or red 24 |
| 251626272328 | None | 78/35 |
| 2516262723287835 | None | 36/24 |
| 25162627232878353624 | None | 34/37 |
| 251626272328783536243437 | None | Red 17 |
| 2516262717182328 | None | 38/35 |
| 25162627171823283835 | None | 58/36 |
| 251626271718232838355836 | None | Red 37 |
| 25162326 | None | Red 36 |

## Transfers

At the empty history permute 6, 7 and 8, exchange 2 with 3, or exchange 9 with A, relabeling an earlier split at 0 as necessary. The first three labels are still unused apart from their negative spokes. The positive labels 2 and 3 have identical roles because 12 and 13 are both red. The first-stage table therefore includes all remaining choices.

* On 19 use [the 14 continuation of 317](second317.md) after 19/9A, 14/15 and red 13. The red edges have merely changed order. The continuation allows either earlier split at 0.
* On 16 take 17 and exchange 5 and 6. This is stage 15161317 of [the 15 proof](fork314.md#stages).
* After 56/17 and 18/16 send 5, 6, 7, 8 to 6, 7, 8, 5 respectively. This is stage 151613176718 of the same proof.
* Both transfers to the triangle reach 2516262717182823 up to ordering of the last two rounds. Exchange 3 with 4. This yields the last stage of [the triangle proof](triangle314.md#triangle-12-14-24), accepting earlier splits at 0 and 2. Individual occupied colors may differ but scores and free edges agree.

## Last replies

Use the [ordinary and strong withdrawals](pair314.md#stages). A strong withdrawal may also use 0 and 1, each then having the same upper bound four. Number the three statuses of row 0 by 0, 1 and 2 for untouched, red to 9 and red to A respectively.

* On the last red 17 answer 45, 2A or 29 according to this status. Make a strong withdrawal of 0 and 2.
* On the last red 37 answer 46, 1A or 19 respectively. Make a strong withdrawal of 0 and 1.
* On red 36 after 25162326 answer 3A at status 1 and 39 at status 2. Withdraw 7 and 8 by the ordinary rule. This leaves precisely the stated exception at status 0.

On red 24 after 251626272823 with row 2 untouched take 29. Split row 0 if still available and opened by Alice. On any red move except 2A or such an opening take 2A. Use an ordinary withdrawal of 6 and 7 after red 17 or 18, of 5 and 6 after red 19 or 1A, and of 9 and A otherwise.

On red 2A take 35 if row 0 is untouched and 17 if split. Make a strong withdrawal of 0 and 2. If row 2 was already split when Alice took 24, exchange 9 and A throughout if necessary to put its red link at A. The position requiring a blue reply agrees with that after 24/29 and red 2A, with precisely the current split status of 0. Use the same answer and withdrawal.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 narrow314.cpp -o "$work/check"
"$work/check"
```

The [reader](narrow314.cpp) verifies the partition of red moves at the sixteen stages, the three transfers involving exchanges of labels other than 9 and A, and the reordering of 24 and 2A. The checks include 633 ordinary withdrawals and nine strong ones using [the two recursions](fork314.md#verification). One run gave 788,731 and 17,518 open entries, 5,716,338 calls and 112,306 fixed replies.
