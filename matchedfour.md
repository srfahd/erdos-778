# Matching opposite rows of degree three

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the four-center theorem](fourinner.md), including four possible defect vertices. The active graph is bipartite with these vertices as centers and the others called rows.

**Corollary.** If the numbers of positive and negative rows of degree three agree separately for each set of three neighbors, every row of degree four has initial score zero.

Indeed, the initial score of a degree-three row is one or minus one. Pair such rows with opposite signs and the same three neighbors. At each common center split their two edges. Each pair of rows then has opposite final scores and contributes zero at every center. Thus these pairs can be omitted from every use of Bob's strict second-player strategy by [split-pair projection](contraction.md#removing-pairs). No row in such a pair can supply the minimum of a strict outcome.

Suppose some degree-four row has nonzero initial score. The row sum is zero, so the numbers of degree-four rows starting at two and minus two are equal and positive. Omit all the matched rows just described, keeping the centers even if they become isolated. On the smaller board Bob second must force a strict outcome, with all rows at zero if the minimum is minus two. Bob first cannot force a strict outcome with minimum at most minus six. Indeed this would survive restoration of all matched pairs, whose scores are at most four, contradicting Alice's projected ability as second player to prevent a heavy win.

These two guarantees suffice for [the reduction for even rows](evenfour.md) and [the exclusion of its remaining cases](evendone.md). In the initial comparison bounding the center scores, a strict outcome with minimum at most minus eight is already forbidden for Bob first. The first-player constructions for Bob in the reduction all attain minimum at most minus six. The assumption of positive multiplicity bypasses the separate neutral-row argument. All remaining tests use only the strict second-player guarantee. No center is removed by these tests, and the number of moves at each center retains its parity. Thus the same contradiction follows.
