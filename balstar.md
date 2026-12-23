# Even a completed star can be too early to choose the pairs

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the balanced crossing blocks](balblock.md) in the signed degree game on $K_n$, now with $n\ge10$. Suppose Alice has so far played only edges incident with a single vertex $x$, and Bob has just replied. If Bob now declares a pairing, with one singleton for odd order, and guarantees every crossing block will split evenly, Alice can force
```math
 \max d+\min d\ge2.
```
This holds at any such time, including after the last free edge at $x$ has been taken. Bob's previous moves are unrestricted. Thus Alice can exclude a declaration under those rules throughout her star opening, for at least $\lceil(n-1)/2\rceil$ rounds.

## The blocks on declaration

Let $m=\lfloor n/2\rfloor\ge5$. By [the surplus argument](balblock.md#how-to-change-one-pair) each crossing block contains at least as many blues as reds. The $m$ internal edges have to contain $\lceil m/2\rceil$ reds in total, so the current red surplus there is at most $m\bmod 2$ by the same repeated-play argument. Since the total numbers played are equal, at most one block can have a blue surplus, necessarily one. Call this block $D$ if present.

Alice can finish balanced blocks in any order, with an immediate reply in the same block forced after each red move. Use the same height notation as in [the first-round proof](balblock.md). If $x$ is the singleton, there is no internal red and hence no internal blue or $D$. Every block with the singleton is full or fresh, and all four-edge blocks are fresh. Finish the singleton blocks to obtain height one everywhere, then use the height-one procedure and take the internal edge of the high pair in red.

Otherwise let $A$ be the pair containing $x$ and let $U$ denote the collection of the other $m-1$ pairs. The internal edge of $A$ is red or free. If it is free, all internal edges are free and there is no $D$. If it is red, then either one other internal edge is blue and there is no $D$, or all other internal edges are free and $D$ exists.

Finish every four-edge block from $A$ except $D$ so that its contribution on the other pair is zero. For a full block both reds were at $x$. In a block with a red and a blue, Alice can choose her second red to meet the other vertex of the opposite pair from the first red. For a fresh block use the protection rule. In each case the two reds meet different vertices of the opposite pair. All four-edge blocks within $U$ are fresh except possibly $D$.

## When the internal edge at the center is free

Finish any singleton blocks so that all heights on $U$ are zero in even order or one in odd order. Write $a=0,1$ respectively. If the height of $A$ is already at least $a+4$, keep all the remaining changes within $U$ directed inward, using either direction at height zero. No height in $U$ exceeds $a+2$. Then take the internal edge of $A$.

Otherwise play fresh blocks within $U$, always taking a change outward at one of their two pairs. Stop at the first height $a+4$. It is reached since $|U|\ge4$ and there are more than $|U|$ blocks available, each contributing one increase of two. At that time the pair reaching this height leads all others by at least two, including $A$ by parity. Protect this pair in every remaining block and direct changes inward elsewhere. Take its internal edge. In either case the comparison follows from the gap of two.

## When the internal edge at the center is red

If $D$ has just one free move, it must finish red. Count this contribution in advance. A four-edge block of this kind must touch $A$, and its contribution to the opposite pair $B$ has height zero or two. Set aside any singleton contributions for later.

If all heights in $U$ are zero at this point, use [the height procedure](balblock.md#obtaining-one-high-pair) within $U$, starting from two pairs touching neither $D$ nor a blue internal edge. There are two such pairs since $|U|\ge4$ and those two exclusions cannot both arise. The procedure tolerates the possible missing block $D$ away from those two pairs. If instead $B$ has height two, take $X=B$. All four-edge blocks in $U$ are then fresh. First play the blocks not touching $X$ with changes directed inward, keeping heights at most two. Then on each block at $X$ raise its height or return the opposing height to zero, protecting zero opponents. In either construction $X$ leads all other pairs of $U$ by at least two, still excluding singleton contributions.

If there is a singleton, finish its blocks other than $D$, adding one outward at $X$. Even if $D$ itself is a singleton block, the effect of this final edge cannot break the gap of two. If there is no $D$, take the internal edge at $X$. All negative pairs, meaning pairs with blue internal edge, finish at least two below $X$ in height, since $A$ is positive.

With $D$ present, play the $m-1$ remaining internal moves before finishing $D$. They must split equally, so Bob must answer on them. Secure $X$ in red. If $D$ is a four-edge block within $U$, at least one internal edge of its two pairs is still available after the first internal round. Secure that edge in red as well.

Finally finish $D$. If it had a single free edge, its contribution has already been allowed for. Otherwise it had just one blue edge played and is a four-edge block. At least one of its pairs is positive, either $A$ or a pair secured in the preceding step. As in [the delayed block argument](balblock.md#using-the-opening), Alice can protect whichever of its pairs is negative. The height of $X$ is unaffected. Every negative height is therefore at least two below some positive height, proving the comparison.
