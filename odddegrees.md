# An obstruction to final degree symmetry in one residue

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [symmetry requirement](spectrum.md) for the degree game.
For $n\equiv4\pmod8$, Bob cannot force symmetry, even without the
requirement that he win the actual game. The obstruction applies
even if he chooses how to pair the vertices only at the end.

**Proof.** Divide the vertices into groups of four and each group into
two fixed pairs of vertices. Partition the edges into pairs as follows.

* Inside a group of four, pair each edge with the opposite edge.
* Between two groups of four, there are four copies of $K_{2,2}$,
  each joining one pair of vertices in the first group to one in
  the second. Inside each copy pair opposite edges.

Alice can force every edge pair to split despite playing first.
Open an untouched pair. If Bob opens another pair, answer with its
mate. Whenever Bob takes the mate of Alice's outstanding edge, open
another untouched pair if any remains. This keeps at most one
outstanding edge and splits every pair.

In a group of four, the three red edges now meet pairwise and therefore
form a star or triangle. Their degrees are all odd or all even. In
each $K_{2,2}$ the two red edges are adjacent, giving odd degrees on
exactly one pair of vertices. Consequently the two vertices of every
fixed pair have equal degree parity. Initially within their groups
the number of odd pairs was even. Each of the $4\binom{n/4}{2}$
bipartite pieces toggles exactly one pair, so the final number of odd
pairs is even. The number of vertices of odd red degree is divisible
by four.

Symmetry would require every pair of red degrees in its final
partition to sum to $n-1$, which is odd. This requires exactly $n/2$
vertices of odd red degree, a contradiction.

Bob could also force the same parity condition on red degrees by
playing second on this edge pairing. Therefore forcing the number
of odd degrees to be two modulo four cannot give Alice an analogous
obstruction for $n\equiv0\pmod8$.
