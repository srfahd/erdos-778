# Connectivity by choosing the comparison threshold

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](twoactive.md). The scores sum initially to minus two, each final score is even and the board has a positive even number of free edges. A strict win for Bob means $F=\max z+\min z\le-2$. It is heavy if also $\min z\le-4$.

**Theorem.** Suppose Bob can force a strict win as second player but cannot force a heavy win as first player. Then the graph of free edges is connected after deleting its isolated vertices.

In particular the [defect component](defectcover.md) contains every active vertex. The proof uses the freedom to change the comparison threshold between components. It imposes no upper bound on the number of moves.

## Combining strategies

In a disjoint union of two boards a player can combine a first-player strategy on one with a second-player strategy on the other, provided each objective is preserved when a move of the opponent is changed to that player's color. Start in the first board. Then answer each move on its own board. If the opponent takes the last move on one board, the other may now have to be played with an extra turn.

The same applies to combining two second-player strategies when playing second overall. If one board fills on the player's own move, ordinary responses continue on the other. In either construction when an extra turn is necessary, make an arbitrary move there and leave it free in the simulation. Each time the simulation requests the extra edge play another free one instead. This is the [spare move argument](adaptive.md#1-a-stronger-game) for either color. With even remaining size the colors agree exactly at the end. With odd size the last spare belongs to the player in reality and to the opponent in the simulation. All objectives below are monotone in the required direction.

## Separating the thresholds

Suppose there is a partition into two parts $A,B$ with no free edges between them and at least one free edge in each. Let $M_A,m_A$ be the final maximum and minimum in $A$, and $F_A=M_A+m_A$. Define $M_B,m_B,F_B$ likewise. Use the same initial scores in each individual game as on the combined board.

We claim Bob playing second on $A$ can guarantee
```math
 F_A\le-2\qquad\text{or}\qquad M_A\le0. \tag{1}
```
If this fails, take the largest even integer $t\ge2$ for which Alice playing first on $A$ can force both $F_A\ge0$ and $M_A\ge t$. This exists by finite determinacy and even final scores. By maximality Bob playing second on $A$ can force $F_A\le-2$ or $M_A\le t$.

Consider the following objective for Bob playing first on $B$.
```math
 F_B\le-2,\qquad m_B\le-t-2. \tag{2}
```

* If Bob can force (2), combine it with his second-player guarantee in $A$. A maximum in $B$ is covered strictly by $m_B$. A maximum in $A$ is covered strictly by $m_A$ if $F_A\le-2$ and otherwise by $m_B$. The overall minimum is at most $-t-2\le-4$. This gives a heavy win with Bob first.
* Otherwise Alice can prevent (2) as second player on $B$. Combine this with her first-player strategy attaining $t$ in $A$. A strict win for Bob would need a minimum at most $-M_A-2$. It cannot occur in $A$, so it occurs in $B$ and is at most $-t-2$. It must also cover $M_B$ strictly. This gives (2), a contradiction.

Both alternatives are impossible. This proves (1), and the same conclusion holds for $B$.

## Using the initial sum

The initial sum in each part is even by the degree parity condition. Since the total is minus two we can assume the initial sum in $A$ is nonnegative. With Bob second there the final sum in $A$ is still nonnegative, increasing by two if the number of moves is odd. Thus the only possible result of (1) without a strict win is the zero vector.

That result would require an even number of moves in $A$. In a play ending in zero, Alice could interchange the last red and blue moves, since Bob's final move is forced. Distinct edges of size two each have a vertex outside the other. The new extrema would be two and minus two, contradicting (1). Thus Bob's strategy forces $F_A\le-2$. Nonnegative sum then gives $M_A\ge2$ and $m_A\le-4$.

Play this strategy as second player in $A$. In $B$ Bob can also secure (1) playing first by the spare move argument. Combining them gives a heavy win with Bob first overall. Indeed $m_A$ covers $M_A$ strictly and any positive $M_B$ is covered strictly in its own part. This is the final contradiction.

The [projected version](projectconnected.md) also handles moves supported on just one retained vertex.
