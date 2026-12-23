# Four possible defects require unmatched triples

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the four-center theorem](fourinner.md), including four possible defect vertices. The active graph is bipartite with these vertices as centers and the others called rows.

**Theorem.** There is a set of three centers on which the numbers of positive and negative rows with exactly this neighborhood differ.

Suppose all four types are balanced. There is at least one pair of opposite degree-three rows by [the even-degree exclusion](evendone.md). By [the no-full-row exclusion](matched3.md) there is at least one row of degree four and by [the matching corollary](matchedfour.md) all such rows are neutral.

Use the main board of [the neutral-row proof](neutralfour.md), with the degree-three rows retained as well. Reduce the degree-two rows to stubs, keeping one at each center where their number is odd. Order the centers $0,1,2,3$ by their initial scores $c_i$. Write
```math
 s=(n_0,n_1,n_2,n_3,t),
```
where $n_i$ is the number of opposite pairs of rows missing center $i$ and $t$ is the number of neutral full rows. Thus a stub is present at $i$ precisely when $c_i-t$ is odd.

We have two guarantees on the main board. Write $a,b$ for the final minimum and maximum on the centers and retained rows. The strict test requires $a+b\le-2$ with $a\le-2$, and if $a=-2$ all rows must finish at zero. The heavy test also requires $a\le-4$.

* Bob second can force the strict test by a strategy $S$.
* Alice second can prevent the heavy test by a strategy $T$.

