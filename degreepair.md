# Fixed pairings in the maximum-degree game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice takes a red edge and Bob a blue edge in alternation. Play ends when all edges are taken. Alice needs strictly larger maximum degree.

## 1. Complete classification with fixed pairs

**Proposition.** Among complete graphs with at least two vertices, Bob can win the unbiased maximum-degree game by a fixed pairing strategy exactly on $K_5$.

Here Bob partitions the board in advance into pairs of edges, with one singleton allowed if the board has odd size. He replies to the first move on each pair by taking its other edge. The proof allows an arbitrary rule for play if Alice opens the singleton early. In fact, for every such partition outside $K_5$, Alice can win by taking one edge of each pair and leaving the singleton for her last move. The result places no restriction on general adaptive strategies. Section 2 studies a short adaptive opening.

### Proof

On $K_5$, label the vertices modulo five. For each $i$, pair $`\{i,i+1\}`$ with $`\{i,i+2\}`$. This partitions the edges. Each vertex receives at least one incident edge of each colour, so its red degree lies between 1 and 3. The average red degree is 2. Thus either every red degree is 2 or the minimum and maximum are 1 and 3. In both cases the blue maximum equals the red maximum.

Alice wins outright on $K_2,K_3$. On $K_4$, at most three vertices are the common endpoint of a pair of edges, since there are only three pairs. Alice can take all three edges at any remaining vertex, winning with degree 3 against maximum blue degree 2.

Assume henceforth that $n\ge6$. Let $t=\lfloor\binom n2/2\rfloor$, and order the edges within each pair. The sign $`s_k\in\{-1,1\}`$ indicates which edge of pair $k$ Alice takes, with $+1$ for the first edge. For a vertex $i$ let $u_i$ indicate incidence with the singleton, taking $u_i=0$ if there is none. Write

```math
D_i=d_R(i)-d_B(i)=u_i+v_i\cdot s,
 \qquad v_{ik}=\mathbf1_{i\text{ on first edge of }k}
                   -\mathbf1_{i\text{ on second edge of }k}.
```

Alice wins precisely when $\max_i D_i+\min_i D_i>0$, since the two degrees at each vertex sum to $n-1$.

Let $r_i=|\operatorname{supp}v_i|$, $L=\max_i r_i$, and $b$ be the number of pairs of disjoint edges. An adjacent pair contributes two nonzero entries to its column, a disjoint pair four. Also each pair centred at $i$ cancels two incidences. Consequently

```math
\sum_i r_i=2t+2b,\qquad
 r_i\equiv n-1-u_i\pmod2,\qquad
 L\ge\left\lceil\frac{\binom n2-1}{n}\right\rceil,
 \qquad n-1\le2L. \tag{1}
```

If some singleton endpoint has $r_i=L$, Alice makes all its nonzero entries contribute $+1$. Then $D_i=L+1$ and all signed degrees are at least $-L$, which suffices. We may assume from now on that every singleton endpoint has support size at most $L-1$.

Choose a vertex $i$ with $r_i+u_i=L$. Fix the signs on its support so that $D_i=L$, and choose all remaining signs independently and uniformly. A vertex $j\ne i$ can achieve $D_j=-L$ only if $r_j=L$, $u_j=0$, and every shared nonzero entry of $v_i,v_j$ has opposite signs. Call such vertices candidates, let $C$ be their set, and put $a_j=|\operatorname{supp}v_i\cap\operatorname{supp}v_j|$ for $j\in C$. Then

```math
\Pr(D_j=-L)=2^{a_j-L}.
```

It therefore suffices to find $i$ for which

```math
\sum_{j\in C}2^{a_j}<2^L. \tag{2}
```

Equality also suffices if two of the events intersect with positive probability.

We use the following bounds, where $b_i$ counts disjoint edge pairs whose column is nonzero at $i$.

