# An adaptive opening in the maximum-degree game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice and Bob alternate claiming a free edge of $K_n$, Alice first. Alice plays red and Bob plays blue. On the full board Alice wins if her maximum degree is strictly greater than Bob's. A tie goes to Bob.

**Theorem.** Bob wins for every $4\le n\le13$. Among positive orders through 13, Alice wins exactly at 2 and 3. This is a partial result on [Conjecture 7 of Cambie and Provoost](https://arxiv.org/abs/2505.03497). The [tracker](https://erdosproblemaday.com/problem/778) reports previous checks through eight. We give self-contained certificates, including for the smaller orders.

## 1. A stronger game

Write $D_i$ for red degree minus blue degree. Every vertex of a full board has total degree $n-1$, so Bob wins precisely when

```math
  \max_i D_i \le \max_i(-D_i).
```

Call this inequality the test. It is preserved by decreasing any scores. If a partition of the vertices passes the test on each part using the **full** scores, then it passes on their union. In particular a pair $u,v$ passes if $D_u+D_v\le0$.

Let $P_m$ have the same moves as $K_m$, with Alice first. Fix a distinguished vertex before play and add two to its signed score. Bob must pass the test with these modified scores. Symmetry allows any choice of distinguished vertex.

**Transfer.** If Bob wins $P_m$, he wins the ordinary games of orders $m,m+2,m+4$ for $m\ge 2$.

For $m$ simply drop the bonus. We give the other two strategies below. At a stage where some edges are paired, Bob answers a red choice in a pair by taking its mate. Thus each completed pair contributes one edge of each color.

**Interleaving.** Other edges may be left as singletons on which Bob passes, treating each as eventually red. Bob may also pass when Alice finishes an independent subgame. To realize a pass take any available real edge in blue and ignore it in the simulation. Every real red move is still available in the simulation. If the simulated strategy calls for an edge already taken in blue, again take a spare if one exists. If the real board fills first, finish the simulation hypothetically, including any pending reply. All simulated blue edges are real blue edges. The simulated red set contains the real red set. Proving the test on this simulated full board suffices.

## 2. Two and four extra vertices

Write the first red edge as $ux$. Bob takes $uv$ with $v$ fresh. For each vertex $y$ outside $u,v,x$, pair $uy$ with $vy$. Even if $vx$ ends up red, the pair of vertices $u,v$ passes the test, since its signed sum is at most $-2+1+1=0$. Each $y$ receives zero from the two edges to $u,v$.

What remains on $n-2$ vertices is a complete graph and a special move $s=vx$. Vertex $x$ starts with score $+1$ from $ux$. The move $s$ adds $+1$ or $-1$ at $x$ according to its color. Alice moves first in this game, possibly after some paired moves and replies.

For $n=m+2$, treat $s$ as a singleton. The total adjustment at $x$ is at most two, and Bob uses $P_m$ on the complete graph.

For $n=m+4$, wait for Alice's first move in the remaining game. Only three cases occur. All letters in each row denote distinct vertices apart from repetitions of the same letter. Labels can be chosen after Alice moves.

| Alice | Bob | Vertices set aside | Special pair of moves | Remaining vertex with bonus |
| --- | --- | --- | --- | --- |
| $s$ | $xb$ | $x,b$ | none | none |
| $xb$ | $xc$ | $x,c$ | $s,cb$ | $b$ |
| $bc$ | $xb$ | $x,b$ | $s,xc$ | $c$ |

In each row, for every vertex of the remaining $K_m$ with both edges to the two set-aside vertices still free, pair those two edges. Add the special pair in the table when present. No free edge outside $K_m$ remains unaccounted for.

* In the first row the scores of $x,b$ just after Bob's move are $1,-1$.
* In the second row those of $x,c$ are $1,-1$. Each edge of the special pair touches just one set-aside vertex, so the pair contributes zero to their sum. Vertex $b$ has a red edge $xb$ and at worst a second red edge $cb$.
* In the third row the scores of $x,b$ are $0,0$. The special pair again contributes zero to their sum. Vertex $c$ has a red edge $bc$ and at worst a second red edge $xc$.

Hence the two set-aside vertices pass the test. The complete graph left to play is untouched, Alice moves first there, and every score adjustment is at most zero except possibly one of at most two. The strategy on $P_m$ suffices. This proves the transfer.

## 3. Checking a blue strategy

The [verifier](replay_degree.cpp) explores all red moves, following only the blue replies in the supplied certificate. It never calls the [search program](make_degree.cpp). There is one stopping rule in addition to reusing previously proved positions.

Let $d_i$ be the current signed score, including any bonus, and $f_i$ the number of unclaimed edges incident to $i$. Red's final maximum score cannot exceed $U=\max_i(d_i+f_i)$. If Bob always plays at a chosen vertex $i$ while possible, he gets at least $t_i=\lfloor f_i/2\rfloor$ of its free edges when Alice moves next and at least $t_i=\lceil f_i/2\rceil$ when Bob moves next. Each intervening red move can consume at most one such edge. Therefore Bob wins if

```math
  \max_i(-d_i+2t_i-f_i)\ge U.
```

At a full board this is exactly the test. The verifier rejects a full board failing the test.

For any other node the verifier can reuse a previously proved node only if the player to move, all signed scores and the **entire free graph** agree under a single relabeling. These determine the remaining game since the bonus is already in the scores. The verifier constructs a string containing all these data and compares strings for equality. The numbers used to sort labels need not distinguish vertices or graphs. An entry is recorded only after its children have passed.

At a new Alice node the verifier tries every free $ij$ in increasing order of $i$ and then $j$, with $0\le j<i<m$. At a new Bob node it reads one byte of value $33+9i+j$ and checks that the specified edge is available. The file is in depth-first order with the current labels before sorting. Missing moves and trailing bytes are rejected. Thus acceptance proves a strategy by induction on the number of free edges. No correctness assumption on the generator or its cache is needed.

## 4. Finite results

The table gives the counts from replay. The first two games have no bonus. In the others vertex zero starts at $+2$. Non-leaves count distinct stored keys. Leaves count calls discharged by the stopping rule.

| Game | Non-leaves | Blue replies | Leaves | Ordinary orders obtained |
| --- | ---: | ---: | ---: | --- |
| $K_4$ | 10 | 6 | 5 | 4 |
| $K_6$ | 418 | 278 | 258 | 6 |
| $P_5$ | 106 | 68 | 34 | 5, 7, 9 |
| $P_7$ | 12,594 | 8,826 | 7,289 | 7, 9, 11 |
| $P_8$ | 619,276 | 444,154 | 435,527 | 8, 10, 12 |
| $P_9$ | 50,535,471 | 36,863,930 | 45,761,282 | 9, 11, 13 |

On one vertex the maxima are zero. On two vertices Alice gets the only edge, and on three she gets two adjacent edges against one. This completes the stated finite classification.

## 5. Reproduction

From the repository root, with a 64-bit C++17 compiler and gzip, run

```sh
sh check_degree.sh
```

The [script](check_degree.sh) decompresses each [strategy](certificates/degree) into a temporary directory. The largest check stores over 50 million strings. Allow several minutes and roughly 10 GiB of available memory for that check. The five smaller certificates suffice through order 12.

To search afresh with GCC or Clang, one can for example run

```sh
mkdir degree-example
c++ -O3 -std=c++17 make_degree.cpp -o degree-example/make
c++ -O3 -std=c++17 replay_degree.cpp -o degree-example/check
degree-example/make P8 degree-example/new
degree-example/check P8 degree-example/new
```

Replace `P8` by the desired row code. The generator scores candidate moves by the imbalances of their endpoints, tries both players' single-vertex bounds and memoizes the outcome of exact minimax searches. It then writes the blue choices in a second traversal. Equal-weight choices may be ordered differently by different C++ libraries, so new valid certificates need not be identical. The addressing scheme in both programs is limited to nine vertices.

The optional command `python3 -B adaptive_examples.py` checks the exterior edge partitions through core size 32 and tests the exact target lemma below on 3,108 small multisets. These are illustrations. The arguments in Sections 1, 2 and 6 hold without these tests.

The implication of Section 1 goes in one direction. For example, the generator finds a red win for `P6` even though the `K6` strategy above verifies. The transfer leaves open how to establish a sufficient set of marked wins for all larger orders.

## 6. A limit of the transfer

Here is an obstruction to repeating the construction with six extra vertices. More generally let $r\ge3$ be odd and $n=m+2r\ge4r+1$. Consider this restricted plan.

1. After an adaptive opening of whole rounds, choose an untouched induced $K_m$ as core. Partition the remaining vertices into $r$ pairs.
2. On the remaining exterior edges (including crossing edges), play a separate alternating game starting with Alice. Bob may respond adaptively. Require him to guarantee a nonpositive signed sum at each exterior vertex pair and a nonpositive exterior contribution at each core vertex except one fixed vertex $x$, where up to two is allowed. These requirements include the opening contributions.

Alice can prevent such a reduction. This leaves other adaptive strategies open.

**Exact target lemma.** Let two players alternate taking vectors from a finite multiset in real coordinate space, of odd cardinality, until it is exhausted. The second player can force the sum taken by the first minus the sum taken by the second to equal a prescribed vector $T$ if and only if exactly one vector type has odd multiplicity and it is $T$.

For sufficiency, pair equal vectors and leave one copy of $T$ unpaired. The second player takes the mate of the first player's choice. When the first player takes the unpaired vector, the second takes any remaining vector and designates its mate as unpaired. The new unpaired vector equals the one just taken by the second player, so the target for the remaining game is the new unpaired vector. If there are no remaining vectors the game is over.

For necessity, induct on the odd cardinality. The singleton case is immediate. After the first two choices, induction requires just one type of odd multiplicity. Initially there must therefore be one or three such types. With three, $u,v,w$, the first two choices must be distinct members of this triple. If the second choice is $f$, the residual target equals the third member, whence

```math
  T=u+v+w-2f.
```

This fixes the second choice independently of the first. The first player can choose that type first, a contradiction. With just one odd type $g$, let the first player take $g$. After any reply $f$ the sole odd type is now $f$, so $T=g-f+f=g$. This proves the lemma.

**Application.** Have Alice play her first two moves on fresh vertices, each time avoiding all earlier endpoints. Call a vertex blue-only if touched by blue and untouched by red. After two rounds there is at least one such vertex, since the first blue reply must have introduced a new vertex. Reserve two blue-only vertices if possible and otherwise reserve the only one.

Alice extends her red matching to $2r-1$ edges without using a reserved vertex. To see availability, consider the unreserved vertices not yet touched by red. Just after round two, at most two of them have been touched by blue, so there is at most one blue edge among them. If such an edge exists Alice matches one of its endpoints to a third available vertex. Otherwise she matches any two available vertices. Bob can add at most one edge among the remaining vertices, preserving the invariant. Even just before her last matching move at least $4r+1-2(2r-2)-2=3$ vertices are available.

We first rule out commitment while Alice is playing the matching.

Use one coordinate for each exterior vertex pair and one for each core vertex. The vector of an edge counts how many endpoints it has in each coordinate. Every such vector has coordinate sum two. All played edges are exterior to the core, so the sum of the signed contributions over the coordinates is zero after any opening of whole rounds. There are $2rm+r(2r-1)$ edges outside the core before play, an odd number. The number remaining after whole rounds is also odd. Thus the final exterior coordinate sum must equal two, exactly the sum of the allowances. Every coordinate must attain its allowance. After subtracting the opening contributions this specifies a single target for the remaining game.

The lemma implies that the unused exterior edges can be partitioned into pairs of identical vectors and one singleton whose vector gives that target. For the following count, split the pairs and give the singleton to Alice. In particular $x$ must have one red opening edge $qx$ and the singleton $px$, with no incident opening blue edge. This follows because the opening red edges are disjoint. The vertices $p,q$ belong to the same exterior pair, since the free edges from each exterior pair to $x$ other than the singleton must match in twos. The internal edge of each exterior pair must have been played, because its vector occurs only once.

Commitment before round two is impossible since all $r$ internal edges must have been played. Any blue-only vertex at commitment cannot be in the core because its coordinate would be negative. It cannot be in an exterior pair other than $p,q$ either. Its internal edge would be blue, and the two vertices together would then have at most one red incidence against at least two blue incidences. So $p$ is the only blue-only vertex. Hence only one vertex was reserved after round two, and it is $p$. Edge $pq$ is blue, and no other blue edge can touch $p$ or $q$ because their sum including $qx$ and the singleton is zero.

At least one endpoint of the first blue reply was blue-only after two rounds, so that reply met $p$ and was $pq$. Its other endpoint $q$ must have appeared on the first red move, since the second red move uses fresh vertices and only $p$ was blue-only after two rounds. Thus the first red move was $qx$. Bob cannot answer the next fresh red edge without touching $p,q,x$ or introducing a second blue-only vertex in round two. In the latter case both would have been reserved.

**After the matching.** Pick any three vertices untouched by red, releasing the reservations. Alice takes the remaining free edges of their triangle on successive turns. A fully played triangle of any colors together with the matching needs at least $(2r-1)+2$ vertices to meet all its edges. From then on no untouched core is possible.

Suppose Bob can commit at an intermediate stage after Alice has played at least one triangle edge. The exterior vertices must include one endpoint of each matching edge and one triangle vertex, using all $2r$ places. Thus every red edge goes between the exterior and the core, with distinct core endpoints. The same vector argument applies because each core vertex has at most one red incidence. In particular the singleton meets $x$, and all $r$ internal edges of the exterior pairs must have been played, necessarily in blue. If there are $k$ red edges, at least $k-1$ further blue edges are needed at their distinct nonexceptional core endpoints. No edge lies inside the core, so one blue edge cannot serve two of them. This requires at least $r+k-1>k$ blue moves, a contradiction.

For $r=3$ this excludes the stated reduction from 14 to 8. It does not decide the winner at 14.
