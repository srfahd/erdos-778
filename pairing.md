# A fixed pairing cannot settle Erdős’s clique game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md)

In [Erdős problem 778(i)](https://www.erdosproblems.com/778), Alice and Bob alternately claim single edges of $K_n$, with Alice moving first. Alice wins if her final red clique number strictly exceeds Bob’s blue clique number. The question concerns arbitrary strategies. Here we determine the best guarantee available to Bob when he commits to a fixed pairing, and show that the obstruction persists even after a short adaptive opening.

## Statement

Write $V=V(K_n)$ and $E(S)=\binom S2$ for the edges induced by a vertex set $S$.

**Theorem.** Suppose $n\ge 2^{32}$. Let $U\subseteq E(K_n)$ have at most $2^{-20}n$ edges. Partition the remaining edges into unordered pairs in any way. There is a choice of one red edge in each pair such that, even if every other edge including every edge of $U$ is blue,

```math
\omega(R)\ \ge\ \left\lfloor\frac{\sqrt n}{2}\right\rfloor
          \ >\ \omega(B).
```

In particular, suppose at the beginning of an Alice turn the edges outside $U$ are free, and Bob commits to answering moves on those edges by claiming their fixed partners whenever available. Alice can play one selected edge from each pair before touching any remaining edges in $U$. Bob's stipulated replies realize the prescribed colors outside $U$. Any red edges in $U$ can only improve Alice's result. The theorem covers a strategy that fixes the pairing after an adaptive opening of $r$ complete rounds whenever $2r+1\le 2^{-20}n$, allowing one unpaired edge for parity.

The quantifiers are important. For each fixed pairing there exists a defeating play, which may depend on the pairing. The theorem does not decide the unrestricted game.

## Proof

Let $\tau$ exchange the two members of each pair. It is a fixed-point-free involution on $E(K_n)\setminus U$. Call a vertex set $S$ admissible if $E(S)\cap U=\varnothing$ and $E(S)$ contains no complete pair. For an admissible set, choosing all its edges red forces exactly the partner edges

```math
F_S=\tau(E(S))
```

blue among the pairs touched so far. We will first find an admissible $s$-set whose partner edges do not form a clique and whose partner graph has small degrees at the endpoints of $U$. This allows a random choice in the remaining pairs.

Set

```math
t=\sqrt n,\qquad s=\lfloor t/2\rfloor,\qquad
   W=\{w:w\text{ is incident with an edge of }U\}.
```

Thus $t\ge 2^{16}$ and $2t/5\le s\le t/2$. For each $w\in W$, let $H_w$ be the graph of paired edges whose partners are incident with $w$. It has at most $n$ edges. Remove from $V(K_n)$ the set $W$ and all vertices of degree greater than $n/4096$ in any $H_w$, leaving a set $Z$. By summing degrees in each $H_w$,

```math
n-|Z|\le 8193|W|\le 16386\cdot 2^{-20} n < n/60.
```

For $u,v\in Z$ distinct, define

```math
c(u,v)=\bigl|\{x\in V\setminus\{u,v\}:\tau(ux)=vx\}\bigr|.
```

It is symmetric, and $`\sum_{v\in Z\setminus\{u\}}c(u,v)\le n-1`$, since for each $x$ the edge $ux$ has at most one partner. Call $uv$ good if $c(u,v)\le n/32$. Each $u\in Z$ has at most 32 neighbors in $Z$ joined to it by edges that are not good.

### 1. Extending a triangle

We show that every admissible triangle $A\subseteq Z$ with all three edges good extends to two admissible $s$-sets $S,T\subseteq Z$ with $S\cap T=A$ and

```math
\deg_{F_S}(w),\ \deg_{F_T}(w)\ \le s/8
   \qquad(w\in W). \tag{1}
```

It suffices to construct one extension while avoiding an arbitrary forbidden set of at most $s$ vertices outside $A$. For the second extension forbid the first one outside $A$.

Begin with the eligible vertices of $Z\setminus A$, excluding the forbidden set, all endpoints of $\tau(E(A))$, and every $x$ for which $ux$ and $vx$ are partners for some $u,v\in A$. There remain at least

```math
n-n/60-3-s-6-3n/32\ \ge\ 7n/8
```

vertices. Include each independently with probability $p=1/t$, giving a set $X$.

Let $C$ count the complete edge pairs contained in $E(A\cup X)$. A pair using an edge in $E(A)$ has already been excluded. For pairs using an edge incident with $A$ there are at most $3n$ possibilities, each requiring at least two distinct vertices of $X$ by the exclusions. All other pairs need at least three vertices of $X$, and there are at most $n^2/4$ pairs altogether. Consequently

```math
\mathbb E C\le 3np^2+(n^2/4)p^3=3+t/4.
```

Writing $Y=|X|-C$, we have

```math
\mathbb E Y\ge 5t/8-3\ge s+t/9,
  \qquad \mathbb E |X|^2\le t^2+t\le 2t^2.
```

Since $Y\le |X|$, Cauchy–Schwarz gives

```math
t/9\le\mathbb E\big[|X|\mathbf1_{\{Y\ge s\}}\big]
       \le \sqrt{2t^2\Pr(Y\ge s)}.
```

In particular $\Pr(Y\ge s)\ge 1/162$.

We next bound the probability that a partner degree at $W$ is too large. For fixed $w\in W$ and $u\in Z$, let $D$ count the $H_w$-neighbors of $u$ in $X$. Its mean is at most $t/4096$. The elementary binomial tail bound $\Pr(D\ge r)\le (e\mathbb E D/r)^r$, obtained by counting $r$-subsets of successes, with $r=\lceil s/256\rceil$ gives

```math
\Pr(D\ge r)\le 2^{-s/256}
```

because $e(t/4096)/(s/256)\le 5e/32<1/2$. The three vertices of $A$ increase any such degree by at most three. Except on an event of probability at most $n^2 2^{-s/256}$, all graphs $H_w[A\cup X]$ therefore have maximum degree at most $s/128$.

When all these maximum degree bounds hold, if some $H_w[A\cup X]$ has more than $s/8$ edges, then $H_w[X]$ has more than $13s/128$ edges after removing $A$. It contains at least $(s/32)^5$ ordered matchings of five edges. Indeed, after at most four choices the selected endpoints exclude at most $8s/128$ edges, leaving more than $5s/128$ choices. For fixed $w$ the expected number of these ordered matchings is at most $n^5p^{10}=1$. Markov's inequality and a union bound show

```math
\Pr\bigl(\exists w\in W:\ |E(H_w[A\cup X])|>s/8\bigr)
 \le n^2 2^{-s/256}+n(32/s)^5
 \le t^4 2^{-t/640}+80^5/t^3 <1/162.
```

The last two terms decrease for $t\ge 2^{16}$, and the inequality holds at that endpoint.

We may thus take $Y\ge s$ with all the stated edge bounds. Delete from $X$ one outside vertex of each offending pair, using at most $C$ deletions. Keep $A$ and any $s-3$ remaining vertices of $X$. This gives an admissible extension satisfying (1), since $\deg_{F_S}(w)=|E(H_w[S])|$.

### 2. Finding a partner graph with no clique of order s

Suppose for contradiction that every admissible $s$-set in $Z$ satisfying (1) has a partner graph equal to the edge set of a $K_s$. Then every admissible triangle of good edges in $Z$ maps under $\tau$ to a triangle. Indeed, take the two extensions just constructed. Their image cliques share exactly the three edges of $\tau(E(A))$, by injectivity of $\tau$. Two complete graphs sharing exactly three edges intersect in a triangle.

For a fixed $u\in Z$, consider the family

```math
\mathcal L_u=\{\tau(uv):v\in Z\setminus\{u\},\ uv\text{ good}\}.
```

It has at least $|Z|-33$ edges. Each member $\tau(uv)$ is disjoint from at most $L=n/32+33$ other members. To see this, test each other good edge $ux$. The triangle $uvx$ maps to a triangle unless $vx$ is not good (at most 32 choices), the edges $ux,vx$ are paired (at most $n/32$ choices), or $\tau(uv)$ is one of $ux,vx$ (at most one choice).

It follows that $\mathcal L_u$ is contained in a star. Choose two intersecting members and call their common endpoint $\phi(u)$. At least $|\mathcal L_u|-2L$ members meet both, and at most one of these avoids $\phi(u)$. Any edge avoiding $\phi(u)$ could meet at most two of the edges through $\phi(u)$, contradicting $|\mathcal L_u|-2L-3>L$. The centers for distinct vertices are distinct, since two such families have at most one edge in common, and $2(|Z|-33)-1>n-1$. Hence $\phi:Z\to V(K_n)$ is injective, and

```math
\tau(uv)=\phi(u)\phi(v)\qquad\text{for every good }uv\text{ in }Z. \tag{2}
```

There are at most 33 fixed vertices of $\phi$, since every edge between two fixed vertices would have to be outside the good edges by (2). For arbitrary $u,v\in Z$ with $u\ne v$, the count $c(u,v)$ has at most $n-|Z|$ contributions from outside $Z$ and at most 32 from edges $ux$ that are not good. For the others (2) gives $\phi(u)\phi(x)=vx$, which requires $\phi(x)=x$ or $\phi(u)=x$. Thus

```math
c(u,v)\le n-|Z|+32+33+1<n/32.
```

All edges within $Z$ are good.

Now $`Z'=\{u\in Z:\phi(u)\in Z\}`$ has at least $2|Z|-n$ vertices. For any distinct $u,v\in Z'$, applying (2) twice gives

```math
\{\phi^2(u),\phi^2(v)\}=\{u,v\}.
```

Varying $v$ shows $\phi^2(u)=u$ for every $u\in Z'$. If $\phi(u)\ne u$, then the edge $u\phi(u)$ is fixed by $\tau$, which is impossible. Otherwise all of $Z'$ consists of fixed vertices, contradicting the bound 33. This proves that some admissible $s$-set $S\subseteq Z$ satisfying (1) has partner graph $F=F_S$ which is not the edge set of a $K_s$.

### 3. Completing the coloring

Give Alice all edges of $S$, give Bob their partners $F$ and all of $U$, then independently choose one of the two possible red-blue assignments uniformly in each untouched pair. For each $s$-set $T$, write

```math
a(T)=\binom s2-|F\cap E(T)|,\qquad
  b(T)=a(T)-|U\cap E(T)|.
```

Every $a(T)\ge1$, since $|F|=\binom s2$ and $F$ is not a clique. We claim $b(T)\ge a(T)/2$. Indeed, putting $j=|T\cap W|$, (1) gives

```math
a(T)\ge\binom s2-\binom{s-j}2-js/8.
```

If $j\le s/2$, the right side is at least $js/2$, and $|U\cap E(T)|\le\binom j2\le js/4$. If $j>s/2$, the right side is at least $js/4\ge s^2/8$, while $|U|\le 2^{-20}n<s^2/16$. This proves the claim. In particular every $b(T)$ is a positive integer.

The probability that $T$ is entirely blue is at most $2^{-b(T)}$. If one of its remaining edges is already red or two of them belong to one pair the probability is zero. Otherwise the remaining edges use distinct independent pairs.

Choose an $s$-set $T_0$ minimizing $a(T_0)$. For $k=|T\setminus T_0|\ge1$ the two induced edge sets share $\binom{s-k}2$ edges, so

```math
2a(T)\ge a(T)+a(T_0)
       \ge\binom s2-\binom{s-k}2
       \ge k(s-1)/2.
```

Thus $b(T)\ge k(s-1)/8$. There are at most $(ns)^k$ such $T$ at distance $k$. The union bound, separating $T_0$, gives

```math
\Pr(\text{a blue }K_s)
    \le \frac12 + \sum_{k\ge1}
       \bigl(ns\cdot 2^{-(s-1)/8}\bigr)^k <1 .
```

Indeed $ns\cdot 2^{-(s-1)/8}\le t^3\cdot 2^{1/8-t/20}<1/4$ for $t\ge 2^{16}$. A choice with no blue $K_s$ exists. This proves the theorem.

## Sharp additive guarantee for fixed pairings

For the special case of a pairing fixed on the whole board, the same obstruction already holds at $n\ge 2^{16}$. Alice can leave the possible singleton for her last move, so that it ends red. We give the changes to the estimates.

Take $t\ge256$ and let $Z$ exclude only the endpoints of the possible singleton. The eligible set in Section 1 still has at least $7n/8$ vertices. No partner degree restriction is needed. The estimate $\mathbb E Y\ge5t/8-3\ge s$ suffices for the extension. Section 2 applies as before. In Section 3 leave the singleton red, so the probability is bounded by $2^{-a(T)}$ directly. The geometric ratio is now at most $ns\cdot 2^{-(s-1)/4}\le t^3\cdot 2^{1/2-t/8}<1/4$, since $s\ge t/2-1$. The last bound is decreasing and equals $2^{-7.5}$ at $t=256$. Thus the lower bound on Alice's advantage applies throughout this larger range.

When Bob is restricted to fixed pairings of all edges, with one singleton allowed for parity, the smallest upper bound he can guarantee on $\omega(R)-\omega(B)$ is exactly 1 for $n\ge 2^{16}$. The preceding argument proves the lower bound. For the upper bound, choose an involution $\pi$ of the vertices with at most one fixed vertex. Pair each nonfixed edge with its image under $\pi$. Its fixed edges form a matching, and Bob pairs them arbitrarily among themselves, leaving one singleton if necessary. He answers with the partner whenever it is available and otherwise plays arbitrarily.

No pair can end entirely red. A red clique cannot contain two fixed edges, since then it would contain both members of an exchanged pair of cross edges between those fixed edges. Delete one endpoint of the unique fixed edge if present. All edges left in the clique have blue images, giving a blue clique smaller by at most one.

## Context

[Malekshahian and Spiro, *On a clique-building game of Erdős*](https://arxiv.org/abs/2410.18304) proved a lower density of $3/4$ for Bob wins and used local pairing moves in board-size reductions. [Cambie and Provoost, *On edge-colouring-games by Erdős, and Bensmail and Mc Inerney*](https://arxiv.org/abs/2505.03497) discuss the failure of forced isomorphism at $n=4,5$ and establish Bob wins for $3\le n\le8$. The obstruction above concerns fixed responses on almost all edges, with only the clique-number comparison required. It leaves open adaptive strategies, including those that pair just a small subset of the board.

[The arithmetic check](pairing.py) gives rational upper bounds at the two stated thresholds. To see the monotonicity used above, $t^a 2^{-t/b}$ decreases for $t>2ab$ since $\log 2>1/2$ with the natural logarithm.
