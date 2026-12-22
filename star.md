# How many red edges must survive a star opening?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Consider [the marked game](adaptive.md#1-a-stronger-game) on $K_N$. Vertex $a$ starts with a bonus of two. Each red edge adds one at each endpoint and each blue edge subtracts one. Alice plays red first. Suppose her first $t$ moves are all incident to $a$ and Bob has just replied to the last of them. Alice can force this opening for the first $`\lceil (N-1)/2\rceil`$ rounds, subject to there being enough edges for the blue replies. We allow $t=0$ for the empty opening.

Bob would like to set aside disjoint pairs of vertices, leaving a core which may already contain played edges. Require him to guarantee simultaneously a nonpositive final score sum on **each** set-aside pair against every continuation from this position. The pairs are now fixed. His later replies need not be paired and may use edges anywhere. Any guarantees obtained earlier that still hold against all continuations count as well.

**Theorem.** No such pair contains $a$. Let $k$ count the blue moves avoiding $a$ so far, and let $h$ count the red edges already inside the remaining core. Then

```math
h\ge t-2k,\qquad D_a=2+k.
```

Here $D_a$ is the current score. Suppose further that the same strategy of Bob guarantees that the exterior contribution at $a$, **including** the original bonus, will be at most $C$. This contribution is two plus the signed sum on edges from $a$ to set-aside vertices. Then

```math
3h\ge t+4-2C.
```

In particular, under the usual allowance $C=2$ at least $`\lceil t/3\rceil`$ red edges remain inside the core, all at $a$. The bound is best possible. The conclusion needs only the indicated bound at $a$. It allows a new mark chosen later if that rule still guarantees the stated bound there, and imposes no restrictions at the other survivors. A change of pairs that abandons the original pair guarantees is outside its scope.

## Proof

A useful observation applies to any fixed nonnegative weights on the remaining edges. Starting from a red turn Alice can guarantee that the additional red weight is at least the additional blue weight. Each time she takes an edge of largest remaining weight, so Bob's reply has no greater weight. Use weights counting endpoints in a pair, or indicators of specified edges at $a$.

For $v$ distinct from $a$, each red move has contributed at least one to the pair sum, and each blue move at most one in the opposite direction except possibly $av$. Counting the original bonus gives $D_a+D_v\ge 1$. The observation rules out removing this pair.

Fix a set-aside pair $P$. Let $j,b$ count respectively its red and blue edges to $a$ so far. Let $q$ count incidences in $P$ of blue edges avoiding $a$. Its current score sum is $j-b-q$. We claim $j\le q$.

* If $j=2$ and $q<2$, then $b=0$ and the sum is already positive.
* If $j=1$ and $q=0$, then $b\le1$ and the sum is nonnegative. The internal edge is free. Alice takes it, gaining two. Bob can now decrease the sum by at most one. Alice thereafter uses the observation on the remaining edges.

Both possibilities contradict the guarantee. Summing the claim over all pairs gives $t-h\le 2k$. Also $a$ has received $t$ red edges and $t-k$ blue edges, giving $D_a=2+k$.

By the observation applied to the remaining exterior edges at $a$, its current exterior contribution must already be at most $C$. The internal contribution is at most $h$. Thus $2+k\le h+C$. Combining with $t-h\le 2k$ proves the bound.

If $3h=t+4-2C$, both inequalities are equalities. There is no blue edge at $a$ inside the core. The current exterior contribution there is exactly $C$. Every blue incidence away from $a$ lies in a set-aside pair, and every such pair has $j=q$. In particular, if both its edges to $a$ are red, its internal edge is blue. Otherwise its current sum would be zero with the internal edge still free, allowing the same attack as above.

## A sharp bound on the number of set-aside pairs

All guarantees here must hold simultaneously under one strategy of Bob. Let $r$ count the set-aside pairs and let $m=N-2r$ count the survivors. We claim that at **every** stopping time in the star opening,

```math
 2r\le t+h+C-2.
```

For $C=2$ this gives $2r\le t+h\le4h$. A reduction retaining at most $H$ played edges can set aside at most $4H$ vertices. Since $h\le m-1$, we obtain

