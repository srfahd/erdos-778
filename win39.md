# The unique red win against 79

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [position V](line79.md) in the ten-vertex game T for [Erdős 778(iii)](https://www.erdosproblems.com/778). The full chronological prefix with red first in each round is

```text
34/56 35/68 06/69 16/08 18/19 89/79
```

**Alice wins V with 39, her unique winning move. After 39/17 she wins with 67, again uniquely.** Thus Bob cannot use 79 for [the remaining history in C](switchC.md). We make no claim here that every defense in C loses. The [solution at order sixteen](win16.md) uses a separate opening.

## Covering all blue choices after 39

The scores at V in label order are
```math
 (2,3,0,2,1,0,-1,-1,0,-2).
```
After 39 there are 29 possible blue edges. Against every one of the twenty missing both 1 and 3, Alice takes 13. She can commit immediately to the joint target at 1 and 3 with threshold five. Their scores sum to eight. Guarantee that sum and scores at least minus three elsewhere. At least one of two odd scores with sum at least eight is at least five. If the minimum occurs on the target pair, its sum already suffices.

For the other nine blue choices use the following table.

| Blue | 03 | 13 | 14 | 15 | 17 | 23 | 36 | 37 | 38 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Red | 17 | 67 | 67 | 59 | 67 | 27 | 67 | 17 | 67 |

Apply the [variable red targets](responses.md#1-adaptive-red-targets) after these moves. The red strategy may keep playing without committing to a particular target. When it does commit, a separate margin recursion verifies the single or joint objective against every continuation. The two uniqueness claims follow from the [blue replies at the other 29 and 27 moves](line79.md).

## Verification

Run the following with Python 3 and a 64-bit C++17 compiler supporting 128-bit integers. Keep assertions enabled.

```sh
python3 -B check39.py
python3 -B check79.py
```

The [first driver](check39.py) checks coverage after red 39. In [the verifier](redT.cpp) the optional `FIRST_RED` restricts only the proposed opening in a single run and asserts that the move was used. The checking traversal still visits every legal blue reply. The runs with a prescribed first move also use the wider red search `OPEN_RED`. Each initial red reply is specified separately from the prior blue edge in the driver.

| Blue choices | Verification visits | Subsequent blue choices |
| --- | ---: | ---: |
| Twenty missing both vertices, then 36 and 13 | 22,075,268 | 71,912,193 |
| 23, 38, 03 and 14 | 23,207,576 | 76,578,297 |
| 37 | 4,832,437 | 16,061,529 |
| 17 | 10,274,619 | 32,335,949 |
| 15 | 7,772,676 | 24,258,493 |
| **Total** | **68,162,576** | **221,146,461** |

The second driver verifies the exclusions at each red turn. It also reproduces the separate red win after 37. Only completed verification traversals count.
