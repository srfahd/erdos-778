# Three moves on the two marked stars in T

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In the [triangle game T](sixteen.md), call an edge at 0 or 1 a spoke. **Bob wins if the first three red moves are spokes.** They can use either center in any order. Alice may play anywhere from her fourth move onward. Under the strategy below, any loss therefore requires an earlier interruption.

## The strategy

By symmetry Alice opens 03. Bob chooses 04. In the table, a slash separates a red move from its blue reply. Names of fresh leaves can be chosen as needed.

| Round two | Round three | Result |
| --- | --- | --- |
| 05/06 | 07/08, 14/16, 13/16, 17/14 | Win |
| 13/14 | 05/46 | Win |
| 15/14 | 05/46, 06/47 | Win |
| 14/13 | 05/06 | Continue below |

These four second red moves exhaust the possibilities. In the first row the new red neighbors 3 and 5 are interchangeable, as are 4 and 6. In the second row the stars are interchangeable. In the third row one can exchange the centers while exchanging 3 with 5. In the last row the two centers can be exchanged freely, and all their remaining neighbors are interchangeable.

After the last row, the only nonzero scores are two on 0 and 1, one on 5 and minus one on 6. The leaves 2, 3 and 4 are interchangeable, since all their edges to both centers are gone and their scores are zero. The leaves 7, 8 and 9 are interchangeable as well. Bob wins after each of the following fourth rounds.

| Fourth red move | Blue reply |
| --- | --- |
| 16 | 15 |
| 15, 25, 57, 78, 27, 23 | 16 |
| 17 | 18 |
| 07 | 08 |
| 26 | 37 |
| 56, 67 | 23 |

These are all twelve types. There are four spoke types. Between leaves the two interchangeable groups give two internal types and one crossing type. Each group can be joined to either 5 or 6, and the edge 56 is also free.

## Verification

Run the [search](twostars.cpp) with assertions enabled in the repository directory.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra twostars.cpp -o "$work/twostars"
"$work/twostars"
```

There are seven winning positions after round three and twelve after round four. Each input sequence starts at the triangle and is checked edge by edge. The search accepts only if a threshold-three commitment succeeds or every legal red move has a legal blue reply leading to acceptance. In the latter test it first tries to commit immediately, then explores further play with increasing allowances for the number of calls per reply. Effort limits, move ordering, checks of red counterplay and other rejection tests cannot certify success.

At a position with scores $d_i$ and remaining degrees $f_i$, the demand for a ceiling of three is $(f_i+d_i-3)/2$. An individual target adds three to its demand. A pair replaces its two demands by their sum plus five, charging any remaining internal edge to red and splitting parallel crossings as in the [joint proof](joint.md). These commitments imply the comparison. In either case the resulting demands must pass the fixed solver in [make_joint.cpp](make_joint.cpp). Open keys store all ten demands and all 45 free-edge flags under the same permutation. Each demand starts at two or three and decreases by at most nine. The fixed solver uses its own table. After simplification and the nonnegative slack test, each retained fixed demand is between one and four, so its double and one single flag fit in four bits. Reuse requires equality of both key words, and a positive open result is recorded only after the required verification. Induction on the remaining moves proves the result.
