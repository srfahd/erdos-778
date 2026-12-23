# Opposing last rounds exclude a zero blue target

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](incidence.md) with $2r$ edges. Bob has a second-player strategy $\sigma$ forcing a strict win. Alice has a second-player strategy $\tau$ preventing a heavy win. Write $l_i$ for the free degree, $s_i$ for the score and $U_i=(l_i+s_i)/2$.

**Theorem.** If $r\ge3$, every active vertex satisfies
```math
                  1\le U_i\le l_i-1,\qquad |s_i|\le l_i-2.
```
In particular all vertices of degree two start at zero. A vertex at minus three needs degree at least five and one at minus four needs degree at least six. The cutoff is sharp because of the even two-center example with four edges.

The [light-outcome argument](twoactive.md#reducing-to-a-finite-list) gives the upper bound on $U_i$ and shows $U_i\ge0$. The issue is that an active vertex with $U_i=0$ could still receive one blue if it is the unique negative vertex.

## Two constraints on a light play

Consider the last four moves in a light play of either strategy. Write $w$ for the vertex finishing at minus two. The other vertices all finish at zero.

* In a play of $\sigma$, if neither red in these four moves meets $w$, both blues must meet $w$. This is precisely [the exchange argument](noleaves.md), which uses only the last four moves.
* In a play of $\tau$, if neither blue in these four moves meets $w$, neither red can meet $w$ either.

For the second assertion suppose a red edge $f$ in the last four moves touches $w$. Change Bob's choice with four moves remaining to $f$. He can leave the other original red edge to Alice. If she takes it immediately, take either original blue. Otherwise take the remaining original blue. Thus $f$ and one blue exchange colors. The score at $w$ becomes minus four and no score exceeds two. This is a heavy win against $\tau$, a contradiction.

## Holding one blue edge

Suppose $U_w=0$ at an active vertex. Start Bob with any edge at $w$ and play against $\tau$, using $\sigma$ with this first blue as a spare. Feed the actual red moves to $\sigma$ in their exact order. When $\sigma$ asks for the spare, replace it with any available edge. At the end the only free edge in the simulation is the current spare, so the two colorings coincide by [the exact spare rule](criticaltime.md#a-prescribed-red-edge).

This common coloring is light. If $b_w$ is the number of blues at $w$, its final score there is $2(U_w-b_w)$. Hence $w$ is the negative vertex and the first actual blue is the **only** blue at $w$.

The last four actual moves avoid this first blue since $r\ge3$. Both actual blues there miss $w$. By the second constraint, the last two reds miss it too. Those are exactly the last two reds of the simulation, regardless of the order of the blue moves. By the first constraint two different blues meet $w$ in the common coloring. This contradiction proves the theorem.