```math
 m\ge\max\left(1+\frac{t}{3},\frac{N-t+1}{2},\frac{N+4}{5}\right).
```

Alice can insist on these bounds for as long as she can force this opening, even if Bob chooses when to declare his pairs.

### A tree attack

Take a nonempty collection of set-aside pairs, each with its internal edge still free. Make them vertices of a graph. Join two when **an odd number of free edges** runs between them. Write $S_x$ for the current score sum on pair $x$.

Suppose it is Alice's turn, this graph is a tree $T$, and $S_x\ge-\deg_T(x)$ at every vertex of the tree. Then Alice can violate a pair guarantee. We induct on the number of free edges on the whole board.

For a one-vertex tree the sum is nonnegative. Alice takes the internal edge and gains two. Bob can decrease the sum by at most one, and Alice can then preserve positivity by the weight observation above.

Otherwise let $x$ be a leaf with neighbor $y$. Alice takes an edge from $x$ to $y$, putting the sum at $x$ at least at zero. Bob must touch $x$ to avoid the internal-edge attack. If he touches no other pair of the tree, omit $x$. The remaining tree satisfies the same inequalities since $y$ gained one. If he also touches another pair $z$ in the tree, the red move deleted the adjacency $xy$ and the blue move reattaches the leaf at $z$, possibly $y$ itself. The score gain of one at $y$ and loss of one at $z$ exactly track the changes in negative degrees. This proves the attack by induction.

### Charging the components

At the declaration of the pairs form a multigraph on the $r$ pairs. Use the blue edges avoiding $a$ that join two distinct pairs. For each connected component $U$ let $v_U$ be its order. Count in $k_U$ **all** blue edges avoiding $a$ that touch the component, including internal edges and edges to the core. Let $b_U$ count blue edges joining the component to $a$. Then

```math
 \sum_U k_U\le k,\qquad b=\sum_U b_U\le t-k.
```

Always $k_U\ge v_U-1$. Equality means that the component is a tree with no other blue edges avoiding $a$ incident to it. In this case the internal edges are free, the graph of odd free edge counts above is precisely this tree, and $S_x$ is minus its degree plus the signed contribution of the two edges to $a$. In particular $b_U=0$ is impossible by the tree attack. If $b_U=1$, the pair with the blue edge to $a$ must have its other edge to $a$ free, again by the tree attack.

Let $p$ count components with $k_U=v_U-1$ and $b_U=1$. The slack in the exterior allowance at $a$ is

```math
 d=C-2-(t-h)+b.
```

It must stay nonnegative at the start of every Alice turn, by the weight observation applied to the remaining exterior edges at $a$. We show $p\le d$.

Track these $p$ trees during play. Between different tracked trees every pair of vertices of the graph of odd free edge counts is nonadjacent. Within each tree every internal edge of a pair remains free. There is one exceptional pair $x$ with $S_x=-\deg(x)-1$ and one free edge to $a$. All other pairs satisfy $S_y\ge-\deg(y)$, with either zero or two free edges to $a$ in case of equality. These properties hold initially by the description above.

While a tree remains, Alice takes the unique free edge from its exceptional pair $x$ to $a$. Bob must touch this tree or face the tree attack. There are two possibilities.

* If Bob takes an edge from $a$ to the tree, he must play to a different pair. He has to choose one with $S_y=-\deg(y)$ or the tree attack applies. That pair had two free edges to $a$ and now becomes the new exception. The old exception is at equality with neither edge free. The slack is unchanged.
* Otherwise the slack drops by one. If Bob touches no other tracked tree, discard the tree Alice just used. If he touches another tracked tree, his edge joins the two trees in the graph of odd free edge counts. Each endpoint pair loses one in score sum and gains one in degree, so the exceptional pair in the second tree is the unique exception in the merged tree. In both cases the number of tracked trees falls by just one.

The board is finite and every tracked tree always offers Alice the prescribed move. Hence Bob must spend $p$ units of slack. Finally $2v_U\le2k_U+b_U$ except in those $p$ components, where it fails by one. Summing proves

```math
 2r\le 2k+b+p\le 2k+b+d
     =2(k+b)+h-t+C-2\le t+h+C-2.
```

## Sharpness at a fixed time

