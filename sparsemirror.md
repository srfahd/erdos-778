# A sparse obstruction to the ordinary mirror response

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [two-center game](duel.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), fix the pairing of the $m=n-2$ leaves and the usual spoke rule. In the [odd-order single-center game](duelodd.md), use $m=n-3$ paired leaves and the prescribed separation of $y,t$. Write $b=0$ for the two-center case and $b=1$ for the single-center case. Put
```math
 M=m-2,\qquad L=\sqrt{2M\log(M+6)}.
```

**Proposition.** Let $1\le k\le\lfloor M/2\rfloor$ and suppose
```math
 k>L+b+((M-k)\bmod 2).
```
Alice can choose her first $k$ interruptions as a star meeting $k$ different partner pairs away from its hub. If Bob follows the opening and spoke rules and answers each by its partner image, Alice wins strictly even if Bob is unrestricted thereafter. Her next move is the internal edge at the hub. This is her only internal interruption. Every interruption touches one of its two ends, using the definition restricted to the paired leaves in the single-center game.

For example, for $M\ge48$ use $k=\lfloor L\rfloor+3$. Indeed $\log(M+6)<M/8-2+8/M$ holds at 48 since $\log 54<4$ and persists by differentiation. Thus $L<M/2-4$. In particular only $O(\sqrt{n\log n})$ mirrored interruptions before the internal edge are needed, and no two use the same pair of pairs. Subsequent ordinary interruptions while the last spoke is free may break the single-orbit restriction.

## An exterior estimate

Consider edges on $M$ vertices with at most $M$ free incidences per vertex. A single move incident to just one vertex is allowed as well, counted in this bound. Bob may take up to two blue moves before Alice's first turn. After that Alice and Bob alternate, with skipped blue turns allowed. Alice can ensure every final blue-minus-red score **from these moves** is at most $L$.

Set $\lambda=\sqrt{2\log(M+6)/M}$, $c=\cosh\lambda$ and $q=\tanh\lambda$. At a vertex of current blue-minus-red score $s$ with $d$ free incidences use weight
```math
 e^{\lambda s}c^d.
```
A blue or red incidence multiplies the weight by $1+q$ or $1-q$, respectively. Initially each weight is at most $c^M$. The first two blue choices increase the sum by at most $2qc^M$ and $2q(1+q)c^M$. Thus the sum when Alice first moves is at most $(M+6)c^M$.

Alice always takes a free edge maximizing the sum of endpoint weights. This reduces the total by $q$ times that sum. Since no weight increased, the next blue choice cannot increase the total by more. The estimate follows from $\log\cosh\lambda\le\lambda^2/2$, obtained by integrating $\tanh u\le u$ on the positive half-line. At the end
```math
 s\le \frac{\log(M+6)}{\lambda}+\frac{M\lambda}2=L.
```

## The attack

In the two-center game leave the mate $S$ of Bob's first blue spoke untouched. Choose a pair $A=aa'$ avoiding its leaf. As in [the full-board construction](mirrorlimit.md), open all other spoke pairs to obtain signs $2,-2$ on $a,a'$ and zero on every other leaf, counting $S$ provisionally red. In the pair of its leaf, if any, choose the opposite spoke orientation at the other center. The singleton, if present, receives opposite signs.

In the single-center game leave $S=xt$ untouched. Play all separated pairs $yu,tu$ first, equally often at $y$ and $t$, and then open all spoke pairs in the paired set. Choose any $A$ and give it signs $1,-1$. Each other pair has opposite signs of magnitude one.

Choose $k$ other nonsingleton pairs. From each choose a member $w$ and take $aw$ in red. Its blue reply is $a'w'$. Now take $aa'$ in red. The scores on $A$ are
```math
 k+3-b,\qquad -k-1+b.
```
The remaining crossings from $A$ to the $M$ outside leaves number $M-k$ at each endpoint. Pair them separately at each endpoint, pairing the two leftovers together if necessary.

Answer every blue opening of one of these crossing pairs with its mate. On the first blue move elsewhere, take $S$ if it remains. On the outside leaves use the exterior estimate on their complete graph, including $S$ as a single edge at its leaf if applicable. When $S=xt$ it has no outside leaf and can be ignored in the estimate. At most two blue exterior moves occur before the first greedy red move, since only the priority given to $S$ can postpone the response, and taking $S$ red never increases a weight. Crossing pairs played in the meantime do not affect the exterior estimate.

After these other moves are exhausted, if Alice must open a crossing pair herself she may use the ordinary spare move rule. Take a mate on any blue opening, otherwise any crossing still free. Each crossing pair contains at least one red. In particular every new red move made while $S$ is free is a crossing, so there is no second internal interruption.

The final sum on $A$ is at least two, and the score of $a$ is at least $k+3-b-((M-k)\bmod 2)$. Each outside leaf loses at most two on its two links to $A$, including any played in the star. Its spoke contribution excluding $S$ is at least minus one, and the remaining loss is at most $L$. Thus every outside leaf has score at least $-3-L$. The centers in the two-center game have scores at least minus two. In the single-center case $x,y,t$ also have scores at least minus two. By hypothesis the score of $a$ exceeds $3+L$, so it has positive sum with every other score. This proves a strict win for Alice.

## Check

Run `python3 -B sparsemirror.py`. The [test](sparsemirror.py) checks the prefix, pair counts, minimal admissible $k$ and final estimates for a range of orders and every initial two-center blue choice in a canonical pairing. The potential proof and its asymptotic conclusion are independent of these finite checks.
