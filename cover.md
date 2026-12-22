# Almost every vertex must be a possible unique maximum

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the equality case](steal.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Theorem.** Suppose $S$ is any fixed winning first-player strategy for
Alice in the maximum-degree game on $K_n$, $n\ge3$. For every prescribed
pair of distinct vertices $u,v$, there is a play of this same strategy
in its original labeling in which Alice wins by exactly one and has
her **unique** maximum red degree at one of $u,v$. The other vertex
attains the maximum blue degree. The play determines the orientation. For example, on a triangle, the vertex outside the opening edge can never be the unique red maximizer.

Consequently at least $n-1$ distinct vertices occur as unique red
maximizers in margin-one victories of $S$. No strategy that permanently
excludes two candidate maximizers in advance can be winning. In particular
for $n\ge4$ even the two endpoints of the opening edge together cannot
always contain a maximizing vertex.

**Proof.** Keep $S$ in the simulation, with colors reversed and **without
relabeling it**. In the real game use a relabeled winning first-player
strategy opening at $e=uv$, possible by edge transitivity. Omit that
move and use the one-edge simulation, including replacement on the first
move if the simulated opening happens to be $e$. Both strategies win,
so the equality case applies. The simulated blue maximum is unique, lies
on $e$, and the other endpoint is a simulated red maximum. Indeed that
endpoint is the unique real red maximizer, whose signed score equals
the simulated maximum plus two. Reversing the colors of the simulated
play proves the assertion about $S$. Two vertices missing from the list
of possible unique red maximizers would contradict the assertion for
the pair they form.

The first assertion works on every finite simple regular edge-transitive
graph on at least three vertices, with $uv$ any edge. More generally
on a regular graph of order at least three it applies to any edge admitting a strict winning opening. Those edges
must therefore be covered by the possible unique maximizing vertices
of every fixed winning strategy.