For $C=2$ and every fixed integer $0\le t\le\lfloor(N-1)/2\rfloor$, the possible values of $h$ are precisely $\lceil t/3\rceil\le h\le t$. At each such $h$ the maximum number of pairs is exactly

```math
 r_{\max}=\min\left(\left\lfloor\frac{t+h}{2}\right\rfloor,
                    \left\lfloor\frac{N-1-h}{2}\right\rfloor\right).
```

Both upper bounds have been proved. To realize them write $t-h=2s+\delta$, with $\delta$ equal to zero or one, and put $\ell=h-s-\delta\ge0$. Thus $t=3s+2\delta+\ell$. The construction assumes Alice plays the stated star opening. In this opening all claimed edges avoiding $a$ have both endpoints already touched by the star, so each new star edge uses a new leaf.

* In each of $s$ blocks of three red moves, Bob answers the first with a fresh edge at $a$, the second by joining the first two red leaves of that block, and the third with another fresh edge at $a$. Set aside the two red leaves joined in blue as one pair and the two blue leaves of the block as another. The third red leaf survives.
* If $\delta=1$, let the next two red edges be $au,av$ in that order. Bob answers with $aw,wv$ respectively, with $w$ fresh at the first response. Set aside the pair $u,w$ and keep $v$. Reserve $uw,uv$ as a pair of moves.
* In the last $\ell$ rounds Bob answers each red edge by a fresh edge at $a$. Keep all the new red leaves. At the end there are $L=N-1-5s-3\delta-2\ell\ge0$ untouched leaves. Set aside as many of the $\ell$ new blue leaves as possible in pairs with distinct untouched leaves. For each such blue leaf $y$ and untouched leaf $z$ reserve $yz,az$ as a pair of moves. Then pair the remaining new blue leaves with each other, keeping any singleton in the core.