```math
a_j\le L-1,\qquad
 \sum_{j\in C}a_j\le r_i+b_i\le 2L,\qquad
 a_j+a_k\le r_i+1\quad(j\ne k). \tag{3}
```

Indeed, $a_j=L$ would imply $v_j=-v_i$. But the edge $ij$ belongs to a pair since $u_j=0$, and its distinct partner cannot contain both $i,j$, so the sum of those two rows is nonzero on that column. Each nonzero entry of row $i$ has one opposite entry in an adjacent pair and two in a disjoint pair. Finally, two candidates can both be opposite to $i$ in at most one column, since the edge opposite to $i$ must then be $jk$.

For the numerical bounds below we may pad the list of $a_j$'s with zeros. Under a fixed upper bound on the entries and a fixed sum, $\sum 2^{a_j}$ is maximized by filling entries to the upper bound one at a time. This follows by transferring one unit from a smaller positive entry to a larger unsaturated one.

**Case $L\ge6$.** Choose any row of support size $L$. There are at most $2L$ candidates. If one overlap is $L-1$, every other overlap is at most 2 and their sum is at most $L+1$. Using $2^a\le1+3a/2$ for $0\le a\le2$, we get

```math
\sum 2^{a_j}\le2^{L-1}+2L-1+\tfrac32(L+1)<2^L.
```

Otherwise the overlaps are at most $L-2$, so concentrating their sum of at most $2L$ gives

```math
\sum 2^{a_j}\le 2\cdot2^{L-2}+2^4+2L-3<2^L.
```

Both strict inequalities hold at $L=6$ and continue to hold as $L$ increases.

**Case $L=5$.** By (1) and the assumption on singleton endpoints, $n$ is even and $n\le10$. At $n=10$ two vertices are singleton endpoints, so choosing a row of support size 5 gives at most seven candidates in every case. If the largest overlap is 4, the others are at most 2 and sum to at most 6. The bound is then $16+6+3\cdot6/2=31<32$. Otherwise it is at most $3\cdot8+2+3=29$, by concentrating the sum of at most 10 among entries bounded by 3.

**Case $L=4$.** The only possibilities by (1) are $n=7,9$.

* For $n=7$, if a singleton endpoint has support size 3, choose it as $i$. There are at most five candidates and their overlaps sum to at most 6. If one overlap is 3, the others are at most 1 by (3), giving at most $8+3\cdot2+1=15$. Otherwise the bound is $3\cdot4+2=14$. If neither singleton endpoint has support size 3, both have support size at most 1, so $20+2b\le5\cdot4+2=22$. Choose a row of support size 4. There are at most four candidates and the overlap sum is at most $4+b\le5$, giving at most $8+4+2=14$.
* For $n=9$, (1) forces $b=0$ and $r_i=4$ for every vertex. Choose any $i$. There are at most eight candidates and the overlaps sum to at most 4. The bound is $8+2+6=16$, with equality only for eight candidates with overlaps $(3,1,0,0,0,0,0,0)$. In that event the candidate of overlap 3 needs one free sign to attain $-4$. That column has exactly two nonzero entries because $b=0$. At least one other candidate does not use this sign, so its event intersects the first with positive probability. The union has probability strictly below one.

**Case $L=3$.** By (1) and parity we must have $n=6$. There are four vertices outside the singleton, so $14+2b\le4\cdot3+2\cdot2=16$. If some row of support size 3 avoids all disjoint pairs, choose it. There are at most three candidates with overlaps summing to at most 3 and each at most 2, giving $4+2+1=7<8$. Otherwise $b=1$ and equality holds in the displayed bound. The unique disjoint pair meets all four vertices of support size 3. A singleton endpoint then has support size 2 and avoids this disjoint pair. Choose that endpoint. At most four candidates have overlap sum at most 2, giving $4+3=7<8$.

This exhausts the possibilities by (1). In every case some choice of signs makes $D_i\ge L$ and all signed degrees greater than $-L$. Alice implements these choices against the fixed pairing and wins.

