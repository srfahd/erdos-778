# Immediate withdrawal fails after the positive interruption

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [eleven-vertex games with a center of score four](high17.md). At stage k let Bob take a fresh spoke and Alice join two positive leaves. The center now has score three. Counting the signs of the spokes, there are k positive leaves, k+1 negative leaves and 9−2k fresh leaves. Each endpoint of the interruption has score two.

**Theorem.** For k equal to two, three or four, Bob cannot guarantee a win by making an arbitrary move and then immediately designating a pair subject to both of the following guarantees.

* The final score sum on the designated pair is nonpositive.
* At every other leaf the signed contribution of the two edges to the designated pair is nonpositive.

Both guarantees include the opening. The second applies only to leaves, so it leaves the center unrestricted if it survives. Bob may choose his pair after his move, play anywhere later, change targets or thresholds, and use any adaptive rule to keep the guarantees. Against every such strategy Alice wins strictly. At stage four Bob does win by [keeping all ten leaves](split17.md).

## Preparing the pair

Once the designated pair is known, Alice can preserve a positive sum by repeatedly taking a free edge of maximum incidence in the pair. Each blue answer has at most as many incidences as her move. This also applies if she can first take the free internal edge from a nonnegative sum. That adds two and the next blue answer subtracts at most one.

The center cannot belong to the pair. Even with the lowest leaf its sum before Bob's turn is at least two, and in the equality case its internal edge is already occupied. The endpoints of the red interruption cannot form the pair either. If exactly one belongs, Bob must have just claimed the other edge from the second endpoint to the pair. Otherwise Alice can claim it and violate the leaf guarantee. But this blue move leaves a nonnegative sum and a free internal edge, again impossible.

Thus the pair consists of two untouched leaves, where untouched means off the interruption. Write A for a positive leaf, B for a negative one and F for a fresh one. There are eight rows, each consisting of the two edges from a surviving leaf to the pair. All were free before Bob's move. Alice opens every still free row, forcing the other edge blue immediately by the leaf guarantee. If Bob opened one row on his first move, Alice takes the remaining edge of that row last. She can arrange four red incidences at each designated leaf even with that one prescribed orientation.

These rows contribute zero at every vertex, including each member of the pair separately. If Bob opened a row, he now plays again. Otherwise his first move still stands and it is Alice's turn. In either case one can analyze the game with the rows deleted and Bob first.

## Games on the nine

Write `G(p,q,c)` for the center of score c and eight surviving leaves with p positive and q negative spokes, all other spokes free. The first two positive leaves are joined in red, adding one to each. Apart from this edge the clique on the leaves is free. The checks below give Alice a maximum at least four and a minimum at least minus two, except that in one continuation she gets at least six and at least minus four. The designated leaves stay at least minus two in every line used.

**BB.** The internal edge cannot lower either designated score below minus two. If Bob takes it, Alice starts on `G(k,k−1,3)`. Otherwise Bob starts that game. The internal move, if he takes it later, is a pass, covered by the [spare-move argument](adaptive.md#1-a-stronger-game) with colors reversed. The [verification](counter17.cpp) checks all these cases. Starting with a blue spoke gives `G(k,k,2)` with Alice next. A first blue move between leaves has 27 labeled possibilities.

**BF.** If Bob takes the designated fresh spoke first, this again gives `G(k,k,2)` and the same internal move as BB. Otherwise Alice takes that spoke. Bob has to take the internal edge if still free. Thus the designated scores are minus two and zero, and Bob starts `G(k,k,4)`, possibly with his first move already made. Direct fixed demands give Alice the required bounds at the center and the leaves.

**AB and FF.** The pair starts at sum zero. In AB Bob must take the internal edge, leaving scores zero and minus two. Alice then starts `G(k−1,k,3)`. In FF Bob can start with one of the designated spokes, in which case Alice takes the other and Bob must take the internal edge. If he starts with the internal edge, Alice can instead reserve the two spokes as a split, answering the first blue one with its mate. Starting in the nine would allow Alice to take the internal edge. The two designated scores finish at zero and minus two, and Alice starts `G(k,k+1,3)`. Interleaving is valid as before.

In each of these games on the nine the parameters are `G(j,j+1,3)` with j equal to two or three. Alice takes a fresh spoke, giving the center four. Direct fixed demands suffice thereafter.

**AA.** Two untouched positives exist only at stage four. Bob must take the internal edge and both designated scores become zero. Alice takes the only free spoke, giving `G(3,5,4)` with Bob next. Direct fixed demands suffice.

**AF.** Bob must take the internal edge and Alice takes the designated fresh spoke. Both designated scores are zero. At stage four this gives the same game as AA. At stage three it gives `G(2,4,4)` with Bob next. Use labels 3 through 6 for the four negative leaves and 7 and 8 for the fresh ones, with center 0.

* Unless Bob joins two negative leaves, Alice has a reply after which fixed demands suffice with the center at least four.
* If Bob joins negatives i and j with i smaller, Alice takes 07. After blue 08 she takes i8 and keeps the center at four. After any other blue choice she takes 08 and finishes with center six. In the latter case the floor sought on all other vertices drops from minus two to minus four. These fixed demands are all checked directly.

## Verification

The BB search proposes red moves. A second traversal checks their legality and examines every blue reply unless Alice can already designate the high vertex. Its cache stores the full remaining graph and scores up to relabeling and records a position only after verifying all required children. All fixed demands in the proof use the direct solver in [audit_cases.cpp](audit_cases.cpp) with colors reversed. Initial slack is score minus the required floor. Bob moves first in the fixed game. The solver checks every blue choice and needs a successful red response whenever an active demand remains. The [same reductions](strategy15.md#5-reproduction-and-checks) apply by reversing colors.

The BB counts include the internal move, one representative blue spoke and all 27 first moves between leaves. On the AF branch at stage three there are 29 first blue moves and 156 two-move blue sequences leading to the threshold six.

| k | BB verified positions | Blue replies | Red commitments |
| --- | ---: | ---: | ---: |
| 2 | 1,564,443 | 4,216,832 | 1,211,991 |
| 3 | 1,566,095 | 4,214,982 | 1,212,320 |
| 4 | 664,110 | 2,000,742 | 474,390 |

Run the following checks with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 counter17.cpp -o "$work/check"
"$work/check" 2
"$work/check" 3
"$work/check" 4
```
