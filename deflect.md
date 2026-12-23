# A blue reply before the third contact

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and notation of the third spoke round](threebase.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $c$ scores three. Leaves 0 through 3 start at minus one, 4 through 8 at zero and 9,A,B at one. Just the spokes to 4 through 8 are free, together with the whole leaf clique. A red edge adds one to each endpoint and blue subtracts one. Bob needs a nonpositive sum of the two extremes.

**Claim.** Bob wins after
```text
39/01 19/02 09
```
in red/blue order. Use **29**. Here 9 currently scores four. Taking 12 would let Alice take 29 and bring 9 to five. By taking 29 first Bob can bring 9 to three. For example, on red 12 take 03. After 04/23 and another red 24, take 34. On the other hand, after 04/23 and red 25, take 13. The full [strategy file](deflect.txt) chooses when to move on to the last comparison based on the red replies.

## Last comparison

Every final score is even since the occupied spokes have already contributed an odd amount at each nonfresh leaf and the center has five spokes left. Use the [withdrawal rules of the fourth round](finishPP.md#finishes) with the following additional options. A pair with nonpositive sum covers a maximum there. A pair with sum at most minus six guarantees a score at most minus four, covering any remaining maximum at most four.

* The blue edge before withdrawing a pair at minus six can go from a member of that pair to any vertex. Recompute the scores and free edges immediately after taking it. The withdrawal test concerns just that resulting position.
* Instead of withdrawing a pair at minus six and then another at zero, enforce both bounds simultaneously. Keep one or both sums as extra vertices in the final game. Concede an unplayed internal edge of either pair, costing two in its sum. Split the free edges between pairs in twos. If one is left over, keep it as an edge between the two sum vertices if both are present. Otherwise charge one to each sum.
* In this simultaneous option, split both crossings from a pair to every common free neighbor outside the four vertices. For a represented sum, keep each unmatched crossing as a move between its sum vertex and the surviving endpoint. For an unrepresented sum, split its unmatched crossings with each other, conceding any last one, and charge one at every surviving endpoint of such a crossing.

These splits preserve the stated bounds by [interleaving](adaptive.md#1-a-stronger-game). In all cases require at most four at each individual vertex remaining in the final game. The two pair sums give at most eleven live coordinates including the nine individual vertices.

## Verification

Run the [independent reader](deflect.cpp) with assertions enabled and a compiler supporting unsigned 128-bit integers.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 deflect.cpp -o "$work/check"
"$work/check" < deflect.txt
```

It visits 6,779 positions, reading 120 blue moves with all possible following reds and 3,461 finishes. The reader can reuse verified positions after relabeling leaves. The [127-bit key](finishPP.md#verification) includes every leaf score and every free edge. Here the center score follows by subtraction since the sum just before a blue move is four. The [fixed game](replay15.cpp) gave 79,370,824 responses and 8,419,385 misses.

A record starts with `r` and the successive moves beyond the displayed prefix. Each edge has its smaller endpoint first in the history. Lower case a,b,c stand for 10,11,12. The second field is one of the following instructions.

* `+xy` takes the indicated blue edge and continues the tree.
* The [fourth-round instructions](finishPP.md#verification) retain their meanings. In particular `--xy` starts a finish that takes and withdraws $xy$ at minus six. The last two characters identify a further withdrawal or give `--` when absent.
* `pxty` with the same two-character suffix takes $xt$ and withdraws $xy$ at minus six.
* `mDxyij` takes $xy$ and uses the simultaneous bounds on $xy,ij$. In `zDxtyij` take $xt$ and use the same bounds on $xy,ij$. The digit $D$ is one for keeping the first sum, two for the second and three for both.

There are 208 direct withdrawals at minus six, 2,827 with the extra option `p`, 337 simultaneous finishes and 89 with one low vertex. In 3,013 of the nonsimultaneous cases another pair is withdrawn.
