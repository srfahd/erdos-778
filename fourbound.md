# Bounding the number of positive full rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the hypotheses and conclusions of [the four-center theorem](fourinner.md), with four possible defect vertices. The vertices in the other part of the active graph are rows. Call a degree-four row full. Let $p$ count the full rows of score two and $q$ the full rows of score minus two. The other full rows have score zero.

**Theorem.** If $q\le p+2$, then $p\le2$. For $p=2$ only four sorted center vectors are possible,
```math
 (-4,0,0,2),\ (-3,0,0,1),\ (-2,0,0,0),\ (-1,-1,0,0).
```
There is no restriction on the number, signs or supports of degree-three rows in the hypothesis apart from the residual-game assumptions.

## A weaker strict test

Suppose $q\le p+2$ and $p>0$. Work on the main board after reducing degree-two rows to stubs. The centers have sum minus two. Bob second has a strategy $S$ forcing strictness, and Bob first cannot force a heavy win. All rows finish between minus six and six. Hence the sorted initial center scores $c=(z,x,y,w)$ lie between minus six and four by [the center bound](evenfour.md#bounding-the-center-scores). That argument uses only the range of row scores and the two strategy guarantees.

Consider the following weaker test on a subset of the rows. Include an extra fixed score of minus four and require the sum of the minimum and maximum to be at most minus two. Bob second must force this test after these operations.

1. Remove all rows of degree three and all neutral full rows, replacing their moves by singles at their respective columns. Their scores stay at least minus four.
2. Remove opposite pairs of full rows with identical free supports by splitting a pair of moves at each common column. Such rows finish with opposite scores, so neither can supply a minimum for strictness. This operation works even with the extra fixed score.
3. Split any identical singles in pairs. A column with an odd number of singles retains one stub.

These operations follow from [split-pair projection](contraction.md#removing-pairs). They are also available after any even prefix under $S$.

For this **weaker test** one may add negative full rows until their number is $p+2$. Each new row can finish at most at two, so its score can never spoil success. At every column add the corresponding single positions, adjusting the final number of stubs to have the original parity of the number of free moves there. More explicitly, if there was a stub, use it for the next new position. If there was no stub, add the new position and a stub together, splitting them whenever played. Thus the original strategy still works by interleaving with these split pairs. This augmentation is used only to test $S$, never to construct a first-player win on the original board.

## Initial tests

The [reader](fourbound.py) uses the weaker test with two negative full rows in addition to $k$ opposite pairs of full rows, for $0\le k\le\min(p,3)$. Stubs occur in the columns of odd score. It skips $k\ge2$ if $z<-4$. From 53 sorted vectors of the required sum, 33 pass $k=0$ and 25 pass both first tests. Among the latter are exactly fifteen with $z<-4$. They consist of
```math
 (-6,-4,4,4),\ (-6,-3,3,4),\ (-5,-5,4,4)
```
and the twelve vectors in the [table for even rows](evenfour.md#the-remaining-triples). The ten other vectors have $z\ge-4$. Just the four in the theorem pass $k=2$, and none pass $k=3$.

## Excluding all fifteen lower vectors

For the three displayed lower vectors, on the **original** main board Bob first pairs the two moves at 0 and 1 in every full row of score two. Every row thus finishes at most at four, including all triples without any such pairing. If $z+x=-10$, pair all remaining moves in those two columns together, and pair the moves separately at columns 2 and 3. If $z+x=-9$, there is an odd number of remaining moves in the first two columns. Open with one in blue, pair the others together and pair the moves separately at 2 and 3, conceding one at 2. Thus columns 0 and 1 have sum minus ten, and 2 and 3 score at most four. This gives a heavy win.

For the other twelve vectors use [the attack on column 0](evenfour.md#taking-one-column-first). All its conclusions apply. Bob attacks at 0 preferring positive full rows. The departure test uses only the bound six on the rows. Upon finishing column 0 at minus six, all rows already have upper bound four except positive full rows with a red at 0. The remaining triples game is therefore identical, including the possible earlier departure. Hence $p\ge 2R\ge18$ with $R$ taken from the table there.

Now apply [the red opening for even rows](evendone.md). Alice keeps playing at column 0 in fresh positive full rows. We give the changes needed for arbitrary rows of degree three.

* The combined-column test is unchanged. For each negative full row outside the retained list, split its two moves in the combined columns. Every omitted row then finishes at least at minus four, including the degree-three rows without restrictions on their moves. A blue reply on a degree-three row has the same effect on this test as one at a stub. Its effect on the column is included and no row need be retained for that reply. All counts used to ensure the availability of fresh positive rows use $p$ alone.
* To test two or three consecutive immediate blocks, use the weaker strict test. An immediate block is a blue move in the row just opened by Alice. After $k$ such blocks, omit the untouched positive full rows in pairs with negatives, augmenting the negatives first as above. This leaves $k+2$ negative full rows and the $k$ blocked rows. Each blocked row has score two and the two columns other than 0 and its blue column free. The first-block exclusions from the combined-column test still apply.
* The 48 two-block tests leave four possibilities, given as $(c,\text{blue columns})$,
```math
 ((-6,0,0,4),33),\quad ((-6,0,2,2),23),
```
```math
 ((-5,0,0,3),33),\quad ((-5,0,1,2),23).
```
  The twelve tests of a third immediate block all fail for Bob. For the last two additional histories the reader checks the same combined-column tests after a later departure with a surviving mark and at the end of the opening. This adds 66 successful checks.
* Consequently at most two initial blocks are followed by replies only at 0. The final count of marks and the three-column finish of [the even-row proof](evendone.md#after-the-last-positive-move-at-column-0) still apply. In the finish at minus six an extra row of degree three cannot lower the minimum. The other finishes use the combined-column test.

This contradicts $S$ for the remaining twelve vectors. Only the previously stated possibilities with $p\le2$ remain.

## Running the checks

The [C++ reader](fourbound.cpp) evaluates the weaker test by alternating minimax, with complete keys as in [the previous reader](matchedmix.cpp). The only completed row scores that can change the test are minus six, four and six. Initially scores between minus four and two can be ignored. If a completed row supplies a lower or higher extreme, enlarge that interval accordingly. Replace any row confined to this interval by singles. After a score six all rows become irrelevant, since a minimum at most minus eight must come from a center. Split identical singles as they arise.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fourbound.cpp -o "$work/check"
python3 fourbound.py "$work/check"
```
The output gives the initial counts and the surviving histories. It ends with `66` and `160 22006080` for the additional combined-column checks, projected games and C++ cache misses including recomputations.
