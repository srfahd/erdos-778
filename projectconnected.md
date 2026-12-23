# Connectivity at every projection

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [iterated projection](projective.md) in the residual game. Bob can force a strict win playing second but cannot force a heavy win playing first. At any stage after omitting repeated pairs let $G$ have the retained vertices and only the ordinary edges between them. Count a component as active if some remaining move has an endpoint there. This includes an isolated vertex with a single move.

**Theorem.** If the projected board has at least four moves, $G$ has only one active component. With two moves a separation requires two single moves at distinct vertices of score minus one. At the end of projection any nonempty $G$ is connected, regardless of board size.

In particular, for an original board with at least four moves, a vertex of free degree two and score zero cannot be a cut vertex of the active graph. Deleting it leaves two single moves at distinct neighbors, so no pairs are omitted and both sides of any separation remain active. More generally one can delete any collection of vertices of initial free degree plus absolute score at most two and apply the theorem after cancelling identical moves. A component with an ordinary edge always stays active at that stage.

## Combining the tests exactly

On the retained vertices the tests from the projection are
```math
 H:\quad m\le-4,\qquad M+m\le-2,
 \qquad
 L:\quad z\text{ is zero except for at most one entry }-2,
```
where $m,M$ are the minimum and maximum. Bob second forces $H$ or $L$ and Alice second prevents $H$. Only the last small cases will use the lower bound of minus two on the initial score sum over the retained vertices.

Suppose two parts $A,B$ both have active vertices and no ordinary edge between them. Assign the empty move, if any, to either part. All tests on a part use just its vertices. In particular write $m_A,M_A,F_A=m_A+M_A$ for its extremes and their sum.

A first-player strategy on one part and a second-player strategy on the other can be combined as first player overall with **exact** outcomes. Start on the first part and answer each move in its own part. If the opponent takes the last move in one part while the other is still unfinished, the first player has an extra turn in the other. The number of remaining moves there is even, since the total was even and both players have played equally often. Use the [exact spare move rule](criticaltime.md#a-prescribed-red-edge) on this remainder. Take an arbitrary move and keep it free in the simulation. Renew it if the simulated reply requests it and the actual board has not yet filled. When the actual board fills the opponent has just moved and the simulated reply has to be the spare. This preserves even objectives which are not monotone.

## The local guarantees

As in [the threshold argument for connectivity](connected.md), Bob as second player on $A$ can ensure
```math
 F_A\le-2\qquad\text{or}\qquad M_A\le0.
```
Otherwise choose the largest even $t\ge2$ for which Alice first can force $F_A\ge0$ and $M_A\ge t$. Bob second can then force $F_A\le-2$ or $M_A\le t$. If Bob first on $B$ can force $F_B\le-2$ and $m_B\le-t-2$, combining the two gives $H$ with Bob first. If not, Alice first on $A$ attains $t$ and as second player on $B$ prevents that objective there. The positive maximum excludes $L$. A global strict comparison would require the minimum in $B$, at most $-t-2$, covering $M_B$ strictly as well. This is impossible. The local guarantee follows for either part.

In particular Bob first cannot force $H$ on either part, since he could combine it with the other local guarantee for $H$ overall. Nor can he force $H$ as second player on either part. Such a strategy also works as first player by the spare move rule, since even on an odd board the sole difference is an extra blue in place of a simulated red, preserving $H$.

## Excluding all zero

With at least three moves in a part, Alice can force both failure of $H$ and a nonzero vector, playing in either role. Otherwise Bob in the opposite role can force $H$ or the zero vector. Such a strategy must allow a zero result somewhere. In that play consider the end.

* If the last move is blue, Alice can reverse the order of the last two moves, since Bob has no choice at the end.
* If the last move is red, the last three moves are red, blue, red. Alice can start this triple with the blue move. Bob must use one of the two formerly red moves and Alice takes the other.

In either case exactly one blue and one red have exchanged colors. The result is a nonzero vector with every entry between minus two and two, since all move supports are distinct. This is a contradiction. The first argument also applies with exactly two moves when Alice plays first.

If there is just one move and its support is nonempty, Alice as second player achieves the same guarantee. The vertices in that move have score $-1$ initially by the [projection bounds](projective.md#what-the-projection-preserves), while all others in this part have initial scores zero or minus two. Bob's blue leaves a nonzero vector with minimum minus two.

## Conclusion

Order the two parts by increasing numbers of moves. If the smaller has at least two moves and the larger at least three, let Alice play first in the smaller and second in the larger. If the smaller has one move and the larger at least three, reverse these roles. Both parts are nonzero, excluding $L$. A global minimum at most minus four would belong to a part failing its local strict comparison, so $H$ also fails. This contradicts Bob's second-player strategy.

With two moves in each part, the empty move is impossible since moving it to the other part gives a split of one and three. Each part has at least one vertex occurring in just one move, since the supports are distinct. Its initial score is minus one. All other initial scores are nonpositive by the projection bounds, and the sum is at least minus two. Thus each part has just one vertex occurring once and all other scores are zero. Since each support has size one or two, the moves are $`\{a\},\{a,b\}`$ and $`\{c\},\{c,d\}`$. There is no heavy outcome. Alice takes $`\{a\}`$, forcing $`\{a,b\}`$ in blue to avoid a positive score at $a$, and repeats on the other part. This gives two negative vertices and contradicts $L$.

With one move per part, every vertex in either support has initial score minus one. The sum bound forces two single moves, as claimed.

At termination every retained vertex occurs in at least two moves. Any active component must then use at least three moves, since with two moves their supports would coincide. Thus two components are impossible.
