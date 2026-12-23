# Degree excess during play and a restriction on the winning orders

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) Alice and Bob alternate claiming edges of $K_n$, Alice in red first. Let $b_i$ denote blue degree minus red degree at vertex $i$ so far. On the full board Bob wins exactly when $\max_i b_i\ge\max_i(-b_i)$. This note collects partial results for the unbiased game. The winner for general $n$ remains open here.

## The cost of building one maximum

At each time $t$ just after a blue move, consider $M(t)=\max_i b_i$. The following strategies are independent of when we inspect the position.

* [Upper estimate](movingpeaks.md). On **any finite simple graph**, Alice can ensure $M(t)=O(t^{1/4}\sqrt{\log(4+t)})$ simultaneously at every such $t$. The constant is independent of the graph. The proof uses a changing set of vertices and two separate balances. The initial [incidence cutoff](earlypeaks.md) gives a simpler but weaker estimate.
* [Lower estimate](allclock.md). On **every clique**, Bob can ensure $M(t)\ge t^{1/4}/1000$ simultaneously at every such $t$. He uses growing disjoint groups and protects the sum of his positive scores between stages. [For one prescribed time](clocklower.md) the constant can be taken to be $1/16$.

The lower estimates use a [quartic potential](quartic.md) related to [Beck's degree game](https://doi.org/10.1017/CBO9780511735202.008). In the comparison problem a large $M(t)$ by itself gives no upper bound of the required size on the opposite maximum.

## How long must a strategy keep its options open?

Fix $s=o(n/\log n)$. For all sufficiently large $n$ Alice can delay each of the following declarations by Bob through his first $\lfloor10^{-8} n^2/(\log n)^2\rfloor$ moves, including the last one.

1. Bob names a set of at most $s$ vertices and guarantees that at least one of them will attain the final maximum blue degree.
2. Bob chooses any probability vector $p$ on the vertices and any real $h$ and guarantees $\max_i(-b_i)\le h\le\sum_i p_i b_i$ at completion.

Both promises must hold against all continuations. The set, weights, threshold and time of declaration may depend on the play so far. A strategy may still win without making either promise. In particular the second result leaves open a threshold with no weights attached. Both delays also hold with the players exchanged.

For the proof use the [upper estimate with a fixed horizon](movingpeaks.md#delaying-a-commitment-until-nearly-quadratic-time), including its bound on the sum of absolute values. For the first declaration follow the [three-board continuation](crosspeaks.md) using the [convex penalty](walkpeaks.md) with reversed sign on the remaining large induced graph. For the second use [two different continuations](earlypeaks.md#even-arbitrary-weights-and-a-variable-threshold) from the declaration position.

## An independent transfer between orders

If Alice wins at $m\ge5$ with $m\equiv1\pmod4$, then [Bob wins at $m+5$](gapfive.md). The extra vertices form two pairs and one vertex whose score is controlled separately. [A limitation on repeating this construction](markedodd.md) explains the role of the special move. This adds a restriction to the [earlier gap results](degree.md) without increasing the proved lower density of three quarters.

For background see [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497), Conjecture 7.

## Illustrative checks

Run the following with assertions enabled.

```sh
python3 -B movingpeaks.py
python3 -B allclock.py
python3 -B gapfive.py
```

These check small instances and sample plays. The arguments for arbitrary orders are analytic.
