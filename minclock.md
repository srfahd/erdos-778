# The exact waiting time for a low leaf

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep the [unique set of seven](minseven.md) in the mixed interruption with $az$ free. Use the same labels 0 through 6. Count a round from Bob's blue edge through Alice's red reply, starting from the next move. Ask when Bob can guarantee that one of these seven has score at most minus three just after a completed round. As before the identity of the leaf is not prescribed.

| First blue edge | Least guaranteed number of rounds |
| --- | ---: |
| 01 | 6 |
| 05, 06 or 56 | 7 |
| Outside the clique of seven | impossible |

Entries are up to permutations of 0 through 4. Indeed [the earlier recursion](minseven.md#playing-for-the-minimum) proves the upper bounds. At a score at most minus three after an Alice reply Bob can subsequently guarantee a final score at most minus four at that leaf. Thus the last line also follows from the earlier result. These statements concern the seven leaves only.

## The lower bounds

Against any of the four openings in the first two lines, Alice can keep all seven scores at least minus two after every one of the first five or six rounds respectively.

Project play onto the seven leaves. Retain every internal edge. For each leaf keep the number of free edges to the complement, including the center. Initially these numbers are five at 0 through 4, four at 5 because it has already taken part in the mixed interruption, and six at 6 because the last spoke is still free. Finally keep the ten free edges among the five positive leaves as moves with no effect on the seven. Thus all 66 choices before the opening are represented. Every projected play lifts to the real game, since individual edges in any one count have identical effects and we never use a count at zero.

On any blue move Alice must touch every leaf then below minus two in her reply. Each such leaf is at minus three. Checking just the replies meeting this condition and then continuing proves the claim. The [checker](minclock.cpp) packs the remaining rounds, scores, free edges and all counts into its key, choosing a permutation before packing. It checks all possible blue choices and needs only one successful reply to each.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 minclock.cpp -o "$work/check"
"$work/check"
```

The three digits in the first column give the number of rounds for the lower bound and the prescribed first edge. The next column should be one throughout. The final row gives cumulative counts of 50,953 stored positions, 1,052,467 blue choices with replies and 1,053,133 recursive calls.
