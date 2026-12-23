# A sequence of forced replies after C 08 18 19 89 79

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the auxiliary ten-vertex game T](responses.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The labels below are chronological. Consider [C after 08, 18/19 and red 89](switchC.md). Let Bob take 79. Call the resulting position V, with Alice next.

```text
34/56 35/68 06/69 16/08 18/19 89/79
```

* At V Alice must take **39** to have any chance of winning. Bob wins after every one of the other 29 moves.
* On red 39 Bob loses with 37. Alice wins in this case with 17 against all blue play.
* On red 39 consider instead blue 17. Here Alice must take **67**. Bob wins after every one of the other 27 moves, including 37 which he answers by 38.
* After V and 39/17 67/27, Alice wins with **37**, her unique winning reply. All 25 other red moves lose.

The last result rules out 27. The [full reply table](win39.md) completes the proof that 39 wins in V. The [solution at order sixteen](win16.md) does not depend on V.

## Verification

Run the [driver](check79.py) in the repository root with Python 3 and a C++17 compiler supporting 128-bit integers. Keep assertions enabled.

```sh
python3 -B check79.py
```

It enumerates the available edges from the ten vertices with 01, 02, 12 excluded and removes the moves of each prefix. Each four-digit code is a red move followed by Bob's prescribed blue answer. The driver checks legality, no repetition and the stated single omission in each list. The [blue traversal](switchT.cpp) then verifies every subsequent red choice until reaching one of the [variable-threshold criteria](responses.md#letting-bob-change-his-target-after-23). In the order of the three positions above, the runs with prescribed answers checked 6,843,270, 1,013,760 and 50,048 subsequent red choices.

For the two positive red results the [red verifier](redT.cpp) checked 16,061,529 and 1,063,186 subsequent blue choices. The first run uses `LOW_RED` and `EQUAL_RED`. The second also uses `OPEN_RED`, allowing all candidate red moves and a provisional low score of minus four even when the high score is less than four. These options affect the search for replies. The verifier still visits every legal blue response and tests the stopping goals separately. The red targets use thresholds three and five. Both verified first red moves are checked by the driver.
