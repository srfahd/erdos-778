# The 78 branch at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the position for 213](split19.md) Bob wins after
```text
13/9A 78/14
```
allowing prior splits of rows 0 and 1 on 9,A. This completes the 13/9A branch. A split answers the first link of a row by the other.

## First moves

Temporarily omit the earlier splits. We can exchange 5 and 6, 7 and 8, or 9 and A. Always carry the splits through any renaming. These are the 21 representatives of the 44 free edges.
```text
07 09 15 17 19 23 24 25 27 29 34 35 37 39 45 47 49 56 57 59 79
```

On 09 and 19 split the row and stay here. Skip unavailable moves throughout. On 07 take 45. On 29, 35, 37, 45 or 49 take 24. In these six cases [ordinarily withdraw](twored213.md) 9 and A.

Eleven more representatives give earlier positions by exchanging the order of the red move and 78. The table gives the round immediately after 13/9A for comparison. In every case the next move in that proof is red 78. Both earlier splits are allowed by [the split-row extension](split19.md). The column of images applies to the old labels 4,5,6 in that order. All other labels are fixed.

| Red | Images | Compare after 13/9A |
| --- | --- | --- |
| 15 | 546 | [14/15](twored213.md) |
| 17 | 456 | [17/14](last17.md) |
| 23 | 456 | [23/14](red23.md) |
| 25 | 546 | [24/15](red24.md) |
| 27 | 456 | [27/14](final27.md) |
| 34 | 456 | [34/14](negative213.md) |
| 39 | 456 | [39/14](links213.md) |
| 56 | 645 | [45/16](negative213.md) |
| 57 | 546 | [47/15](outer213.md) |
| 59 | 546 | [49/15](links213.md) |
| 79 | 456 | [79/14](links213.md) |

## The two remaining representatives

On 24 take 25. On 47 take 07. The six stages of the [reader](first78.cpp) record the history after 13/9A 78/14, omitting earlier splits of 0 and 1 on 9,A. At any of the six stages split a newly opened row of 0 or 1 on 9,A and stay at the same stage. The second string gives four-character entries specifying red and blue followed by ordinary withdrawal of 9 and A. As in the first six withdrawals above, no such blue reply uses either of these vertices. Any earlier split removes a double link, preserving the sum on 9 and A and all other scores.

The third string gives the remaining red moves. After 24/25 only red 15 remains. Take 16 and use [the 15 continuation](close78.md). After 47/07 only red 18 remains. Take 15. The last four stages then leave only the following paths, ending at the red move requiring a reply.
```text
47/07 18/15 16/28 17
47/07 18/15 28/58 25/26 68
```

## Two endings

Use the table below. Each row specifies the earlier splits after exchanging 9 and A if necessary. A **direct** answer in this table uses a threshold-four test on all eleven vertices. A **strong** answer [strongly withdraws](late213.md#stronger-withdrawal) 0 and 1.

| Earlier splits | On 17 | On 68 |
| --- | --- | --- |
| None | 19 and continue below | [5A and its continuation](last59.md) |
| 0A/09 | 19 and continue below | 5A direct after exchanging 9 and A |
| 19/1A | 5A direct | 5A direct |
| 09/0A 19/1A | 2A direct | 2A direct |
| 09/0A 1A/19 | 45 strong | 35 strong |

After 17/19 with no earlier split use the following exceptions.

* On 09, 29, 58 or 89 take 1A and ordinarily withdraw 9 and A.
* On 25 or 57 take 49 and on 79 take 45. In these three cases strongly withdraw 0 and 1.

For every other red move after 17/19, and for every red move after 17/19 with the earlier split 0A/09, use the direct reply search in `next78`. It accepts a threshold-four or threshold-two test on all eleven vertices.

## Verification

Run the [reader](first78.cpp) in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 first78.cpp -o "$work/check"
"$work/check"
```

Use [the bounded open cache and ordinary recursion](row46.md#verification) for the ordinary withdrawals. Clear the open cache before using [the stronger recursion](late213.md#verification) for the five strong withdrawals. Each reuse requires equality of the complete open key.

Two independent checks expand the earlier splits. Run `python3 -B audit19.py` for the [orbit lists and 99 transpositions](audit19.py), and `python3 -B audit78.py` for the [three continuation tables](audit78.py). The latter expands the tables into 235 positions and checks 6,471 ordinary exits for availability and compatibility, 406 transitions to the listed terminal classes and 457 transfers modulo isomorphism. The recursive C++ checks are still required.

One run gave 215 ordinary withdrawals, 68 direct tests and five strong withdrawals, with 2,446,478 open misses, 5,876,465 calls and 888,594 fixed replies.
