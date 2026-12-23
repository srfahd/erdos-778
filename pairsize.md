# Only two complementary outcomes

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the complementary-play setup](complement.md) on any set of $2r$ moves, with Blue first and Red replying. For a fixed strategy of Red let $C$ be the set of possible final Red subsets, without any enlargement by permutations. Let $D$ consist of those members of $C$ whose complements also belong to $C$.

**Theorem.** For $r=5$ and for every $r\ge9$, Red has a strategy with $|D|=2$. In particular the lower bound from [complementary play](complement.md) is sharp in this range. The two subsets can be any prescribed complementary halves.

For example in the degree game of [problem 778](https://www.erdosproblems.com/778) with $n\equiv2\pmod4$ and $n\ge10$, let the initial red edge be $xy$. There are $2r=\binom n2-1$ remaining moves. Prescribe one half to contain every other edge at $x$ and none at $y$, filling it with half the edges between leaves. On either complementary outcome, one center then has final score $n-1$, the other $3-n$ and every leaf has score between $3-n$ and $n-3$. Both outcomes are strict Red victories. The other outcomes are uncontrolled. This construction uses the original family without closing it under relabeling.

## Four outcomes for every size

First, $|D|=4$ is possible for every $r\ge2$. Reserve two moves $e,f$. Arrange the other moves on a cycle with alternately marked edges, giving two perfect matchings $M_e,M_f$. For two remaining moves take two copies of their one pair. To split a pair Red answers either move of Blue by the other.

* If Blue opens $e$ or $f$, Red takes the other one, say $g$, and splits $M_g$.
* Otherwise let $j$ be the opening. Red takes $e$. In $M_e$ replace $j$ by $f$ in the pair containing $j$ and split the resulting matching.

Every Red set meets $`\{e,f\}`$. Therefore members of $D$ take exactly one of these moves. With $e$ Red and $f$ Blue, the original $M_e$ splits even in the second case, since Red gets the mate of $j$. Thus complementary sets must split both original matchings. On the cycle this forces alternation. Both alternating choices occur with either designation of $e,f$, by starting on $e$ or $f$ and playing one Blue member of each pair. These are precisely four possibilities.

## A base on ten moves

Use labels 0 through 9 and the two halves $`A=\{0,1,2,3,4\}`$ and $`B=\{5,6,7,8,9\}`$. Interpret a subset as the sum of $2^i$ over its members. Take the following list and all its images under the simultaneous cyclic shift by one within both halves.
```text
31 47 55 61 109 110 115 171 181 182 186 188 229 230
233 234 241 242 248 355 358 362 369 376 482 496 992
```
Only 31 and 992 have complements in this family. The [check](pairsize.py) proves Red can finish inside the family. It accepts a terminal position exactly on membership, tries every legal Blue opening at each Blue turn and requires a legal successful reply at each Red turn. Thus a deterministic strategy exists. By nonemptiness and closure under complements, $`D=\{A,B\}`$.

## Replacing two opposite moves

Assume a strategy already has $`D=\{A,B\}`$ on $2r$ moves where $r\ge3$. Choose $t\in A$, $u\in B$ so that the first Red reply to either is not the other. At most $2r$ of the $r^2$ choices are forbidden.

Replace $t$ by $a_0,\ldots,a_{L-1}$ in $A$ and $u$ by $b_0,\ldots,b_{L-1}$ in $B$. Here $`L\in\{5,6,7,8\}`$. Call these $2L$ new moves the block. The others are outside. The new half size is $r+L-1$.

After the first Blue move choose a perfect matching of the block and omit one edge from it. The exposed $a$ represents $t$ and the exposed $b$ represents $u$. If the opening was in the block, expose that move. Use the original strategy on the outside and the two representatives, splitting the remaining $L-1$ pairs. This interleaves legally because the opening is in the simulated game, and both that game and the split pairs contain even numbers of moves.

Write a permutation $p$ of $0,\ldots,L-1$ for the matching joining $a_i$ to $b_{p(i)}$. Write $R$ for the cyclic increment by one.

* For an outside opening in $A$, use the identity and expose $a_0$.
* For an outside opening in $B$, use $R$ and expose $b_0$.
* On $a_i$, use a permutation $p$ from the left column below, with $i$ in the cycle of 0 in $p$. Expose $a_i$.
* On $b_j$, use a permutation $q$ from the right column, with $j$ in the cycle of 0 in $q\circ R^{-1}$. Expose $b_j$.

Take the first eligible choice. A string gives the successive images starting at index zero.

| $L$ | On $a_i$ | On $b_j$ |
| --- | --- | --- |
| 5 | 20413 | 43021 |
| 6 | 204135, 205143 | 320514, 543021 |
| 7 | 2041635 | 4562301 |
| 8 | 20416357, 20417365 | 56023174, 67125034 |

The required choices always exist. For every $A$ matching $p$ and $B$ matching $q$, including the two outside choices, $p^{-1}\circ q$ is a single cycle. These small permutation facts are checked below.

## Projecting a complementary pair

Take two plays whose Red sets are complements. Use the colors of the first play on the common move set. Every pair split in either play has opposite colors in this coloring.

The union of the two complete matchings, counting parallel edges separately, consists of alternating cycles. If the two omitted edges lie on the same cycle, removing them leaves two paths of **even** length on that cycle, possibly including a path of length zero. Indeed one deleted edge belongs to each matching. Each path joins endpoints omitted by different plays, and an even path joins two $a$ labels or two $b$ labels. Thus the two representatives of $t$ have the same color in the common coloring, as do the two representatives of $u$. This also holds if the omitted edges coincide as pairs of labels. It follows that the two projected plays have complementary Red sets.

First suppose the two Blue openings are in the same half. If both are inside the block, the first reply in the original strategy is the same outside move in both plays, impossible. If both are outside, their omitted edges coincide. If just one is outside, the cycle-of-zero rule places the two omitted edges on the same cycle. Indeed the components of the union with the identity are given on the $a$ labels by the cycles of $p$, and those of the union with $R$ are given on the $b$ labels by the cycles of $q\circ R^{-1}$. In the latter two cases the projected plays are complementary, hence give $A$ and $B$. This is impossible because the two initial Blue moves in the projection belong to the same half.

Thus the openings are in opposite halves. The matchings now form one alternating cycle by the permutation test. Again the projections give $A$ and $B$. On the two even paths alternation forces all $a$ labels to agree with the color of $t$ in the first projection and all $b$ labels with that of $u$. This gives exactly the two enlarged halves as the only possible members of $D$. Both occur by complementary play.

This proves the extension by each increment 4 through 7. Starting at 5 gives 9 through 12, and further additions of four cover every larger size. Relabeling realizes any prescribed halves.

## Check

Run `python3 -B pairsize.py` with assertions enabled. The [script](pairsize.py) checks the base family and the strategy recursion directly. It also checks the permutation conditions and the path transfers for every pair of opening types, with one outside type per half.
