# How late must a pairing of opposite scores be chosen?

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed degree game on $K_n$ from [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider any position after equally many red and blue moves, so Alice is next if the board is not full. Suppose Bob declares $m=\lfloor n/2\rfloor$ pairs of vertices, with one singleton for odd order. He guarantees that each group finishes with nonnegative score sum. There is no restriction on his moves.

For an odd number of edges the final scores are all of the same parity, and a singleton, if present, has even score. Thus our assumption allows one exceptional group of final sum two and requires zero elsewhere. The exception need not be named in advance and may even be the singleton. For an even number of edges all groups must finish at zero. We do not require any comparison of the extremes.

**Theorem.** With an odd number of edges there can be at most **two** free internal edges of the declared pairs. More generally, there cannot be three disjoint unions of groups each containing an odd number of free edges. With an even number of edges every union of groups must contain an even number of free edges.

In both parities at most one declared pair may have neither vertex touched by red. Consequently, for $m\ge2$ Alice can rule out a declaration through
```math
 \left\lceil\frac12\binom{m-2}{2}\right\rceil
     =\frac{n^2}{16}+O(n)
```
complete rounds. In fact she takes edges only within a fixed set of $m-2$ vertices, as long as possible. Each red move in that many rounds has a free choice there. At least two declared pairs would miss that set.

This obstruction concerns a fixed declaration with a guarantee against every continuation. It leaves open a pairing chosen only at completion, or one allowed to change during play.

## The parity of a union

For a union $A$ of groups let $w(A)$ be its current score sum. Alice can keep this sum from decreasing by always taking a free move with as many ends as possible in $A$. Each blue reply costs no more than the red gain it follows. In particular with an odd number of free edges inside $A$ and an even number crossing to its complement, Alice can increase $w(A)$ by at least two. Indeed after exhausting the internal edges there is a net gain of two, and starting the even number of crossings in blue cannot decrease it.

When the board has an even number of edges each $w(A)$ must therefore be nonpositive, and all are zero by complementation. Crossing counts are even since the total possible number of crossings out of a union of groups is even, and each played crossing changes its sum by an odd number. Hence every internal count is even as well. In particular every declared pair has its edge played. A pair untouched by red would have negative sum, which is impossible.

For an odd number of edges we have $-2\le w(A)\le2$ by the same argument. If the free internal count is odd then $w(A)\le1$. Indeed the value two implies even crossing parity as above. In either parity the total possible number of crossings is even because for odd $n$ one side has even size, and for even $n$ both do.

## Two disjoint unions

Suppose now the total number of edges is odd. Take disjoint unions of groups $A,B$, each with an odd number of free internal edges. Write $C$ for the remaining vertices, possibly none. Require only that the three final sums for $A,B,C$ be nonnegative. Put $a=w(A)\le b=w(B)$ after an exchange if needed, and $c=-a-b$. Let $p$ be the parity of the number of free crossings between $A,B$.

Treat moves as equivalent if they meet the three parts with the same multiplicities. From each of the six classes remove an even number of moves in pairs until at most one remains. This leaves an odd number of moves. A red strategy on this reduced board lifts by answering a blue move from any omitted pair with its mate. If the reduced board fills first then blue plays next and the remaining pairs split in the same way. All omitted pairs contribute zero to the three sums.

Write $AA$ for one internal move contributing two at $A$, and similarly for the other classes. The reduced board contains $AA,BB$. Its four other indicators are
```math
 AB=p,\quad AC=p+a,\quad BC=p+b,\quad CC=1+p+a+b\pmod2.
```
These follow from crossing parity at $A,B$ and the odd move count. In the following table a named move is a first red choice that forces a negative final sum on some part. A dash means the reduced test alone does not exclude the position.

| $a$ | $b$ | $p=0$ | $p=1$ |
| ---: | ---: | :---: | :---: |
| $-2$ | $0$ | CC | AC |
| $-2$ | $1$ | — | BB |
| $-1$ | $-1$ | CC | AB |
| $-1$ | $0$ | AC | CC |
| $-1$ | $1$ | BB | — |
| $0$ | $0$ | AA | — |
| $0$ | $1$ | BB | BB |
| $1$ | $1$ | AA | AA |

This is a finite check on at most five moves. Run `python3 -B twoloops.py` with assertions enabled. The [reader](twoloops.py) tries every first red move in each of the sixteen cases. After it, Bob needs some blue choice, then success against every red choice, alternating to the end. Nonnegativity on the three parts is checked directly.

## Consequences

If there were three such disjoint unions, all three current sums would have to be zero. Indeed the only allowed nonzero pairs of sums have opposite signs, and a zero must be matched with a zero. All three pairwise crossing counts would be odd by the table. But merging two of the unions then gives an odd internal count, a zero sum and an even crossing count to the third. This contradicts the table again.

In particular form a graph on the groups by putting a loop for each free pair interior and an edge for each odd crossing count between groups. The number of loops plus the maximum matching size after deleting their vertices is at most two.

Suppose two declared pairs were untouched by red. Each has nonpositive current sum. Neither pair can have its internal edge blue. Indeed in that case its sum would be at most minus two, so exactly minus two. Its complement would have sum two and even free crossing count. Since the entire free edge count is odd and this pair has no free interior, its complement would contain an odd number of free edges, impossible at sum two. Thus both pairs have free internal edges. Applied to these pairs, the table requires both sums to be zero and the free crossing count odd. But with no red incidence both sums zero imply all four crossings are free, a contradiction.

## Two free internal edges are possible

For sharpness on a position of $K_6$ take pairs $01,23,45$. Leave $01,23,02$ free, take $04,12,15,24,34,35$ red and all other edges blue. These colors can be played in alternating order. Whatever the next red move, Bob can take one of $02,23$ in blue and the last edge is red. With $02$ blue the final scores are $(-1,1,1,1,1,-1)$, and with $23$ blue they are $(1,1,1,-1,1,-1)$. Both give the prescribed pairing guarantee and equality of the extremes in absolute value.
