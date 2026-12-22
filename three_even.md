# Three interruptions in even order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem for [Erdős 778(iii)](https://www.erdosproblems.com/778).** For every even order n at least ten, Bob can select an endpoint x of the first red edge and win against all play in which at most three red edges avoid x while a spoke at x is available. Play after the star fills is unrestricted.

Use the signed score and the [comparison up to one edge](two_even.md#A-comparison-up-to-one-edge). The new state variable is the number d of red interruptions minus the number of blue edges played between leaves. Immediately before a red turn d is zero or one and the center has score -d. Bob can take a spoke in answer to an interruption and play the corresponding leaf edge on a later turn. He never leaves fewer than d+1 spokes. The calculation below verifies that this suffices.

## Why a withdrawal can help

Suppose the intended spoke signs on leaves 0 through 4 are +,-,-,+,+, and the remaining leaves are balanced by opposite signs. Play 01/23 and then 13/14. If the star ends now the permutation exchanging 0 with 2 and 1 with 3, fixing 4 and exchanging the remaining opposite pairs supplies the one-edge certificate. It moves the endpoint 1 of 14 to 3. But after the third red interruption 34 none of the immediate blue replies gives such a certificate, even allowing a different permutation. For nine leaves this last claim is a small optional check in [obstruction3.py](obstruction3.py). Answer 04. Now 1 and 4 have scores zero, their internal edge is occupied and they have the same occupied outside neighbors 0,3. Withdraw them and split the two crossing edges to each common free neighbor. On the survivors 2 and 3 have opposite scores and the only occupied leaf edge is 23. Fix 0 with score one and exchange every opposite pair.

Here is why adding more pairs of opposite signs does not help the direct test. Form the multiset $P$ of pairs (degree in the occupied graph, score) and the analogous $Q$ with negated scores. In the first certificate the size of the multiset difference $P-Q$ is at most one since only one score fails to reverse. In the second it is at most two. If there are two excess entries, their degrees are consecutive, since moving an edge endpoint while preserving the degree multiset must interchange two consecutive degrees. For 29 replies the excess has size greater than two, and for the other two its degrees are zero and three. Nine vertices represent every reply, since outside the five special leaves only two representatives of either sign can be used. Further opposite pairs cancel in these counts. Run `python3 -B obstruction3.py` to check them.

## Terminal positions

Bob answers the first red spoke with another spoke. His later actions guarantee that Alice takes the last spoke when d=0. The center ends at one. Among the leaves the scores sum to one and Bob plays first. Retire zero or more pairs of sum zero, with occupied internal edge and identical occupied neighbor sets outside the pair. Split the two crossing edges at each common free neighbor. The remaining leaf game has at least three vertices, and the sum of its scores is still one. Apply the comparison up to one edge of two_even.md. The permutation and score identities are checked on this game. All final scores are odd and at least one surviving leaf has score at most minus one. This covers the center. All the retired pairs have sum zero. Use the usual spare move simulation to play the surviving game and the split pairs together. Decreasing any actual scores preserves the comparison.

## A finite check valid without an upper bound on order

Call a leaf active if it meets an occupied edge between leaves. Store the complete graph of these occupied edges, all active scores and the status of each active spoke. Outside the active set only three classes occur. Let p and q count positive and negative leaves and f count untouched leaves. Store the difference p-q exactly. Retain at most two opposite pairs among these signs, and retain every excess leaf on the larger side. Replace f by 0,1,2 or 3, keeping parity and leaving at least two whenever possible. A retained count of two opposite pairs represents that many or more. A retained f of two or three represents that count plus any number of further pairs.

All red actions occur among the representatives since no move touches more than two leaves. Bob chooses only moves on represented leaves. All omitted leaves can be relabeled within their classes, and a representative can be chosen anew each round. If the clipped board has just one free spoke, there is no hidden fresh pair. Thus Alice's terminal move in the calculation really completes the star. At that point still hidden opposite pairs can just be transposed in the terminal comparison. They are untouched by every occupied leaf edge and are common free neighbors of each retired pair.

For clarity, suppose a red move and a blue answer are made on the retained board. Compute the resulting counts before clipping again. If the previous position could have contained further opposite pairs, allow every number of retained opposite pairs from the resulting clipped value through two. Otherwise use only that value. If further untouched pairs were possible, allow every retained f from the new value up to two or three of the same parity, stepping by two. Otherwise again use only the computed clipped value. The two ranges are combined independently. This covers every actual successor since omitted leaves were undisturbed. Discard a type of fewer than nine leaves only if neither count could conceal any further pair. The checker requires all remaining outcomes to pass for the same blue move.

A transition returning to the exact same type, including d and the remaining allowance of interruptions, is valid by induction on the number of actual unplayed edges. Even this transition consumes two real edges. Other repeated positive states are used only after they have been checked. The initial states have one or more opposite pairs and a positive odd number of untouched leaves, with no active leaf. They give exactly the three possibilities (1,3), (2,1) and (2,3) after clipping and excluding fewer than nine leaves without hidden pairs.

The argument applies to any fixed bound on interruptions once the associated finite states are verified. Bounding interruptions bounds the active set. In particular with three there are at most twelve active leaves. The difference p-q is bounded since at each red turn the center has score zero or minus one and every played spoke outside the inactive set is at an active leaf.

## Reproduction

With $r$ active leaves and $d$ pending replies, $r\le12-2d$. At a red turn at most $r+d$ inactive leaves remain after cancelling opposite signed pairs and ignoring untouched ones. Thus at most $2r+d+7\le31$ leaves are represented, including at most four balanced leaves and three untouched ones. No new vertex is needed within the two moves before clipping again.

Compile [three_even.cpp](three_even.cpp) with C++17 and assertions enabled, for example
```sh
c++ -std=c++17 -O3 -Wall -Wextra three_even.cpp -o /tmp/three_even
/tmp/three_even
```
The standalone computation checked 4,651,475 calls, 1,427,082 calls to the symmetry test and 2,022,191 stored positions. The signed isomorphism search uses degree counts for pruning only. Every accepted map is checked by matching all the active scores and adjacencies to the proposed target and matching the isolated score counts separately.