[degreepair.py](degreepair.py) checks the finite overlap bounds and the small boards independently. For example, exactly 24 of the 945 pairings on five vertices work.

## 2. Allowing an adaptive opening

**Theorem.** Suppose $n\ge 2^{15}$ and the exceptions $U$ are edges supported on a set $W$ of at most $n/16$ vertices. Pair all the other edges arbitrarily. Alice can choose one red edge per pair so that she wins the degree game even when every edge of $U$ is blue.

Suppose Bob commits at the start of an Alice turn when all the edges outside $U$ are free. Count any singleton as part of $U$. Alice can choose her play based on the announced pairs, finishing them before playing on any remaining exceptions. Thus Bob cannot make this commitment if the opening has touched this few vertices, counting both endpoints of any singleton. Previous red edges among the exceptions can only help Alice. In particular this rules out committing after $r$ rounds when $4r+2\le n/16$.

**Proof.** Use the vectors $v_i$ and supports of Section 1 on the paired edges. Now $D_i=v_i\cdot s-e_i$ where $e_i$ counts edges of $U$ at $i$. For distinct vertices put $a(i,j)$ equal to the number of columns where the two entries are nonzero and opposite. As in (3),

```math
 \sum_{i\ne j} a(i,j)\le 2r_j\quad\text{for each fixed }j,
 \qquad a(i,j)+a(i,k)\le r_i+1
```

for distinct $i,j,k$. The second inequality holds because the opposite edge would have to be $jk$ in any shared column counted twice.

If $W$ is empty, the result follows from Section 1. Otherwise exclude $W$ and every vertex $i$ with $a(i,j)>(r_i+1)/2$ for some $j\in W$ distinct from $i$. The total support size excluded is at most $5\sum_{j\in W} r_j$. Indeed, for each additional excluded vertex charge $r_i<2a(i,j)$ to one such $j$. For any $j$ this costs at most $4r_j$ in addition to its own support.

Each pair contributes at least two nonzero entries. Also $r_j\le n-1-e_j$ and $\sum_{j\in W}e_j=2|U|$. Hence the remaining support sum is at least

```math
 \binom n2-|U|-5\bigl(|W|(n-1)-2|U|\bigr)\ge 3n(n-1)/16.
```

At most $n-1$ vertices remain. Choose one, $i$, with $L=r_i\ge3n/16$. Fix the signs on its support to give $D_i=L$, and choose all other signs independently and uniformly. At most one other vertex has $a(i,j)>(L+1)/2$, by the second overlap inequality. If present, this vertex is outside $W$.

For each $j\ne i$ with $a(i,j)\le(L+1)/2$, the conditional mean of $D_j$ is at least $-(L+1)/2-n/16$. It exceeds $-L$ by at least $(L-1)/2-n/16\ge n/33$. The random part is a sum of at most $n$ fair independent signs. Thus

```math
 \Pr(D_j\le-L)\le \exp(-n/2178).
```

For example, apply Markov's inequality to the exponential of minus the sum divided by 33, using $\cosh x\le\exp(x^2/2)$. The total probability of any such failure is at most $n\exp(-n/2178)<1/4$. The last function decreases from the stated threshold onwards.

For the possible exceptional $j$, the mean is at least $-L$ and the remaining sum of signs is symmetric. If the mean exceeds $-L$, the probability of $D_j>-L$ is at least one half. Otherwise $a(i,j)=L$ and the entries at $j$ are opposite on the entire support of $i$. The edge $ij$ is paired, since both vertices are outside $W$. Its partner must contain $i$ but not $j$. Otherwise the column containing $ij$ has a nonzero entry at $i$ without an opposite entry at $j$. Hence the entry at $j$ on this column has a free sign. A nonempty sum of independent fair signs has probability at most one half of being zero, by conditioning on all but one sign. Thus the probability that $D_j>-L$ is at least one quarter.

With positive probability all signed degrees are greater than $-L$. This proves the theorem, since $D_i=L$.