Indeed the omitted rows finish between minus two and two, and a light outcome on the original board has its only negative score at a center. Both conclusions follow by [split-pair projection](contraction.md#removing-pairs). At any time, two rows with equal remaining supports and opposite scores may be omitted together by splitting their two moves at each available center. This preserves $S$ because a minimum in those rows cannot support strictness. It also preserves the ability of $T$ to prevent a strict outcome with minimum at most minus six, since all row scores lie between minus four and four.

## Initial tests

The number of moves at each column $i$ on the main board is
```math
 d_i=2\sum_{j\ne i} n_j+t+((c_i-t)\bmod 2).
```
It is positive. We have $-d_i\le c_i\le d_i-2$ as in [the prescribed-color comparison](matched3.md#the-reduced-board). Indeed $S$ and $T$ can be run together by the exact spare move to realize either color at any prescribed move in a light outcome.

We also have $-4\le c_i\le 2$. Split pairs of moves at each column independently, leaving just the odd stubs. Compare the projected strategies on these stubs, using the spare move to prescribe either color on any one stub, or compare the guarantees directly if none remain. They give the same final center values, possibly with different row values in the two extensions. If some center were at most minus six, the strict outcome of $S$ would imply a heavy outcome in the extension for $T$, since all rows in either extension lie between minus four and four. Thus every center is at least minus four and strictness implies every center is at most two. The initial bound follows by prescribing both colors separately.

Keep $u=t\bmod 2$ full rows and omit all opposite pairs. Test $S$ and the weakened guarantee of $T$ on this board. Then test $S$ retaining one opposite pair of each possible type in turn. The function `screen` in [the reader](matchedmix.py) gives the same table for both parities.

| $c$ | Possible $i$ with $n_i>0$ |
| --- | --- |
| $(-4,-2,2,2)$ | 2, 3 |
| $(-4,-1,1,2)$ | 0, 3 |
| $(-4,0,0,2)$ | 0, 3 |
| $(-4,0,1,1)$ | 0, 1, 2, 3 |
| $(-3,-3,2,2)$ | 2, 3 |

In the first and last cases Bob first splits the moves at 0 and 1 within each row. Split their stubs together if present and split the remaining moves separately at columns 2 and 3. Every row finishes at most at two and the first two columns have sum minus six. This forces the heavy test, impossible.

## A necessary lower bound from Bob first

In the three middle cases put $C=(c_1,c_2,c_3)$. Bob plays first at column 0 until it fills. He prefers positive rows, then full rows, then any available move there. Alice must answer at 0. Otherwise Bob takes one more move at 0 and pairs the rest in this column, giving it score minus six. He pairs separately at each of the other three columns leaving at most one single at each. Even with the red departure and one further unpaired red, each such column finishes at most at four. Bob can guarantee at least one blue per pair by responding to a new pair with its mate and playing freely otherwise. This forces the heavy test.

Thus column 0 finishes at minus four on a red move. Use [the three-column game](matched3.md#games-on-the-other-three-columns). Any row still able to finish at four requires all its remaining moves to be red. A positive row with a red at 0 gives a pair. A full row with a red at 0 or a positive row missing 0 gives a triple. Let $k,l$ be the numbers of such pairs and triples. Put
```math
 p=n_1+n_2+n_3,\qquad
 L=n_0+\lfloor(p+t)/2\rfloor,\qquad
 J=L+\lfloor p/2\rfloor.
```
Since Bob took the first positive position and the first position in their union with the full rows whenever possible, $k\le\lfloor p/2\rfloor$, $k+l\le L$ and $2k+l\le J$.

The function `first_blue` checks the following necessary conditions. It uses `tail` from [the earlier reader](matched3.py) with Bob moving first.

* For $C=(-1,1,2)$ and $(0,0,2)$ we must have $J\ge7$. Here the only possible pairs are on columns 1 and 2. All 16 lists with $2k+l<7$ give a heavy win to Bob.
* For $C=(0,1,1)$ we must have $J\ge8$ or $L\ge7$ or $n_1\ge3$. There are 67 lists with $2k+l<8$, $l<7$ and fewer than three pairs on columns 2 and 3. Bob wins them all. A pair on 2 and 3 requires a positive row missing column 1.

## Finite coverage for the strict test

For the rest of the proof we need only $S$. We can decrease any $n_i$ and decrease $t$ by any even number by omitting rows in opposite pairs. Cap each $n_i$ at eight and cap $t$ at sixteen if even or seventeen if odd. The necessary conditions just obtained still hold after capping. If a coordinate was reduced then already $J\ge8$ on the capped vector. The degree inequalities also persist since any column whose count decreases still has at least sixteen moves. The number of stubs at each column is unchanged.

For each of the following six cases `covers` enumerates the capped vectors satisfying the degree bounds, allowed types, positive number of opposite pairs and necessary lower bound. Every such vector dominates at least one board in `CERTIFICATES` coordinate by coordinate with the same parity of $t$. The third column of the table counts the vectors, and the fourth the smaller boards to check.

| $C$ | $u$ | Vectors | Boards |
| --- | ---: | ---: | ---: |
| $(-1,1,2)$ | 0 | 572 | 6 |
| $(-1,1,2)$ | 1 | 639 | 5 |
| $(0,0,2)$ | 0 | 572 | 11 |
| $(0,0,2)$ | 1 | 639 | 14 |
| $(0,1,1)$ | 0 | 51,973 | 15 |
| $(0,1,1)$ | 1 | 58,406 | 18 |

## Alice's strategy on the smaller boards

On each board Alice starts. The recursion `safe` proves that she can defeat the strict test. As long as both players have stayed at 0 the scores of the columns are unchanged at the start of her turn. At such a turn she has two options.

* Pair the remaining moves at 0 and start the three-column game. Track the positive rows missing 0 and all rows already giving pairs or triples as above. Treat everything else as singles, splitting identical singles in pairs. Additional rows reaching four can only help Alice since all rows finish at least at minus four. A win for Alice here means the minimum plus the maximum is nonnegative.
* Play at 0 in a fresh positive or neutral row. Try every blue reply. Recurse on replies at 0. For a blue departure use the next test.

After a departure Alice is to move. The function `departure` projects away opposite pairs with equal supports. Rows whose current score plus or minus their remaining degree stays in $[-2,2]$ may also be reduced to singles, splitting identical singles in pairs. These reductions preserve the necessity of the strict test on the retained board. If needed, the reader instead retains one additional zero row with two free moves or one additional pair of opposite rows. A single projection on which Bob fails is enough to rule out the reply.

The [C++ reader](matchedmix.cpp) evaluates these projections by minimax. A row is stored by its current score $v$ and a mask of $d$ remaining positions. Completed zero rows are discarded. The following simplification controls the size of the recursion.

If any $|v|>d$, a finish with all rows zero is impossible. The strict test now requires a minimum at most minus four. Only row extremes of magnitude four matter, since all intervening scores are between minus two and two. Thus a row unable to affect either extreme is reduced to singles. After a row finishes at minus four the remaining rows matter only for a possible plus four. After a row finishes at four all rows can be dropped, since success requires a center at most minus six. A dummy completed row records the case, scoring four if achieved, otherwise minus four if achieved, otherwise two. The last choice records the impossibility of all zero rows without affecting heavy outcomes.

Whenever two identical singles arise they are split and removed. This is valid for either player at either turn. Follow a winning strategy on the reduced board, answer any interruption in a removed pair by its mate and split any remaining pairs after the reduced board fills. The tracked test is unaffected. The cache stores the entire state including the player to move and the sorted row codes. A nonzero leading marker distinguishes lengths, and hash collisions can only replace entries.

Every smaller board gives a win for Alice, contradicting $S$. This proves the theorem.

## Running the checks

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 matchedmix.cpp -o "$work/check"
python3 matchedmix.py "$work/check"
```
The output begins with `blue 16 16 67`, gives the six rows above and ends with `582 3543 1336 3243325`. These counts record states in `safe`, states in `departure`, distinct projected tests and C++ cache misses including recomputations.
