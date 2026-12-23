# An exterior matching edge at the flagged move

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Here is a fourth way to play through the [single possible exclusion](hubedge.md). Use its labels $0,1,4$ for the triangle after the flagged move. Thus $0$ is the hub, the triangle has red $01,04$ and blue $14$ and the signs on these three leaves are $x,-x,1$ in this order.

Suppose four further leaves have red $23$, blue $56$, no other red incidence and no other occupied or reserved edges to any leaves. Their spoke signs are $-1,-1,1,1$ in this order. The old correspondence pairs the first two with the last two. The four leaves are isolated in the graph of interruptions and their replies, but their free edges to all other vertices remain in play.

Take $02$ blue and replace the old correspondence on these seven leaves by
```math
 (1,0,4,3,2,5,6).
```
All exterior links already matched with their images are still matched correctly. As in the previous cases, any existing links to the exterior have red end $0$ and blue end $1$ within the seven. The only red-untouched leaves of the seven are $5,6$ and their mutual edge is already blue. Each is now a fixed point. Red $05$ or $06$ can be answered at $15$ or $16$, respectively. New links from $5,6$ to untouched exterior leaves can be answered by their images because the exterior partners are already touched. All these targets are protected. Continue the usual payment and timing rules.

One uncertainty can be resolved on the flagged turn. When the signs of $3,6$ alone are unknown and their spokes form an ordinary split, take the spoke of $3$ in blue and promise $6$ positive. The same applies with the pairs exchanged. Alternatively if only the two signs deciding roles $1,4$ in the triangle are unknown, open their split in either orientation. In these cases retain $02$ as a debt in place of its immediate payment. Both $0$ and $2$ are now red-touched, so this is protected. A split that only determines $x$ may stay in place since $0,1$ remain partners.

The displayed contributions to the scores before $02$ are
```math
 (x+2,-x,0,0,1,0,0).
```
After $02$ the sum of the vector and its image is one on each of $0,1$, zero elsewhere. In the relabeled first free board redirect $04$ to $34$ and $23$ to $12$. These two discrepancies are exactly the differences of the two free sets. Prescribe a negative sign at the first discrepancy by opening the second board in red on $34$. This transfers one from $0$ to $3$. The second discrepancy transfers one in either direction between $3$ and $1$. Thus only one two remains. The previous comparison proves that Bob wins, with arbitrary further interruptions satisfying the single-hub restriction.

For example, number the leaves from 0 to 6 at order eight as in the simulator, with initial signs on 0 and 1. Take a red spoke at 2 answered at 3. Red $13$ gets blue $02$. Next take red $45$ answered by $56$, then red $46$, the flagged move. Bob takes the spoke at 5 in blue, promising 6 positive and owing blue $14$. The above local labels $0,1,2,3,4,5,6$ are then $4,5,1,3,6,0,2$ in the example. In particular red $04$ and $24$ in the example may still follow while a spoke remains.
