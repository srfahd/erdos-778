# Bob wins the maximum-degree game on a set of lower density at least three quarters

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice and Bob alternately color one free edge of $K_n$, Alice first in red and Bob second in blue, until the board is full. Alice wins if and only if the maximum red degree is strictly greater than the maximum blue degree. Write $A$ for the set of orders at which she has a winning strategy.

[Malekshahian and Spiro](https://arxiv.org/abs/2410.18304), Propositions 9 and 10, proved that if $m\in A$ and $m\ge3$, then $m+1,m+2\notin A$. They deduced lower density at least $2/3$ for Bob. [Cambie and Provoost](https://arxiv.org/abs/2505.03497) conjectured in particular that only 2 and 3 belong to $A$.

**Theorem.** If $m\in A$, $m\ge4$ and $m\not\equiv3\pmod4$, then $m+3\notin A$. Consequently

```math
 \limsup_{N\to\infty}\frac{|A\cap[1,N]|}{N}\le\frac14.
```

The result is partial. It does not determine $A$.

## 1. A strict win on the smaller board

Bob will play first in blue on a copy of $K_m$, called the core, using Alice's winning strategy there with colors reversed. Every first edge is equivalent by symmetry. Denote the two final maximum degrees on this board by $b$ for blue and $r$ for red. Thus $b\ge r+1$.

If $m=2k$ and $b\le k$, then $r\le k-1$ and every core vertex has exactly $k$ blue neighbors. This would give blue degree sum $2k^2$, whereas Blue, moving first, has degree sum at most $\binom{2k}{2}+1<2k^2$ for $k\ge2$.

If $m=2k+1\equiv1\pmod4$ and $b\le k+1$, then $r\le k$. Each red degree is at most $k$ and the average equals $k$, since the two players have equal edge counts. Thus both graphs are regular of degree $k$, which contradicts strict victory. In both allowed cases we have

```math
 b\ge \lceil m/2\rceil+1.
```

## 2. Three extra vertices

Write $p,q,v$ for the three vertices off the core and $x,y$ for distinct core vertices when needed. After two rounds Bob arranges a blue edge $pq$, a blue first move in the core, a red edge $vx$ and just one more red edge of one of these forms.

| Case | Second edge in the red description |
| --- | --- |
| I | $vp$ |
| II | $vy$ |
| III | $py$ |

Indeed name Alice's first edge $01$ and take $23$. If her next edge meets these four vertices, put $p,q$ at 2 and 3 in a suitable order. Name 0 and 1 as $v,x$, taking $v$ to be the touched endpoint if one was touched. This gives one of the three rows, and Bob starts the untouched core. If her next edge is disjoint, name it $45$. Take $06$ with a fresh vertex 6, possible since $m+3\ge7$. Now $p,q,v,x,y$ are $0,6,4,5,1$ respectively. This is case III with the core already started by $23$. The two red edges have exchanged their roles.

On the core Bob continues his first-player strategy. On the other edges he responds to each red choice by taking its mate in the following pairs.

* **I.** Pair $pz,qz$ for each core vertex $z$. Pair the unclaimed edges incident to $v$ among themselves.
* **II.** Pair $pz,qz$ for each core vertex $z$, and pair $pv,qv$. Pair the remaining free edges incident to $v$ among themselves.
* **III.** Pair $pz,qz$ for each core vertex $z\ne y$. Pair $pv,qv$ and pair $qy,vy$. Pair the remaining free edges incident to $v$ among themselves.

When a list of free edges at $v$ has odd length, leave one unpaired and allow Alice to take it. Bob may pass on that move or when Alice takes the last core edge. To implement a pass, take any free edge and ignore this extra blue edge in the simulation. If the simulation later asks for an already blue edge, take another spare edge instead. Alice's real moves remain legal. If the board fills first, finish the simulation hypothetically. Its blue edges are real blue edges and its red edges include all real red edges. This justifies analyzing the simulated play.

## 3. Comparing degrees

Each core vertex gains at least one blue edge and at most two red edges. In case III the special vertex $y$ has one red edge $py$ and a split pair $qy,vy$. So the full blue maximum is at least $b+1$, while any red degree in the core is at most $r+2\le b+1$.

Let $d(w)$ be red degree minus blue degree on the full board. The blue edge $pq$ contributes $-2$ to $d(p)+d(q)$. The paired edges $pz,qz$ contribute zero. In case I, $pv$ is red and $qv$ adds at most one. In case II the two edges to $v$ cancel. In case III they cancel and $py,qy$ contribute at most two. Thus $d(p)+d(q)\le0$, so each of $p,q$ has red degree at most the blue degree of the other.

In cases I and II, $v$ has two red edges and $m$ edges left to split. In III it has one red edge, one split pair $pv,qv$, at most one red edge $vy$, and $m-2$ further edges to split. In every case

```math
 \deg_R(v)\le 2+\lceil m/2\rceil\le b+1.
```

This proves the transfer.

## 4. Counting the exceptions

List the elements of $A$ from 4 onwards in increasing order. Consecutive gaps are at least three by the quoted results. A gap of three must start at residue 3 modulo four and end at residue 2. Between any two gaps of three there must therefore be a gap of at least five, since gaps of four preserve the residue. In any list of $j$ consecutive gaps the sum is at least $4j-1$. This proves the claimed upper density and hence lower density at least $3/4$ for Bob.

## 5. The remaining parity

For $m=2k+1\equiv3\pmod4$, a strict core win with $b\le k+1$ would force all blue degrees to equal $k$ except one of degree $k+1$. Indeed all are at least $k$ and their sum is $mk+1$. The argument in Section 3 controls every red degree except possibly that of $v$. Failure would require $v$ to reach $k+3$ and the unique blue maximum of the core to gain only one blue edge. This describes a limitation of the strategy. It gives no Alice win.

## 6. Reproduction

[degree.py](degree.py) checks every second red edge after $01,23$ and every orientation of the exterior pairs for the three canonical rows, for $4\le m\le12$. This includes the exterior inequalities even in the exceptional residue class. The checks are illustrative. The argument for all $m$ is in Sections 1–4.
