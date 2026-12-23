# A quadratic delay before balanced blocks can be guaranteed

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the balanced crossing blocks](balblock.md) in the signed degree game on $K_n$. A declaration means choosing vertex pairs with one singleton for odd order and guaranteeing that every block between two pairs and every block between a pair and the singleton finishes equally divided. The pairs can be chosen using the entire history so far. Bob's moves are unrestricted before the declaration.

Let $m=\lfloor n/2\rfloor$. Choose positive integers $k,d$ and put $s=m-k-2$. Assume
```math
 k\le 2d\le n-k,\qquad
 s\ge2,\qquad
 \binom{s}{2}>kd+(d+1)s .
```
**Theorem.** Alice can exclude a declaration after any of the first $kd$ complete rounds. More precisely, if Bob declares then and maintains the guarantees, Alice can force the maximum plus minimum of the signed degrees to be at least two.

In particular Alice can do this for $(1/54+o(1))n^2$ rounds as $n$ tends to infinity. The result concerns commitments to the indicated crossing counts. It allows arbitrary play within that restriction, including any choices of the internal signs. It does not exclude other strategies seeking only a symmetry of the final scores.

## Playing the opening

Fix $k$ centers and allow Alice only edges joining a center to a noncenter. Play exactly $d$ red edges in each center's row. After each blue, give priority to its row if it belongs to one and that row still needs a red. Otherwise take any unfinished row.

Indeed immediately after each red move every row still needing a red has at most as many blues as reds. The next blue increases one count by at most one, so before the next red an unfinished row has at most $2(d-1)+1$ occupied edges among its $n-k\ge 2d$. Responding as directed preserves the invariant. This guarantees the full opening if there is no declaration.

## After a declaration

Use the [height argument](balblock.md#how-to-change-one-pair). No crossing block can have more red than blue at the start of an Alice turn. The internal edges of the pairs must finish with $\lceil m/2\rceil$ reds and therefore can have a red surplus of at most $m\bmod 2$ now, again by taking moves repeatedly in the same set. Hence at most one crossing block $D$ has a blue surplus, necessarily one. Leave $D$ to the end. On any balanced crossing block Bob must reply in that block.

Each internal red uses a different center, so at most $k$ internal edges are blue. Choose $s$ candidate pairs, each with internal edge red or still free and none touching $D$ if present. This is possible since the latter exclusion removes at most two further pairs.

Finish all previously touched four-edge blocks other than $D$. Each completed block either contributes nothing or contributes $+2,-2$ at the two members of a single pair. In a block with just one previous red and one blue, do this so that any such nonzero contribution goes to a pair with $+2$ at a center. If the two previous moves shared an endpoint, Alice can make the contribution zero. If they were disjoint, she can choose which endpoint of the old red gets $+2$.

Thus the height of every pair ignoring $D$ and the singleton blocks is at most $2d$. At a center every contribution of $+2$ used at least one previous red there, and there were at most $d$. At a noncenter each contribution of $+2$ used two previous reds since it came from an already full block. There were at most $k\le2d$ previous reds there. These bounds on positive contributions at each member bound the height, since the total on a pair is zero.

Finish all singleton blocks other than $D$ if there is a singleton. Write $\epsilon=n-2m$. The heights are now at most $2d+\epsilon$, and each candidate's height has parity $\epsilon$.

## Making one height larger

Among the candidates there are at least $\binom{s}{2}-kd$ fresh four-edge blocks. In fact each previously played block there already contained a red, and $D$ misses the candidates. On a fresh block Alice can direct the change outward at both pairs and insist on one change. This increases the height of one pair by two, leaving the other unchanged.

Play these blocks until the first time a height reaches $2d+4+\epsilon$. This occurs because before reaching that height each candidate could absorb at most $d+1$ increases and there are more than $(d+1)s$ available. At the stopping time one pair $X$ has this height and every other candidate has height at most $2d+2+\epsilon$.

In the rest of the fresh blocks protect $X$ and direct all changes elsewhere inward, with either direction allowed at zero. This preserves $X$ and the upper bound for every other candidate. Each noncandidate stays at most at $2d+\epsilon$, ignoring $D$ throughout. Now secure the internal edge at $X$ in red if it was not already red. Finish the internal moves. If $D$ was present, the remaining internal moves had to split equally so Bob must answer there when Alice plays there. Finally complete $D$ if present. It can add at most two to the height at a noncandidate, so every pair other than $X$ finishes at least two below $X$.

Writing $H$ for the final height of $X$, its scores are $1\pm H$. Every score is at least $1-H$ even allowing for negative internal signs elsewhere, and the maximum is $H+1$. This proves the claimed comparison.

## Choice of parameters

For $n\ge96$ take $k=\lfloor n/6\rfloor$ and $d=\lfloor 2k/3\rfloor-2$. Then $k\ge16$ and $k\le2d\le n-k$. We have $s\ge2k-2$. At $s=2k-2$ the difference in the block count is
```math
 \binom{s}{2}-kd-(d+1)s
   =2k^2-7k+5-d(3k-2)
   \ge k/3+1 .
```
The difference is increasing thereafter. This gives $kd=n^2/54+O(n)$.
