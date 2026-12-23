# The 29 move after 13

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](split19.md) after 13/9A with rows 0 and 1 allowed to split on 9,A. **On 29 take 14. Bob wins.** For red 2A in place of 29 first exchange 9 and A, transporting both earlier splits. In this reduction only 78 now remains.

At each of the three stages below split any opening of row 0 or 1 to 9,A. The ordinary exits here withdraw 9 and A [as in the earlier tables](twored213.md), with any lone link kept as a single at the survivor. An earlier split removes a double link, preserving the sum at 9 and A and every other score. Skip unavailable moves.

## Moving a red edge

At each of the first two stages suppose a position would admit an ordinary exit with red 27 in place of 29, on a specified red move within 0 through 8 and with its blue answer also within 0 through 8. Require that neither move uses 27. The same answer works in the actual position.

Indeed, besides the moves on the nine survivors, split each double link to 9 and A and split the two extra moves 27 and 2A against one another. The sum at 9 and A started at minus one after 29 and can increase by at most one. At 2 the extra split gives zero net contribution. At 7 its contribution is at most the one unit from red 27 in the earlier position. Thus the comparison of maximum and minimum on the nine follows from that earlier exit. Decreasing a coordinate cannot increase either extreme. As usual Bob answers each split on its own two moves and otherwise follows the strategy on the nine.

## First stage

Use these instructions after 13/9A 29/14, interchanging 7 and 8 whenever needed.

* On 24 answer 25 and go to the second stage.
* On 17 take 15. Exchange the red moves 17 and 29. This gives the ordinary exit on 29 from [the first stage after 17](fresh17.md).
* On 47 take 26. On 78 or 2A take 24. On 49 or 4A take 2A. These are the first five ordinary exits checked below.
* On a move from 3, 5, 6, 7 or 8 to 9 or A take 2A. Interchange this red move with 29. In [the other link withdrawals](links213.md) take blue 14, possible since the row at 4 has been excluded. For 5 or 6 rename the red endpoint as 4 and the old 4 as 5 for that comparison. Then 29/2A is exactly a split of a double link in that withdrawal.
* On all other moves take 24, by moving the red edge as above and using [the 27 exits](red27.md). For 27 exchange 7 and 8 first so the new red move is 28.

## Second stage

After 24/25 continue as follows, still interchanging 7 and 8 whenever needed.

* On 15 take 16 and go to the last stage. On 26 take 23 and use [the 26 continuation](after29.md).
* On 07, 27, 57 or 2A take 26. On any red move from 3 through 8 to 9 or A take 2A. These are the fourteen ordinary exits checked below, representing 8 by 7.
* On every other move use the ordinary exit by moving the red edge and applying stage 2425 of [the further 27 replies](other27.md). Its remaining exceptions there are 07, 08, 15, 26, 28, 57 and 58, all handled above. None of those ordinary exits takes 27.

## Last stage

After 24/25 15/16, on 26 take 23 and use [the symmetric position](box29.md). For every move besides this and the earlier splits, take 2A on a move from 3 through 8 to 9 or A, and 26 otherwise. Use an ordinary exit.

## Verification

Run the [reader](red29.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 red29.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursion](twored213.md#verification), allowing intermediate scores above four. One run gave 54 exits, 1,873,413 open entries, 3,327,265 calls and 1,649,571 fixed replies.
