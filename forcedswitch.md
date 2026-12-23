# The same two available moves, with opposite compulsory choices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) and the [one-maximum value](singlepeak.md) $D_n=2a_n-(n-1)$.

**Theorem.** For every sufficiently large $n$, choose either player to move. There are two legal histories of equal length at which

* the chosen player is next and has exactly the same edges in both histories,
* the other player has changed just two edges by a switch, preserving both color degrees at **every labeled vertex**,
* two particular edges $xz,xw$ are still free in both games,
* in the first position $xz$ is the **unique** winning move and in the second $xw$ is the **unique** winning move.

The histories may be identical up to the last four moves and have length at most $6D_n+83$. Thus even a priority order on all edges chosen from the labeled degree vectors, taking the first available edge, cannot play optimally from every winning position. The result holds separately for each player. It makes no claim that either position must occur against optimal play from the empty board.

## The histories

Call the chosen player active. Put $\delta=0$ if Alice is active and $\delta=1$ if Bob is active. Count scores as active degree minus opposing degree. Choose an integer $k$ with
```math
 k\ge\max(18,D_n+16),\qquad k\equiv n-1\pmod2,\qquad 4k+6\le n.
```
For all sufficiently large $n$ take $k=D_n+16$ by the [upper](singlepeak.md) and [lower](walkpeaks.md) bounds.

Fix four vertices $x,y,z,w$ and call the others outside vertices. In both positions give the active player $k+1-2\delta$ edges from $x$ to the outside, and an outside matching of $2k-8+2\delta$ edges. In the first position give the opponent the following edges.

* Take $xy,yz,zw$.
* Give $y$ exactly $k-3$ outside neighbors. Give $z,w$ the same $k-4$ outside neighbors and give $w$ one further outside neighbor $u$.
* For $\delta=1$ add one edge joining two outside vertices missed by the matching.

There is room for the matching and the extra edge since $n-4\ge4k+2$. Outside neighbor sets of different vertices may overlap. In position II interchange $z,w$ in the opponent's graph, replacing $yz,wu$ by $yw,zu$. The active player has $3k-7$ edges, the opponent $3k-7+\delta$. Interleave the lists with Alice first and the switched edges last in the opponent's list. The four scores are
```math
                  k-2\delta,\quad 1-k,\quad 2-k,\quad 2-k .
```
All other scores have magnitude at most four. The length is $6k-14+\delta$.

## Test every possible first move

Work in I. **After** any active move apply [the projection theorem](peakprojection.md#using-the-structure-of-the-earlier-moves) with $H$ the four vertices, $r=6$. The previously played outside graph now has maximum degree at most two. The largest magnitude $M$ is at least $k-2>D_n+13$ and at most $k+1$. Every vertex of $H$ still has magnitude at least $k-3$, so the projection retains all four. This use after the move is important because a crossing need not already be represented by a singleton.

Before the move the projected edges are $xz,xw,yw$ and a singleton at $z$. In fact the parities of the free crossings follow by subtracting the played degree and free internal degree from $n-1$. An internal move removes its edge, a crossing toggles the corresponding singleton, and a move wholly outside leaves the projected board unchanged. Increment the score at every retained end and let the opponent play next.

Throughout the resulting small game $x$ is the unique maximum, with the minimum among the other three. Subtract $k-2\delta$ from the score at $x$ and add $k$ at the others to obtain offsets $c$ starting at $(0,1,2,2)$. In both cases the active player wins precisely when
```math
                 c_x+\min(c_y,c_z,c_w)>0
```
at exhaustion. Indeed this sum is the actual sum of extremes plus $2\delta$. The actual sum is even and Bob wins ties, which accounts for the shift.

The following table gives the minimax value of this offset sum. A dash denotes no retained endpoint. After any incorrect first move the opponent can take $xz$.

| First move | $xz$ | $xw$ | $yw$ | $x$ | $y$ | $z$ | $w$ | – |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Value | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

For a reproducible check run `python3 -B forcedswitch.py`. [The recursion](forcedswitch.py) takes the minimum over the opponent's available moves and the maximum over the active player's, using the displayed sum at a leaf. It has at most five moves after the initial choice. Position II follows by symmetry. A single priority order would have to place each of $xz,xw$ strictly before the other, proving the last assertion.
