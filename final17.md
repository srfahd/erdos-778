# Using one edge of the nine to complete the withdrawal

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Proposition.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on seventeen vertices, Bob wins after

```text
01/02 13/14 03/23 15/45 16/12 06/56 07/05 78
```

with Bob to play. Each round lists red first. No reservations from the opening are needed.

## The reply and the splits

Bob plays **19**, with 9 fresh. Choose another fresh vertex $t$. Withdraw four pairs simultaneously, using one coordinate for the sum of red degree minus blue degree on each pair. The other coordinates are the individual scores on the nine remaining vertices, called the core.

| Pair | Vertices | Current sum |
| --- | --- | ---: |
| A | 0, 2 | −1 |
| B | 1, 9 | 0 |
| C | 3, 4 | −1 |
| D | 5, 6 | −1 |

Indeed the scores on 0 through 9 are $(2,1,-3,1,-2,-2,1,2,1,-1)$, with zero elsewhere. The only occupied edge in the core is red 78.

The type of an edge is the unordered pair of its endpoint coordinates, including repetitions. Of the 85 free edges meeting a withdrawn vertex, the only odd types are $A7$ with edge 27, $CC$ with edge 34, and $CD$ with edges 35, 36 and 46. **Reserve the free core edge $7t$** and make these two splits.

| Split | If the first edge is red | If the second edge is red |
| --- | --- | --- |
| 27 and $7t$ | $A+1$, $t-1$ | $A-1$, $t+1$ |
| 34 and 35 | $C+1$, $D-1$ | $C-1$, $D+1$ |

The entries give all nonzero changes. In particular 7 gets zero in both orientations of the first split. Pair the remaining 82 exterior edges by equal type, including 36 with 46. Either orientation of each such split changes every coordinate by zero. Bob answers any move in a split by taking its mate.

## The game on nine

Each withdrawn pair has final sum at most zero. For the core, count the opening and all 43 splits, leaving the 34 free core moves for a separate game. The resulting scores are bounded above by two at 7, one at 8 and $t$, and zero elsewhere. Exactly 78 and $7t$ are unavailable in this game. The bounds are precisely the scores of two preplayed red edges with center 7.

Bob therefore uses the [winning strategy W on nine vertices](preload.md#five-roots), giving Alice the first move on the core and treating both unavailable edges as red. This works even if the orientation of the split involving $7t$ is decided last. For the same 34 core moves the actual final scores are coordinatewise at most the scores in W. As W has even length, every red move in it receives a blue answer, so arbitrary interleaving with the splits is legal.

On the core the maximum plus the minimum is thus nonpositive by monotonicity. The same holds for each withdrawn pair by its sum bound. Taking the part containing a global maximum proves the [signed comparison](adaptive.md#1-a-stronger-game) on the full board.

## Verification

Run `python3 -B final17.py`. The [checker](final17.py) lists the 43 splits, verifies the exact partition of the 136 edges into 16 opening moves, 86 split moves and 34 moves of W, and checks all four orientations of the two mixed splits. It tests both labelings under the exchange of 0 with 3 and every ordered assignment to 6, 7, 8, 9 and $t$ among the eleven fresh labels, for 110,880 instances. The [certificate for W](preload.md) is a separate input to the proof.
