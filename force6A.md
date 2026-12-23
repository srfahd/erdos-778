# A forced round after the long path through 4A

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [eleven-vertex game after 38](after49.md) play
```text
9A/56 57/36 46/35 38/49 4A/39 3A/59 5A
```
so Bob moves next. This is the second long exception in that reduction.

**Proposition.** Bob wins. His unique winning move is 6A. After that every red move except 69 loses to an immediate threshold-four reply. After 69 take 0A.

## Removing 1 and 2

If Bob misses 6A, Alice takes it. Withdraw vertices 1 and 2. They initially have score two each and identical free neighborhoods. Bob's intervening move can cost one point to their sum, with at most one further point lost on an unmatched link. More precisely, for each other vertex split its two edges to the pair whenever both are available. Keep each single remaining link as a one-ended move at its other endpoint. The pair finishes with sum at least two.

It now suffices to win strictly on the remaining nine. If the overall maximum and minimum are in different parts, the maximum dominates the maximum on the part containing the minimum. The pair responses and the strategy on nine can be interleaved by [the usual simulation](joint.md#3-operations-used-in-the-certificate), with Alice as responder and extra red moves harmless.

The [reader](force6A.cpp) now uses **blue minus red** on the nine, with Bob to play. For $t=4$ or $6$ Alice can commit to finishing at most $-t$ at one vertex and at most $t-2$ everywhere else. This suffices. Subtract the current scores from these ceilings to obtain margins for the [fixed reader](replay15.cpp). Bob decreases the margins and Alice increases them. The scores encode all single moves by parity, also after replacing them by margins since the ceilings are even.

If there is no immediate commitment, try every blue move and seek a red reply leading to a win, trying immediate commitments first. Check the extremes directly if the last move is blue. The cache uses every score and free edge under a common permutation.

## If Bob takes 6A

On each red move except 69 Bob has an immediate reply committing to the [threshold-four goal](freshrow.md#verification) on the full eleven. This part uses red minus blue.

On 69 Bob takes 0A. Vertices 6 and A now have scores minus two and two respectively. Their common free neighborhood is $`\{1,2,7,8\}`$, with no other free incidences. Withdraw them and split the two links to each of their four neighbors. Their sum remains zero. The remaining nine form a game with Alice to move, without single moves. Bob wins there by the [open reader](freshrow.md#verification), allowing thresholds four and two. The open cache is cleared before this test.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 force6A.cpp -o "$work/check"
"$work/check"
```
The reader checks 34 wins for Alice and 33 for Bob. One run used 17,464 open entries on nine vertices, 136,585 calls and 5,894 fixed replies before the last test. That test used 239,437 open entries and 2,082,959 calls, bringing the fixed reply total to 31,263.
