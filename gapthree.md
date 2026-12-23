# Three exterior vertices with individual bounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [same commitment rule](gapodd.md) and row bound one, with $g\ge3$ odd exterior vertices. Suppose at commitment Bob designates three exterior vertices, each to finish with score at most an integer $L\ge1$. There is no condition on the other exterior vertices.

**Claim.** Alice prevents this plan whenever $m\ge 3g+4L-7$.

Use the same matching opening, possible since $m\ge g+3$. Suppose Bob commits after $s\le g$ rounds. Name the designated vertices $x,y,z$, taking $x$ incident to a red edge if any of the three is. Let $r_i$ indicate an initial red edge at $i$, and $c$ an initial red crossing at $x$.

Alice takes crossings at $x$ until none remain there. After the last reply let $C$ be the total number of red crossings at $x$, $X$ the total number of blue crossings elsewhere, $I$ the number of internal exterior blues missing $x$ and $Y$ the number of internal exterior blues meeting $x$. Include moves before commitment. There is a last reply since $m$ exceeds the number of opening rounds and only crossings at one exterior vertex have been requested by Alice.

The number of blue exterior moves is $s-1+C-c$. Counting by type gives
```math
2C=m+c+X+I+Y-(s-1).
```
The score at $x$ is $r_x+X+I-(s-1)$ by counting each red move here against a blue move. No score subject to an upper bound can exceed it at an Alice turn, so
```math
X+I\le L+s-1-r_x.
```

At least $C-X$ rows have a red crossing at $x$ and no blue. Such a row must have exactly that one red edge by the row bound. Alice can play the crossing at $y$ in every such row. Bob must reply in the row, where no other edge meets $y$. Thus the current score at $y$ plus $C-X$ is at most $L$. A separate attack gives the same inequality at $z$. Their current scores sum to at least $r_y+r_z-X-2I-Y$. It follows that
```math
\begin{aligned}
m&\le 2L-r_y-r_z-c+(s-1)+2X+I\\
 &\le 4L+3(s-1)-2r_x-c-r_y-r_z.
\end{aligned}
```
If $s=g$, every exterior vertex has a red crossing, giving $m\le4L+3g-8$. If $s=g-1$, at least two of the three are red-touched, so $r_x=1$ suffices for the same bound. Smaller $s$ give it directly. This proves the claim.

In particular for five extra vertices and $m\ge16$, no partition chosen at commitment into pairs with nonpositive sums and singletons of score at most two can work. Either there is one singleton, covered by the [one-singleton argument](gapodd.md), or there are at least three. The analogous statement holds for three extra vertices with singleton bound one and $m\ge6$.
