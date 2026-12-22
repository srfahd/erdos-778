# Two interruptions of the star in odd order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) with red degree minus blue degree at each vertex. A spoke is an edge at the chosen center. Call a red move between two leaves an interruption if any spoke is free at that time. The [even-order argument](two_even.md) treats the other parity.

**Theorem.** For every odd order $n$ at least nine Bob can select an endpoint $x$ of the first red edge and win against all play in which at most two red edges avoid $x$ while a spoke at $x$ is still available. After the last spoke there is no restriction on Alice.

## Two ways of closing the star

Write $F$ for maximum plus minimum. All final scores are even. Let $m=n-1$ be the number of leaves. Say a leaf game has signed symmetry if a permutation preserves the free graph and reverses the signed score vector on all the leaves. Bob moving first in such a game can force $F$ at most zero. If Red moving second could force a strict win, Red could also force it moving first by stealing the strategy with a spare move. Signed symmetry would give Blue a strict win moving second, a contradiction.

We use a final exchange. If Bob moving first can force $F$ at most zero on a board of at least two moves, he can also avoid an all-zero final vector. With two moves left on an even board, or three left on an odd board, it is Bob's turn. If some legal completion gives all zeros, take the unique red move in that completion as blue. Every subsequent completion exchanges colors on two distinct edges, so relative to zero the final scores include plus two and minus two, with no greater absolute values. If an all-zero ending is impossible keep the original strategy. Thus on leaves of even final scores Bob also guarantees a score at most minus two. This covers the center whenever its score is at most two.

After the second interruption Bob will use one of the following endings. Spokes left at this point are even in number and positive in count. The center has score zero.

* **Single.** Answer with one blue leaf edge. Schedule the remaining spokes in split pairs. The certificate requires signed symmetry on the leaves for every completion of the planned splits. When the intended last blue spoke $xu$ is reached, consider the game on the leaves after completing the split. If Bob wins it with Alice next, finish the split. The center is zero. Otherwise Alice moving first can force $F$ at least two there. By signed symmetry Bob starting on the leaves can force $F$ at most minus two there. Start now, conceding $xu$ to red. This raises only the leaf score of $u$ by two. Changing any one coordinate by two increases $F$ by at most two on a set of at least two vertices. Thus Bob can force $F$ at most zero in the resulting game on the leaves. Apply the final exchange to this resulting game. The center has score two and is covered. Concession of $xu$ can use the [spare move simulation](adaptive.md#1-a-stronger-game), as the required upper bounds on $F$ and on the minimum are preserved by decreasing scores.
* **Double.** Specify two blue leaf edges and two spokes intended for red. Play the first blue edge now. Split all remaining spokes outside the two designated spokes. When Alice takes the first designated spoke, take the second blue leaf edge. If Alice takes the other designated spoke with further split pairs remaining, Bob opens a pair in blue and its other member becomes the red singleton. Repeat as necessary. Thus the intended two spokes are red and all pairs split. The last spoke is red, so Bob starts on the leaves. Every allowed orientation gives signed symmetry by the certificate. Apply the first-player argument and final exchange. Again the center has score two.

In both endings there are at most five occupied leaf edges before starting independent leaf play. The final exchange therefore has enough moves. No red interruption is allowed under the hypothesis after the second one.

## The first interruption

Answer red spokes by blue spokes until interrupted. There are $j$ positive and $j$ negative leaves before the first interruption, $j$ at least one, and a positive even number of untouched spokes. A plus or minus denotes a spoke color and $o$ an undecided one. On the first red leaf edge 01 play a disjoint blue leaf edge 23.

* After `++` or `--` take two opposite signs, giving `++--` or `--++`.
* After `+-` take another mixed pair, giving `+-+-`. If only one of each sign exists take two fresh leaves instead, giving `+-oo`.
* After `+o` or `-o` take a leaf of the opposite decided sign and a fresh leaf, giving `+o-o` or `-o+o`.
* After `oo` take a mixed pair, giving `oo+-`.

When there are two undecided leaves among the four, split their spokes with one another. Split all other undecided spokes outside the four in pairs. Before a second interruption these rules preserve this list of seven types, up to exchanges within either edge. All signs outside the four balance. When no further interruption occurs, every completion of the intended pairs gives opposite scores at corresponding endpoints of the first two occupied edges. The untouched leaves are also balanced by opposite signs. Use the single ending's last-spoke decision even if there has been only one interruption or none. If Bob concedes the last spoke and starts on the leaves, the simulation from then on already permits arbitrary red moves. No advance knowledge of a later interruption is needed. The pairs scheduled before the second interruption can be replaced when it occurs, since each unfinished pair is wholly unplayed.

## Verification and arbitrary size

For a second interruption the program [two_odd.py](two_odd.py) (using only the split and orientation iterators and the edge function from [two_even.py](two_even.py)) checks all 468 red choices across the signed templates of size eight and all 1,075 across those of size ten. It selects a single or double ending and verifies the signed symmetry for every orientation of every proposed split. In the two sizes respectively it uses 136 and 246 double endings. Only vertices incident to a played leaf edge enter the automorphism search. The remaining signs are of magnitude one and their sum is zero since both the entire and the active vectors sum to zero. They can therefore be matched in opposite pairs.

For $m$ at least twelve, set aside an outside pair of already determined opposite signs or a pair of untouched leaves, avoiding all endpoints of the first three leaf edges. Keep at least two untouched leaves overall. This is possible since at least six outside leaves avoid the ends of the second interruption. If both signs are represented among these leaves take one of each. Otherwise their signed imbalance is at most two, and at least four of the six are untouched. Repeat down to ten leaves. All set-aside untouched pairs are scheduled as split spoke pairs. For either ending every certified signed symmetry extends by transposing each set-aside pair. No occupied leaf edge touches such a pair and no leaf is physically removed from play.

Run `python3 -B two_odd.py` from the repository root with assertions enabled.
