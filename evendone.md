# Four possible defects require a row of degree three

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the four-center theorem](fourinner.md), including four possible defect vertices. The active graph is bipartite with these vertices as centers and the others called rows.

**Theorem.** At least one row has degree three. In fact at least two do, since the total degree on the row side is even.

Suppose all rows have even degree. Use [the reduction for even rows](evenfour.md), including its final table. Work on the main board after reducing the degree-two rows to stubs. The centers are columns $0,1,2,3$ with sorted initial scores $c=(z,x,y,w)$. The rows of degree four are positive, negative or neutral according as their initial scores are $2,-2$ or zero. The first two types have the same multiplicity $p$.

There are twelve possible vectors. For each, the exclusive limit $R$ in that table gives $p\ge 2R\ge18$. Indeed all smaller values of $p$ would leave at most $R-1$ triples in the proof there. Also $z=-6$ or $-5$.

Bob second has a strategy $S$ forcing the [strict test](neutralfour.md#the-main-board-and-the-two-strategies) on this board. It requires the maximum plus the minimum to be at most minus two. If the minimum is minus two, each retained row must finish at zero. After any even number of moves following $S$, the guarantee persists. We contradict it using a different opening, this time with Alice first.

## Alice's moves and the possible replies

While any positive row has its move at column 0 available, Alice takes such a move. A positive row with just this red move played is called marked. An immediate block is a blue move in the row just marked. We show that the only possible replies under $S$ are the following.

1. An initial run of at most two immediate blocks.
2. Thereafter only moves in column 0.

A move in column 0 is also allowed from the start. In particular every positive row still available to Alice at column 0 will have all its other moves free. To prove this assertion we test a first reply outside the list, as well as ruling out some initial blocks.

Just before a blue move outside column 0 there is at least one mark. If the blue move removes the only mark, it is necessarily an immediate block and every earlier reply has also been an immediate block. Indeed each previous blue in column 0 would have preserved the new mark of its turn. All other blue moves outside column 0 leave at least one mark. These are treated by the next test.

## Combining two columns

Choose two of columns $1,2,3$ and track their sum $B$ instead of the two individual scores. Keep the scores of column 0 and the third column separately. Retain a short list of rows, keeping their moves and scores. On every negative row outside the list, both moves in the chosen columns must still be free. Pair these two moves within the row. This guarantees at least one red there when the pair splits. All omitted rows therefore finish at least at minus four. In fact the positive and neutral rows have this lower bound without any restriction.

Treat every other move outside the list as a single unit change to just one of the three tracked quantities. Pair these single moves separately by quantity, leaving at most one per quantity. The number left is determined by parity, since each final quantity is even and we know how many retained row moves affect it. These omissions use [split pairs](contraction.md#removing-pairs). Alice can play first on the remaining moves and answer any interruption in a paired move by its mate. If only paired moves are left she can split them even when she must start.

In a terminal position of this smaller game put $a$ equal to the minimum of minus four, the two individual column scores and all retained row scores. Put $b$ equal to the maximum of the same column and row scores and $2\lceil B/4\rceil$. Alice seeks
```math
 B\ge0,\qquad a+b\ge0.
```
Indeed the larger of the combined scores is at least $2\lceil B/4\rceil$ by even parity. If the actual minimum comes from this pair their sum suffices. Otherwise the minimum is at least $a$ and the maximum at least $b$. Either way $S$ fails.

The [reader](evendone.py) checks this sufficient condition for at least one choice of the two combined columns. Here are the precise rows to retain following a blue move outside column 0.

* Keep the rows of the earlier initial blocks. Keep also the row of this blue move if it was marked. Each block at column $j$ adds one to column 0 and subtracts one from $j$. Its row has score two and the other two columns free. If the new blue instead touches a previously blocked row, update that row.
* If the blue move is in a negative row, retain it too. Its only possible earlier move is a blue at column 0. No other omitted negative row has lost either of its positions in the combined columns.
* Keep up to two surviving marks, each with score three and the other three columns free. When there is just one surviving mark, keep one fresh positive row if this blue hit a mark or there were no previous blocks. Such a fresh row exists. At most two marks had been made after the initial blocks and there were at most two initial blocks, so at most four rounds have been played. In particular fewer than eighteen positive rows have been touched.
* In the case of no surviving marks use this test only for the first block in the four vectors with $z=-6$ and $x<0$. Keep one fresh positive row as well.

Other blue moves, including stubs, are covered by just updating the column scores. The recursion tries the retained moves and the singles of the three quantities. The first argument of `group_works` gives the updated four center scores. In each row record the mask of the available columns and its score. Mask 14 means the three columns other than 0. The calculation succeeds on all 1,036 tests in `off_column`, allowing the previous blocks specified below. Thus a blue move outside column 0 with a surviving mark is impossible. The first block in the four indicated vectors is impossible as well.

## Consecutive blocks

For the other eight vectors consider two immediate blocks in the first two rounds. Record their columns as $`a,b\in\{1,2,3\}`$ in increasing order, allowing equality. Only the multiset matters. Each blocked row has score two and two moves left. Omit the untouched positive rows in pairs with the same number of untouched negative rows, leaving two negative rows. Likewise omit neutral rows in pairs, keeping one if their number is odd. Each pair of rows is omitted by splitting their two edges at each column. Their final scores are opposite, so a minimum in them could not give a strict comparison. Thus $S$ must still force the strict test on the retained board. The stubs remain, determined by degree parity.

There are $8\cdot6\cdot2=96$ tests. The only possible survivors, each with either parity of the number of neutral rows, are
```math
 c=(-6,0,0,4),\quad (a,b)=(3,3),\qquad
 c=(-6,0,2,2),\quad (a,b)=(2,3).
```
These are the two possible previous block lists of length two used in `histories` of the Python reader. For length one all three choices are allowed in each of the eight vectors.

Check a third consecutive block in the two surviving cases, in each of the three columns. Omit opposite rows as before, now leaving three negative rows. There is a further reduction if there is a neutral row left. Here all initial center scores are even and the number of degree-four rows was odd. Hence all four stubs are present. Pair each remaining move of the first blocked row with the corresponding move of the neutral row, and pair the other two moves of the neutral row with their corresponding stubs. Omit these four pairs. The blocked row finishes nonnegative. If the neutral row finishes at minus four then the blocked row finishes at four, precluding strictness. A minimum below minus two in a strict outcome must therefore still be attained in the retained board. For a light outcome all rows must still finish at zero. This proves the necessity of the same strict test.

The [second reader](evendone.cpp) tests the two-block and three-block boards. It tries every legal move, identifying equal rows by their available columns and scores. It stores a full key in each cache entry, using four center scores, stubs, the sorted row codes and the player to move. The initial nonzero marker distinguishes different numbers of rows. A hash collision can only replace an entry. All twelve tests of a third block fail for Bob. This proves the claimed restriction on replies by induction over Alice's opening.

## After the last positive move at column 0

It is Alice's turn following Bob's reply. At least $R-1$ marks survive. Indeed if there were $k$ initial blocks and $l$ rounds then at most $2l-k$ positive positions at column 0 were consumed, and $l-k$ marks survive. Use $p\ge2R$ and $k\le2$.

If there was any block, or if $z=-5$, apply the combined-column test with the rows of the blocks and any two marks. Only column 0 has been touched in any negative row. These are the 30 additional tests in the Python reader, all successful for Alice.

In the last case $z=-6$ and there were no blocks. At least $R$ marks survive. Pair the remaining moves of column 0, keeping its score at minus six. Select $R$ marks and keep their three available moves as triples. Completing any of them entirely in red gives a row score of six. Every row on the board has lower bound minus six. The other moves can be treated as singles and split within their columns. As in [the earlier triples game](evenfour.md#the-remaining-triples), the first blue on a triple releases its other positions as singles. Once a triple is entirely red, release all other positions. Split new identical singles in pairs whenever possible.

On the other three columns let $u,v$ be the final minimum and maximum. Alice seeks
```math
 \min(-6,u)+\max(b,v)\ge0,
```
where $b=6$ if she completed a triple in red and $b=-6$ otherwise. This suffices to prevent strictness on the entire board. The function `tail` in the Python reader checks this objective. Alice succeeds in all eight cases. This final contradiction proves the theorem.

## Running the checks

Run with assertions enabled in the repository root.
```sh
python3 evendone.py
work=$(mktemp -d)
c++ -O3 -std=c++17 evendone.cpp -o "$work/check"
"$work/check"
```
The Python output lists the eight successful triple tests and ends with `1036 30`. The C++ output is `96 4 12 26022679`, counting the two-block tests, survivors, three-block tests and evaluated states including any recomputations.
