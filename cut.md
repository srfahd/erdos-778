# No immediate pair withdrawal at a center of score four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Take [the signed positions](high17.md) $U_k$ for $0\le k\le5$. There are eleven vertices. The center has score four. Its leaves include $k$ positives of score one and $k$ negatives of score minus one, with their spokes occupied. The remaining leaves are fresh, of score zero. All other edges are free. Bob plays first. The case $k=0$ is included for the statement here.

**Theorem.** No winning strategy for Bob can name a pair immediately after his first move and maintain both guarantees below against every continuation.

* The final sum on the two named vertices is nonpositive.
* At every other leaf the sum of the signed contributions from the two edges joining that leaf to the pair is nonpositive, including any such edges already played.

The second guarantee is needed only for a pair of leaves. It imposes no bound on the center. This extends [the obstruction after an interruption](withdraw17.md) to an earlier decision in the star method. In particular it applies even to $U_4,U_5$, which Bob wins by other means.

## Forcing the crossing edges

A pair containing the center starts with sum at least three. After Bob's first move the sum is still positive. From then on Alice always takes an edge of maximum remaining incidence at the pair. Every following blue edge has at most as many incidences as that red edge. Thus Bob cannot make the final sum nonpositive.

For a pair of leaves, call the two crossings to each of the other eight leaves a row. Any red opening of an untouched row forces the other edge blue immediately. Otherwise Alice could make both red, violating the second guarantee. Open all untouched rows in turn. If Bob's first move was in a row, take its mate last. Alice can arrange four red incidences at each named vertex even with one orientation prescribed. Thus the rows add zero at every vertex.

It is now as if Bob were to open the remaining game. If his first move was outside the rows, use that move as the opening. The remaining game consists of the nine survivors, the internal edge of the pair and any free spokes to its members.

## On the nine survivors

Write $(p,q,c)$ for the game on the center of score $c$, with $p$ positive and $q$ negative leaves, and the same spoke convention. The table gives Alice strategies achieving center score at least four and all other scores at least minus two. Use only feasible pair types, writing P, N and F for a positive, negative and fresh leaf. In the last line the center has one or more fresh spokes on the nine.

| Pair | Game | First player on the nine |
| --- | --- | --- |
| PP | $(k-2,k,4)$ | Alice |
| PN | $(k-1,k-1,4)$ | Alice |
| FF | $(k,k,4)$ | Alice |
| NN | $(k,k-2,4)$ | Bob |
| PF | $(k-1,k,5)$ | Bob |
| NF | $(k,k-1,5)$ | Bob |
| NF | $(k,k-1,3)$ | Alice |

Here is how to use the table. Throughout, the two named leaves individually finish at least at minus two. Each had initial score at least minus one, and only a fresh leaf has two remaining incidences.

* **PP and PN.** Bob must open with the internal edge. Otherwise Alice takes it, making the final sum positive.
* **FF.** If Bob opens with the internal edge, Alice starts on the nine and splits the two exterior spokes, replying to either by its mate. If Bob opens with a spoke to a named leaf, Alice takes the other and Bob must take the internal edge. This also leaves Alice first on the nine. An opening on the nine lets Alice take the internal edge and split the two spokes, violating the sum guarantee.
* **NN.** Use the second-player strategy on the nine. The internal edge is immaterial. Treat it as a pass if taken by Bob.
* **PF.** Bob must open with the internal edge, since otherwise Alice can take it and even giving the remaining spoke to Bob leaves a positive sum. Alice then takes the spoke.
* **NF.** If Bob opens with the spoke to the fresh member, leave the internal edge immaterial as for NN. Use the last line. Otherwise Alice takes that spoke. Bob has to take the internal edge if still free. Thus use the line with center five, with Bob's first move on the nine already made if he opened there.

These interleavings use the [spare move rule](adaptive.md#1-a-stronger-game), now with red as the benefiting color. For NN an internal opening by Bob is already a pass. If a pair to be split must be opened by Alice after the nine fills, she takes one edge and Bob takes the other. The guarantees on the nine and the lower bounds on the named leaves give a strict red win.

## Verification

Run the [checker](cut.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 cut.cpp -o "$work/check"
"$work/check"
```

When Alice starts, take a fresh spoke if one exists and otherwise an edge joining two positive leaves. For this choice label the positive leaves first, then the negatives, then the fresh leaves. Subtract the desired final floor from each current score and run [the fixed-margin reader](replay15.cpp) with colors interchanged. A blue move consumes a unit of margin at each endpoint and a red move restores a unit. The recursion must handle every blue move. One run gave 30 tests and 13,892,192 fixed replies.
