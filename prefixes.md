# Which positions can be decided by their largest leads?

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice claims one red edge and Bob one blue edge in alternation on $K_n$. Alice opens. On each vertex write $d_i$ for red degree minus blue degree. Alice wins if $\max d_i+\min d_i>0$ at the end. Bob wins ties. A witness is a vertex of the winning color beating every opposing degree, allowing equality for Bob.

Write $D_n=2a_n-(n-1)$, where $a_n$ is the [first player's guaranteed maximum](singlepeak.md) when the opponent seeks only to minimize it. The threshold is defined by this auxiliary game. Its leading constant as a function of $n$ is not assumed known. Use $t$ for the number of moves of **both** colors and $M=\max |d_i|$ for the current largest absolute lead.

## An exact smaller game

[The elementary projection](peakprojection.md) gives explicit bounds and proves that a small game suffices above $D_n$ by a specified margin. [Layered control of the two sides of a cut](layerpeaks.md) gives the following [improved bounds at every order](layerprojection.md). Take $P$ to consist of all vertices with absolute lead at least $D_n$, let $p=|P|$ and put $E=(t+1)^{1/3}\log(n+1)$. For an absolute constant $C$,

* If $M>D_n+2p+CE$, play only the free edges within $P$ and one additional single move at each vertex in $P$ with an odd number of free crossings. Use the same next player, current scores and final test on $P$. The winner is **exactly** the winner in the original position, and can guarantee a witness in $P$.
* If $M<D_n-3s-CE$, neither player can name $s$ candidates or fewer and guarantee a witness among them, even with the choice within the list delayed to the end.

Here $p\le 2t/D_n$, with $D_n$ at least of order $\sqrt n$ by the [degree bound](walkpeaks.md). In particular when $t=O(\sqrt n)$ the projection uses a bounded number of vertices. When $(\log n)^6=o(t)$ and $t=o(n)$ the upper error is $o(\sqrt t)$, as is the lower for $s=o(\sqrt t)$.

[Reservations by flow](flowprojection.md) give an alternative upper test with explicit constants. The [local growth of the individual guarantee](lowprojection.md) gives a different lower test for almost every order. When all the red moves so far meet one vertex, [the star comparison](starrace.md) and its [sharper upper bound](sharpenstar.md) depend on the number of blue moves missing that vertex, independently of the length of the history.

## Information missing from the degrees

For every sufficiently large order two legal histories with identical color degrees at every labeled vertex have [opposite winners](switchpeaks.md) after only $2D_{n-2}+8$ moves. In another construction an opponent's switch leaves the [same two candidates legal and reverses the unique winning move](forcedswitch.md) within $6D_n+83$ moves. The latter holds separately for Alice and Bob. The positions are reachable. No claim is made that either can be forced.

## A constraint on a hypothetical win from the start

In a tight Alice win her red maximum exceeds the blue maximum by one. Given any two prefixes of winning Alice strategies ending in red, consider the two sets of red maxima attainable in tight wins of those strategies continuing their respective prefixes. [The sets intersect](peakintersection.md) if in each history the red moves form a matching or there have been at most two of them. The [five-move comparison](secondintersection.md) limits possible exceptions after prescribing two blue moves independently in each game. These are pairwise intersection statements.

## Reproduction and scope

Run with assertions enabled in the repository root.

```sh
python3 -B forcedswitch.py
python3 -B peakintersection.py
```

The first command checks the four-vertex minimax table in both orientations for each active color and samples the history construction. The second checks the finite comparisons through five moves. The projection bounds are analytic. See the [earlier degree results](peaks.md) and [time estimates](time.md) for related bounds and references. In particular these results leave open the comparison from the empty board for general $n$.
