# Changing the answer to 46 in case 317

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the 13 continuation](chain317.md), replace 46/23 by 46/27. This wins the whole continuation, including the transfers from [the 14 branch](second317.md). Together with [the first reduction](path317.md), this leaves only red 1A after 19/9A in case 317, with possible earlier splits on rows 0, 2 and 3.

## The new line

Use all earlier moves through
```text
19/9A 13/14 15/16 46/27
```
allowing any earlier splits on rows 0, 2, 3 and 4. Each row is the pair of links to 9 and A. After 46/27 keep splitting row 0 if Alice opens it. Histories below begin after 46/27 and omit such splits.

The [reader](endchain.cpp) partitions all red moves at each stage as in [the earlier calculation](chain317.md#reading-the-stages). The second string gives ordinary red and blue moves followed by withdrawal of 9 and A. Previous splits delete two links that this withdrawal would split, leaving all relevant scores unchanged. The third string lists the remaining red moves. Apart from row 0 these require the following answers.

| History | Continue or finish |
| --- | --- |
| Empty | 17/18, 18/17 or 37/38 |
| 1718 | 28/38, 37/38 or 38/37 |
| 1817 | 37/38 |
| 3738 | 17/18, 18/17 or 28/23 |
| 17182838 | 37/23 |
| 17183738 | 28/23 |
| 17183837 | 28/23 |
| 18173738 | 28/23 |
| 37382823 | 17/18, 18/17 or 1A/17 to the last branch |
| 171837382823 | 1A/68 and withdraw 0 and 1 |
| 171838372823 | 1A/67 and withdraw 0 and 1 |
| 181737382823 | 1A/67 and withdraw 0 and 1 |

When the resulting history appears in another order, take the row with the same red and blue edges. For example, 171828383723 gives exactly 171837382823. Reordering here only identifies identical positions after complete rounds.

For the last three rows of this table and the last branch below, enumerate all 81 combinations on rows 0, 2, 3 and 4. Use ternary digits in that order, least significant first, with zero meaning untouched, one red to 9 and two red to A. Whenever 0 and 1 are withdrawn their individual scores cannot exceed four even if all free incident edges become red. Split double links to them and keep lone links as single moves. As in [the earlier final calculation](chain317.md#final-calculation), require a minimum at most minus four and nonpositive maximum plus minimum on the nine survivors.

## Last branch

After 373828231A17 allow every red move, including any remaining move on row 0. For the appropriate ternary code proceed as follows.

* Red 18 gives the final position in the last row of the table just before the blue 67. Use that result.
* For a red move in `exceptional` for this code take the indicated blue answer and withdraw 0 and 1 as above.
* Otherwise, if Alice joins 7 to one of 9 and A whose score was minus three just before the red move, join 8 to the other. In every other case take 18. Continue on all eleven vertices, with both thresholds two and four available.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 endchain.cpp -o "$work/check"
"$work/check"
```

The [reader](endchain.cpp) checks 368 ordinary exits followed by 243 final withdrawals. In the last branch it verifies 81 transpositions on red 18, 585 more withdrawals and 1,494 continuations on eleven vertices. It checks the three groups of withdrawals before using the transpositions. The two open caches had 191,243 and 88,241 entries. One run used 1,477,387 calls and 2,974,068 fixed replies.

The ordinary exits use [the fresh-row recursion](freshrow.md#verification). The later calculations give priority to low scores as in [the 13 continuation](chain317.md#verification), trying all red moves and limiting the deeper blue searches to at most three candidates. The second open cache distinguishes the two objectives by board size. Keys of length 91 bits describe the nine-vertex test with a required minimum, while keys of length 122 bits describe the unrestricted eleven-vertex comparison. Both encodings start with a leading one and retain every score and free edge.
