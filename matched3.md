# Matching triples with no row of degree four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the four-center theorem](fourinner.md), including four possible defect vertices. The active graph is bipartite with these vertices as centers and the others called rows.

**Theorem.** If the numbers of positive and negative rows of degree three agree separately for each set of three neighbors, at least one row of degree four occurs. By [the matching corollary](matchedfour.md), any such row has initial score zero.

Suppose every row has degree two or three. There is a row of degree three by [the degree-two theorem](subdivision.md). Put the four centers in columns $0,1,2,3$ sorted by initial score. Write $c$ for their vector. For $i=0,1,2,3$ there are $n_i$ pairs of opposite rows of degree three missing column $i$. Each such pair consists of one row of initial score one and one of initial score minus one.

## The reduced board

Reduce the degree-two rows to stubs as in [the neutral-row proof](neutralfour.md). There is one stub at each center of odd score since the pairs contribute even degrees there. We again have $S$ forcing the strict test as Bob second and $T$ preventing a heavy win as Alice second. The strict test requires the maximum plus the minimum to be at most minus two. If the minimum is minus two, each retained row must finish at zero.

At each center the number $d$ of remaining moves satisfies
```math
 -d\le c_i\le d-2\quad\text{if }d>0,\qquad c_i\in\{-2,0\}\quad\text{if }d=0.
```
Indeed the [prescribed-edge comparison](projective.md#what-the-projection-preserves) gives both colors in light outcomes. Further omissions of pairs of opposite rows with equal remaining supports preserve $S$ and preserve the guarantee of $T$ against strict outcomes with minimum at most minus six.

Omit all opposite rows, leaving just the stubs. Run these two projected strategies against each other, starting either by the exact spare move, or compare the guarantees directly if there are no moves. The center scores finish between minus four and two. As each stub can be prescribed in either color, the initial center scores already lie in that range.

The [reader](matched3.py) checks these two projected guarantees on the stubs alone. It then tests $S$ retaining just one pair of each possible type in turn. The table gives all surviving vectors allowing any type and lists all indices with $n_i$ possibly positive.

| $c$ | Possible missing columns |
| --- | --- |
| $(-4,-2,2,2)$ | 2, 3 |
| $(-4,-1,1,2)$ | 0, 3 |
| $(-4,0,0,2)$ | 0, 3 |
| $(-4,0,1,1)$ | 0, 1, 2, 3 |
| $(-3,-3,2,2)$ | 2, 3 |

In the first and last cases Bob first pairs columns 0 and 1 within each row, and their stubs together if present. Pair the moves separately at columns 2 and 3. Splitting all pairs bounds the row scores by two and leaves the first two columns with sum minus six. This forces a heavy win. In the second case the degree bounds at 0 and 3 require both types. The first reader checks that keeping a pair of each already contradicts $S$.

Two cases remain. In the third case we have $n_0,n_3\ge2$ by the degree bounds at 3 and 0. In the fourth case put $N=n_1+n_2+n_3$. The degree bound at 0 requires $N\ge2$. The [three-pair reader](matched3.cpp) checks that keeping three pairs of any one type among $1,2,3$, or one of each of these three types, contradicts $S$. Thus $N\le4$.

## Games on the other three columns

In both remaining cases column 0 starts at minus four. Consider a play in which it finishes at minus four. The other three columns are now numbered locally from 0 to 2 in their original order. Every row finishes between minus four and four, and the only way to reach four is an entirely red positive row. For each such row still capable of reaching four, its remaining moves are either a triple outside column 0 or a pair after a red at column 0.

Write $m,M$ for the final extreme scores on the three other columns. Put $b=4$ if a tracked row is entirely red, and $b=-4$ otherwise. Alice seeks
```math
 \min(-4,m)+\max(b,M)\ge0.
```
If all possible rows are tracked, Bob preventing this forces a heavy win. If only some are tracked, Alice attaining it still disproves strictness.

The function `alice` evaluates this game. Pairs and triples are masks. Other moves are singles, split in pairs in each column, leaving one or none by parity. A blue on a tracked row releases its remaining positions as singles. Completing a row in red releases all remaining positions as singles. Newly identical singles can again be split. For either player this reduction is sufficient to transfer a win by answering moves in a new pair by the mate and splitting any pairs left after the reduced board fills. The terminal test is unchanged by the splits.

## Lower bounds using Bob first

Bob first plays in column 0 until it fills. While possible he chooses positive rows. Alice has to answer there. On a departure Bob takes another move in the column and pairs the rest, reaching minus six. He pairs separately at every other column, giving each score at most four, even allowing one departure and one unpaired position. This forces a heavy win.

Thus the column fills on red and Bob moves first elsewhere. At most half the positive rows touching column 0, rounded down, got a red there. The first reader checks these bounds.

* For $c=(-4,0,0,2)$, if $n_3=2$ then $n_0\ge3$. Indeed at most one pair on the first two local columns and at most two triples allow Bob to win.
* For $c=(-4,0,1,1)$, we have $n_0\ge4$. At most two pairs of arbitrary types and at most three triples allow Bob to win.

## Red openings forcing replies

Now Alice plays first against $S$. She plays at column 0 on a fresh positive row. In the third case she does this twice if $n_3\ge3$, otherwise just once. In the fourth case she does it once, on any available positive row incident to 0. We claim every blue reply to these moves must be at 0. Therefore there is a fresh choice on the second turn when requested.

The function `outgoing` checks the claim at each step. After a proposed blue elsewhere, retain just the opposite pairs touched so far. Before this blue the history consists of the first red and, when testing a second reply, a blue at column 0 of either sign and another red. In the latter test all these rows miss column 3 and each is distinct. Within each type pair up previously touched positive and negative rows as far as possible. Add untouched rows as needed to make pairs. Try a blue in any of these rows, in a stub, or in one new pair of an allowed type. In each case update the center and row scores and omit other pairs.

If two rows now have the same two available columns and opposite scores, they may be omitted together. A row of score zero with two available moves can instead be reduced to singles, since its score stays between minus two and two. Split any resulting identical singles in pairs. These reductions preserve the necessity of the strict test on the retained board. All proposed replies fail that test for Bob second.

After the forced replies, pair the remaining moves in column 0. It finishes at minus four. Alice starts on the other three columns under the same split-pair rule. In the third case one tracked pair on the first two local columns together with three triples suffices, as do two such pairs together with one triple. In the fourth case one pair of any type together with four triples suffices. The reader checks all these wins for Alice. The required triples are available because the positive rows missing column 0 are untouched. This contradicts $S$ and proves the theorem.

## Running the checks

Run with assertions enabled in the repository root.
```sh
python3 matched3.py
work=$(mktemp -d)
c++ -O3 -std=c++17 matched3.cpp -o "$work/check"
"$work/check"
```
The Python output lists the five center vectors, then `14 40 72` tests of departures and 2,178 states of the games on three columns. The C++ recursion tries every move with row symmetry and caches complete states as in [the even-row reader](evendone.cpp). All four results are zero, with 1,826,527 evaluated states in total.
