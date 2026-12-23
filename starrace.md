# When a lead at one vertex decides the comparison

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_n$, $n\ge4$. For a player aiming at a vertex $x$, let $d_i$ denote current degree in that player's color minus degree in the other color. We ask whether that player can make the final degree at $x$ alone strictly larger than the other player's entire maximum degree.

Write $a_n,b_n$ for the [individual peak guarantees](singlepeak.md) going first and second. Set $D_n=2a_n-(n-1)$. Consider any position after equal numbers of moves in which every move by Alice so far has been at $x$. Alice moves next. Let $k$ count the moves by Bob off $x$, so that $d_x=k$ in Alice's colors. His other moves are unrestricted.

**Theorem.** The following bounds hold uniformly in the length of this opening.

* For $k\le D_n-4$, Bob can prevent a strict victory at $x$.
* If some $y\ne x$ has $d_x+d_y\le0$ with $xy$ already claimed, Bob can prevent a strict victory at $x$ for every $k$.
* Excluding the pair in the second assertion, if $k>D_n+4\sqrt k+10$, Alice can force a strict victory at $x$.

The third assertion gives a win in the original comparison. The first two only exclude one vertex as a witness. Since $D_n$ tends to infinity by [the degree lower bound](walkpeaks.md), the relative width of the uncertain range tends to zero. The parameter is the actual game value for a single maximum. Its asymptotic leading term in $n$ is not assumed known.

## A cap on a board with previous moves

On any $m\ge2$ vertices, one player can keep the final degree of the other player in this clique at most $a_m+q_i$ at each vertex $i$, where $q_i$ is the degree there in the **other** color before starting this task. This works in either starting order. Indeed simulate the capping strategy as second player from the empty board, treating all old moves as still free. Feed each actual opposing move into the simulation. If the simulated response is unavailable, take any free edge instead, keeping the replacement available in the simulation. Also take such an extra edge if required to move first. Every simulated own move is occupied in reality, so every new opposing move is legal in the simulation. Complete the simulation hypothetically when real play ends. Every new opposing move has been counted. The cost of the old opposing moves is at most $q_i$.

Similarly if the only old moves in a clique are one's **own**, a guarantee of degree $b_m$ in one's own color remains available. In this case every simulated own move is one's own in reality, including those made after the actual board fills. These strategies can be combined with [splits](adaptive.md#1-a-stronger-game) on the other edges in the usual way.

## Denying a victory at the center

Pair the remaining spokes at $x$, conceding an odd leftover to Alice. Bob plays for $b_{n-1}$ on the leaves. All earlier leaf moves were blue. Thus the maximum blue-minus-red score among the leaves at completion is at least
```math
      2b_{n-1}-(n-1)\ge 2a_{n-2}-(n-1)\ge D_n-4 .
```
We used the [successive-order inequalities](singlepeak.md). The red-minus-blue score at $x$ is at most $k+1$ and has the parity of $D_n$. Hence it is at most $D_n-4$ under the first hypothesis.

For the second assertion pair the remaining edges meeting $x$ or $y$ in any order. All contribute one incidence to that pair. An odd leftover adds at most one to the current sum, and in that case the current sum is odd. The final sum is nonpositive.

## Isolating the heaviest opposing star

For the positive assertion let $l_i$ count blue moves at leaf $i$ missing $x$. Choose a leaf $y$ with largest $l_y$. Then
```math
                 \sum l_i=2k,\qquad
                 l_i\le (k+1)/2\quad(i\ne y),
```
since two distinct vertices share at most one of the $k$ edges.

Alice protects $x,y$ as in [the marked star argument](starprice.md). If $xy$ is free then $d_x+d_y=k-l_y\ge0$. Take $xy$, giving a sum at least two. If it is already occupied the sum is positive by hypothesis. Pair the remaining edges at $x$ among themselves and do the same at $y$. Split the two leftovers together if both occur. With just one leftover and $xy$ already occupied Alice plays that leftover on her first turn. With just one leftover after taking $xy$ she may concede it. Thus the final pair sum is positive and the final $d_x$ is at least $k-1$.

Among the other vertices set aside the $h$ with $l_i>\sqrt k$, so $h\le 2\sqrt k$. Call the remaining $m=n-h-2$ vertices ordinary. We have $m\ge2$ by $n\ge k+1$ and the hypothesis on $k$. For each of the $h$ exceptional vertices split its free edges to ordinary vertices in pairs with at most one leftover. Count every edge inside the exceptional set against Alice. At each exceptional vertex
```math
       d_i\ge -l_i-2-(h-1)-1\ge -(k+1)/2-2\sqrt k-2.
```
The two links to $x,y$ cost at most two, and the losses from past blue edges to ordinary vertices are included in $l_i$. Adding $k-1$ gives a positive sum by hypothesis.

On the ordinary clique use the cap with previous moves. The blue degree there at $i$ is at most $a_m+\sqrt k$. Thus including every outside edge,
```math
       d_i\ge -D_m-2\sqrt k-h-2\ge -D_n-4\sqrt k-3.
```
Indeed $D_j\le D_{j+2}$ and $D_j\le D_{j+1}+1$ by [the individual transfers](singlepeak.md). This again gives a positive sum with $x$. At each turn Alice answers an opening of a reserved pair by its mate, plays on the ordinary clique after blue there and uses a spare otherwise. This secures all the bounds simultaneously. Thus $x$ beats every blue degree.

## A consequence during arbitrary play

Suppose either player is to move. Take current scores in that player's colors. Let $q$ bound the maximum opposing degree **off** $x$, meaning in the clique with $x$ deleted. If
```math
                      d_x\ge D_{n-1}+2q+1 ,
```
the player can guarantee at least a tie at $x$. A strict inequality guarantees a strict victory there. Split the remaining spokes, taking the odd leftover first if present. This preserves $d_x$. The cap on previous moves applied to the other vertices bounds every opposing excess there by $D_{n-1}+2q+1$. The score at $x$ is itself positive, proving the claim.

Thus a winning red strategy cannot allow Bob to move with blue excess at least $D_{n-1}+3$ at any vertex while the red moves still form a matching. This bound applies to each prefix under consideration in [the intersection argument](peakintersection.md) with a red matching.
