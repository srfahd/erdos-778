# Finite refinements of the star strategy

Fahd AfwAllah · 21 December 2026 · [AI disclosure](README.md)

**Theorem.** In the one-against-two clique game of [Erdős problem 778](https://www.erdosproblems.com/778), Bob wins for $57\le n\le71$ and for all $n\ge87$.

We use the notation and strategy of [Nested blue stars](stars.md). That note already covers $n\ge136$. We give two refinements to its proof, with finite integer checks in [refine.py](refine.py).

## 1. Attack

The first improvement keeps track of the exact state within a star. The function `attack` checks sufficient conditions with target clique size $k$, board size $s$, red matching size $m$ and $e$ carried blue choices. It can stop immediately when $2s-m+e>b_k$ by the star theorem. The base case $k=4$ uses the cases of Section 3 there, including $s=6,m=0$ and $s=7,m\le2$ even with no carried choices.

With no choices to carry, we let Alice play before choosing a center. If her edge connects two unmatched vertices, the new matching has size $m+1$. Otherwise retire a previously matched endpoint. The matching size becomes $m-1$ on $s-1$ vertices. Both transitions leave two blue choices, and the retired vertex has at most two forward red edges of the attack. With one spare choice we may also spend it on an arbitrary edge, ignoring it in the simulation. The alternative is to start the star immediately. With two choices we start it immediately unless a stopping rule applies.

Choose the center as in Section 2 of the star theorem, retiring its mate if necessary. Within the star use the following counts.

| Variable | Count |
| --- | --- |
| $x$ | Unmatched selected candidates |
| $y$ | Unmatched unselected candidates |
| $a$ | Matched pairs with both selected |
| $b$ | Matched pairs with one selected |
| $c$ | Matched pairs with neither selected |

The function `select` takes an unmatched candidate first if available, then completes a partially selected pair in preference to starting a new pair. When no unselected candidate remains we recurse on $x+2a$ vertices with matching size $a$, carrying any unused choices and lowering $k$ by one.

The function `next_red` checks all applicable rows in this table. Unlisted coordinates do not change. After each row Bob selects again with two choices.

| Alice's move or the endpoint retired | Changes |
| --- | --- |
| Unselected unmatched | $y-1$ |
| Unselected in a split pair | $x+1,b-1$ |
| Unselected in an unselected pair | $y+1,c-1$ |
| Joins two selected unmatched vertices | $x-2,a+1$ |
| Selected in a fully selected pair | $x+1,a-1$ |
| Selected in a split pair | $y+1,b-1$ |

The first three rows take precedence if either endpoint is unselected. The last three cover edges within the selected set. Testing a retirement even when no such move can occur is harmless for a positive certificate. The matching and the bound of two forward red edges are preserved. Each star has finitely many moves because Bob keeps selecting and no vertex becomes unselected again.

The verified sufficient starting sizes for $k=9,10,11$ are respectively $57,87,131$. An attack on a smaller board works also on a larger one by retiring all surplus vertices at the outset. The defense always uses the actual board size.

## 2. A reserve for the second retirement

Keep the primary weights of [Section 5 of the star theorem](stars.md), including the multiplier when the first vertex of a $k$-set retires. Use a constant $p>0$. Each $k$-set, even one containing a blue edge, has an additional reserve governed by the following rules.

* Before the first retirement in the set the reserve is $p$. It gives no load to any edge.
* At the first retirement, say of $x$, set the reserve to $p$ times the product of $w_{xi}$ over the other vertices $i$ of the set. Here $w_{xi}$ is 0 for blue, 3 for red and 1 for free. Update this product as colors change. The reserve contributes its full value to the load of each free edge from $x$ to another vertex of the set, and to no other load.
* At the second retirement, say of $y$, discard the reserve. If $y$ has **two** attack-round red edges to the remaining vertices of the set, triple its primary weight permanently. Otherwise leave its primary weight unchanged.

Let $P$ include both primary weights and reserves, and let $M$ be the maximum combined load. The monitor is still $P+2M$. In a defense round Alice adds twice her load, and Bob's two successive greedy choices remove at least twice the maximum load at the end of the round. Blue choices never increase any load. An attack-round red move does not meet the retired vertex $x$, so cannot increase the reserve. Hence only the retirements need new estimates.

With no vertices yet retired, the monitor is

```math
 (1+p)\binom nk+2\binom{n-2}{k-2}.
```

For a final red set, the first vertex's attack-round edges are paid for by the first multiplier. The second vertex has at most one unpaid attack-round edge because of the new multiplier. The last $k-2$ vertices span at most $2k-7$ such edges. Thus a final red $K_k$ would contribute at least $3^{H_k+1}$, with $H_k=\binom k2-2k+5$.

### First retirement

At each retirement add up the changes for sets experiencing their first retirement separately from those experiencing their second. Maximum load increases can be added as upper bounds since they hold for every free edge individually.

Suppose $x$ retires with $u\ge k-1$ vertices left afterwards. Write $C_i=\binom{u-i}{k-1-i}$ for $i=1,2,3$. As in the original calculation, the increase in $P$ for first retirements is bounded by

```math
 (1+p)(4C_1+4C_2).
```

Indeed for an upper bound we can disregard blue exclusions in the reserve product. For an edge avoiding $x$ only the primary increment counts toward its load, giving the original $8C_2$ bound. For a free edge incident to $x$ the reserve adds a new baseline load of at most $pC_1$. Each single-neighbor contribution now prescribes at least three vertices, and the pair contribution four, since the free edge differs from the red edges. Thus the increase of $M$ is at most

```math
 \max\left(8C_2,\ pC_1+(1+p)(4C_2+4C_3)\right).
```

### Second retirement

Suppose $v\ge k-1$ vertices are active just before $y$ retires. Fix a previously retired $x$. The sets whose first two retired vertices are $x,y$ correspond to choices of $k-2$ vertices $J$ from the $v-1$ vertices remaining after $y$.

Immediately before this second retirement, the primary weight, if live, is

```math
 W(J)=w_{xy}\prod_{i\in J}w_{xi}.
```

Indeed no defense-round red edge joins two still active vertices. For a dead set the primary weight is zero. In either case the reserve is exactly $pW(J)$, which is why the reserve ignores blue edges away from $x$.

If $y$ has fewer than two forward attack-round red neighbors there is no positive increase. Otherwise call the two neighbors $z,w$. For sets with both in $J$, the increase of the primary weight is at most $2W(J)$, and the same bounds its contribution to any load increase. The reserve release subtracts $pW(J)$ from $P$ for every $J$. Thus the increase of $P+2M$ for this fixed $x$ is at most

```math
 6\sum_{J\supseteq\{z,w\}} W(J)-p\sum_J W(J).
```

The expression is affine separately in each $w_{xi}$ on $[0,3]$. A maximum is attained with each value 0 or 3, by optimizing one coordinate at a time. A positive maximum requires $w_{xy}=w_{xz}=w_{xw}=3$. If $b$ of the $v-1$ values on the remaining vertices equal 3, the resulting bound is

```math
 3^{k-1}\max\left(0,\ \max_{2\le b\le v-1}
 \left[6\binom{b-2}{k-4}-p\binom b{k-2}\right]\right).
```

There are $n-v$ possible earlier vertices $x$. The function `reserve` adds these bounds together with the initial and first-retirement estimates. It uses a running maximum since only the upper limit on $b$ changes. Terms with $b<k-2$ vanish. The total is nondecreasing in $n$ since each nonnegative term is included at least as often on the larger board.

## 3. Checks and conclusion

Both sides in the last two columns have been multiplied by the denominator of $p$.

| $k$ | $n$ | $p$ | Monitor bound, scaled | Red threshold, scaled |
| --- | --- | --- | ---: | ---: |
| 9 | 71 | $3/4$ | 1,093,820,265,538 | 1,129,718,145,924 |
| 10 | 131 | $1/3$ | 1,752,721,934,923,695 | 1,853,020,188,851,841 |

Combining these strict inequalities with Section 1 gives wins on 57 through 71 and 87 through 131. For 131 through 135 take $k=11$ with the original defense, which holds through 219 by [stars.py](stars.py). The star theorem covers every larger order. This proves the claimed ranges.