For each set-aside pair and each survivor, split the two crossing edges when both are free, after removing reserved moves. All other crossing edges have already been accounted for. Between two set-aside pairs the four edges form a complete bipartite graph. Partition them into two pairs of moves, requiring a split of each. Each vertex pair therefore receives total signed contribution zero from that cell. An internal edge between two blue leaves can be conceded to Alice. Use the [interleaving rule](adaptive.md#1-a-stronger-game) to implement these reservations among the other moves.

The red-leaf pair in each block starts with sum zero. Every pair of two blue leaves starts at minus two, enough to concede the internal edge. For $\delta=1$, the pair $u,w$ starts with sum minus one. Splitting $uw,uv$ raises the sum by at most one, and the blue $wv$ covers the worst possible contribution of $uv$ at $v$. Each pair $y,z$ likewise starts at minus one, and splitting $yz,az$ raises its sum by at most one. At $a$ each block has two exterior edges of each color, the additional exterior edges for $\delta=1$ have opposite colors, and $ay$ offsets the worst contribution of $az$. Hence the exterior allowance is at most two there, and every other survivor has an exterior contribution at most zero.

The number of internal red edges is $s+\delta+\ell=h$. The last step creates $\min(\ell,\lfloor(\ell+L)/2\rfloor)$ pairs in addition to the first $2s+\delta$. Substitution gives exactly $r_{\max}$. At $t=3s$ and $h=s$ the residual board has a preplayed red star of size $s$ and no other played internal edges. In fact the block construction then needs only $N\ge5s+1$ vertices. At $N=5s+1$ it attains $N=5m-4$ if Alice continues the star this long. The construction provides the exterior guarantees only. Whether Bob can win the surviving game is a separate question.

## When a longer star is allowed

The classification extends to every possible opening length, provided that Bob can choose his replies so that all $t$ star moves are available. Here $N$ is positive, $0\le t\le N-1$ and $2t\le \binom{N}{2}$. The exact range becomes

```math
 \max\left(\left\lceil t/3\right\rceil, 2t-N+1\right)\le h\le t.
```

The same formula for $r_{\max}$ holds throughout. The extra lower bound follows because the $t-h$ exterior red spokes need at least as many exterior blue spokes, while there are only $N-1-t$ nonred spokes. All the upper bounds above were conditional on the given opening, so they continue to hold.

For sharpness let $\beta=N-1-2t+h\ge0$. This gives $L=\beta-\ell$. If $\beta\ge\ell$ the construction applies without change. Otherwise use the first $s$ blocks and the optional two rounds for $\delta$ as before. In the last $\ell$ rounds answer only the first $\beta$ red moves by fresh spokes. Pair these $\beta$ new blue leaves with each other, keeping a singleton if necessary. There are exactly $\ell-\beta$ unused spokes left. Keep their leaves in the core. After each of these remaining red spokes, Bob joins its leaf to the same earlier red leaf of the core. One is available whenever $s+\delta+\beta>0$. These new edges are free before use and stay entirely inside the core. The exterior proof is unchanged. The number of pairs is
```math
 2s+\delta+\left\lfloor\beta/2\right\rfloor
 =\left\lfloor(N-1-h)/2\right\rfloor=r_{\max}.
```

In the exceptional case $s+\delta+\beta=0$ we have $t=h=N-1$ and no pairs. Bob takes any $t$ distinct edges among the leaves, one on each turn, possible by the bound on $2t$. This completes the extension. When Alice cannot force so many star moves, the result concerns openings allowed by Bob.

For any feasible $t,h$, every integer $r$ in the interval $t-h\le r\le r_{\max}$ occurs. Indeed the $t-h$ exterior red spokes demand at least $t-h$ exterior blue spokes, so $2r\ge 2(t-h)$. The first blocks and the optional two rounds set aside exactly $2s+\delta=t-h$ pairs. One may keep any subset of the additional pairs, leaving both leaves of every omitted pair in the core. None of those leaves carries a red spoke, and the same splitting rules on the pairs retained prove their guarantees.

Optimizing also over $h$ gives the maximum number of pairs for a fixed opening length. Write $A=N-1$. Then
```math
 r_{\ast}(t)=\min\left(t,\left\lfloor(A+t)/4\right\rfloor,A-t\right).
```
The three upper bounds follow from $2r\le t+h$, $2r\le A-h$ and $h\ge 2t-A$. Conversely for any $0\le r\le r_{\ast}(t)$ set $h=\min(t,A-2r)$. This gives $h\ge t-r$ since $t+r\le A$, $h\ge 2r-t$ since $4r\le A+t$ and $r\le t$, and $h\ge 2t-A$ by $t+r\le A$. Also $3h\ge t$ since $6r\le A+t+2(A-t)=3A-t$. Thus all the inequalities on $r,h$ hold, proving attainability.

## The last forced round

Alice can force the stated opening through exactly
```math
 T=\min\left(\left\lceil A/2\right\rceil,\left\lfloor\binom{N}{2}/2\right\rfloor\right)
```
complete rounds. Indeed at most $2t-2$ spokes have been taken before her $t$-th move. Bob can reply on the star whenever possible, leaving none after $`\lceil A/2\rceil`$ red moves there. The second bound accounts for the board filling.

If Bob chooses when to declare his pairs within these $T$ rounds, including time zero, the smallest attainable core size is exactly
```math
 N-2\left\lfloor(3A+1)/8\right\rfloor.
```
For $N=1,2$ this gives zero pairs as required. Otherwise the maximum of $r_{\ast}(t)$ over this range is attained at $`T=\lceil A/2\rceil`$. The first two bounds in the formula for $r_{\ast}$ are nondecreasing. For $A=2u$ the minimum at $T=u$ is $`\lfloor3u/4\rfloor`$, while for $A=2u-1$ it is $`\lfloor(3u-1)/4\rfloor\le u-1`$. In both cases the second bound attains the stated number of pairs. For example $N=6$ permits three forced rounds and two pairs, leaving just two vertices in the core.

## Scope

This gives a quantitative obstruction even if a reduction retains played edges. At the end of the indicated star opening one cannot preserve the usual pair and mark guarantees while keeping only a bounded number of played edges for all $t$. A strategy can still choose a different time to stop, alter its guarantees, or use an unbounded family of residual stars. The theorem does not determine the unrestricted winner. Run `python3 -B star.py` to check the construction at 818 combinations of order and opening length and 4,762 feasible triples of order, opening length and number of internal red edges through order 40. The check concerns the construction with the maximum number of pairs. The upper bound and the unrestricted range of orders follow from the argument above.
