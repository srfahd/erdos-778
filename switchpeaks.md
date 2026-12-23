# Identical degrees of both colors can give opposite winners

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_n$. Let $D_n=2a_n-(n-1)$ use the [first-player guarantee for one maximum](singlepeak.md).

**Theorem.** For any integer $k$ with
```math
                  D_{n-2}+3\le k\le n-4
```
there are two legal histories of $2(k+1)$ moves with all the following properties.

* The same player, Alice, moves next. Each vertex has **exactly the same red degree and the same blue degree** in both positions, in the same labeling.
* The red edges are identical. The blue edges differ by just one switch on four vertices. Even the two blue graphs are isomorphic.
* Alice wins from one position and Bob from the other.

The two histories can agree through the first $2k-1$ moves. Thus the transition can occur after only $2D_{n-2}+8$ moves in all sufficiently large orders, by taking $k=D_{n-2}+3$. This is $O(\sqrt{n\log n})$ by the [upper estimate](singlepeak.md#counting-the-exceptional-orders). The result concerns reached positions. Neither history is asserted to be forceable against optimal play.

## Construction

Choose four distinct vertices $x,y,u,v$. In both games take the same $k+1$ red edges from $x$ to vertices other than $y,u$, in the same order. Play the same $k-1$ initial blue edges from $y$ to vertices outside these four. Both lists exist by the upper bound on $k$. Interleave the moves in the usual alternating order, using the following last two blue moves.

| Position | Penultimate blue | Last blue |
| --- | --- | --- |
| I | $xu$ | $yv$ |
| II | $xy$ | $uv$ |

All these plays are legal. The blue degrees agree, and interchanging $v,x$ in the blue graph of I gives the blue graph of II. The signed scores are $k,-k$ at $x,y$ and have magnitude at most one everywhere else.

## Comparison

For $k>D_n+7$ this follows directly from [the projection theorem](peakprojection.md#using-the-structure-of-the-earlier-moves) with $H$ consisting of $x,y$ and $r=3$. The only possible claimed edge outside is $uv$. The reduced set consists of the two vertices of $H$, so the test is just the sum of their scores, initially zero. To get the stated smaller threshold we give the full two-vertex argument.

In I Alice takes $xy$, increasing the sum by two. In II the edge is already occupied. In both positions the two vertices have free degrees of the same parity, since their scores have the same parity on a clique. Pair off the remaining edges at each of them separately. If each has one leftover, pair the leftovers together. In I Alice enforces these splits, and in II Bob does. With the splits, the sum is two in I and zero in II.

Each player enforcing splits also caps the opponent on the remaining $m=n-2$ vertices, using [the cap with previous moves](starrace.md#a-cap-on-a-board-with-previous-moves) and the [spare rule](adaptive.md#1-a-stronger-game). In I no blue edge lies in that clique, and in II no red edge does. Thus even allowing both links to $x,y$ to the opponent, the opponent's excess is at most $D_m+2$ at each outside vertex.

In I the final signed red excess at $x$ is at least $k$, strictly beating this outside bound. In II the blue excess at $y$ is at least $k-1$, at least the outside bound. The pair sum comparison covers the two vertices themselves. Hence Alice wins in I and Bob in II.
