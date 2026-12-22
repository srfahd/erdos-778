# Any matching of interruptions in even order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) an interruption of the initial star is a red move off its center while a spoke is still free.

**Theorem.** On every even complete graph of order at least four Bob may answer the first red edge xy by xz with z fresh. He wins against every play in which the red edges missing x, taken while at least one spoke at x is free, form a matching. After the last spoke the play is arbitrary.

Call the vertices other than x leaves. Bob will finish with one more red spoke than blue spokes. He will construct an involution p on the leaves with one fixed leaf of positive spoke sign. All paired leaves will have opposite spoke signs. Every red interruption e will have the distinct blue reply p(e), possibly delayed until the signs of some spokes have been settled.

## Assigning the partners

Initially all leaves are unassigned, including y and z. Once a pair is committed, at least one of its members has occurred in a red interruption. We only commit the fixed point when it occurs in a red interruption or when the star ends. A positive sign means a red spoke or a promise to leave that spoke red. Negative signs are always already blue.

Among unassigned leaves keep either equal counts of the two decided signs and an odd number of undecided leaves, or all signs decided with one extra positive. In the first situation if only one undecided leaf remains, simply promise its spoke to red, giving the second situation. Any pair of undecided spokes reserved as a split lies outside this pool.

When a red interruption uses new (unassigned) endpoints, proceed as follows.

* With at least five unassigned leaves and no undecided signs, there are at least two of either sign. Give each new endpoint a distinct partner of opposite sign outside the edge.
* With at least five unassigned leaves and at least three undecided signs, give each new signed endpoint a partner of opposite sign, and each new undecided endpoint an undecided partner. Reserve the spokes of each new undecided pair as a split. There are exactly two possible shortages. If the two endpoints use up the sole positive and sole negative, take two undecided partners. If the two endpoints are undecided and only three undecided leaves were available, take a positive and a negative partner. In either shortage the two undecided spokes form a split and the matching across the two edges is decided later by opposite signs. The image of the new red edge as an unordered pair is already known.
* With three unassigned leaves, either all three are undecided or they have signs +,+,-. For a single new endpoint give it a partner of the opposite sign, using a split when undecided. For two new endpoints choose a positive one as the fixed point and match the other to the third leaf. When all three are undecided, promise one of the new endpoints positive as the fixed point and split the two other spokes.
* A sole remaining leaf is positive. If used it becomes the fixed point.

These rules preserve the pool descriptions. With no unassigned leaves the fixed point has already been selected. In each shortage the four leaves are committed as a block. Until its two undecided spokes split, either possible correspondence of opposite signs is allowed.

## Interruptions and delayed moves

For every compatible choice of the undecided correspondences, require the blue leaf edges already taken to be the images of the red interruptions already answered. For each unanswered interruption its intended image must meet a leaf already touched by a red interruption, for every such choice.

On a new legal red interruption e, an old endpoint cannot have occurred in an earlier red interruption. Its mate under every compatible p has therefore occurred in one, by the commitment rule. In particular e cannot be fixed by p. For two new endpoints this follows directly from the construction. Its image cannot be a previous blue edge by injectivity. If p(e) were a previous red edge r, then e=p(r) would either be blue already or, for a pending r, meet an earlier red interruption. Both are impossible.

If p(e) is determined, take it. Otherwise there is an old endpoint of e in a block with unresolved correspondence. Thus every possible image of e is protected from later red interruptions by the matching condition. Record the obligation and take either of the two undecided spokes of such a block in blue, promising the other to red. This resolves that block. It is harmless if the new obligation still depends on another block. The intended images of distinct red edges are distinct for each compatible p. All subsequent commitments only restrict the possible choices on previous blocks.

## Timing

When Alice opens a reserved split of two undecided spokes, answer with its mate. When she takes an undecided spoke in the unassigned pool, take another such spoke and leave both leaves unassigned with opposite decided signs. The pool has at least three undecided spokes in this case.

When she takes a promised red spoke, execute any determined outstanding leaf reply if possible. Otherwise, if an obligation is unresolved, take a blue spoke in a block on which it depends and promise its mate to red. If there are no obligations but an intact reserved split, take one spoke of it in blue and promise the mate red. If only the unassigned pool has undecided spokes, take one in blue and promise another to red, leaving both as unassigned signed leaves.

For precision, when Bob is to move let D be the number of unexecuted leaf replies. His actual spoke imbalance (red minus blue) is 1-D. The intended final spoke imbalance is always one since the pool and all reserved splits have the stated form. Thus if there are no obligations and no undecided spokes there cannot be any promised red spoke still free. In that case the star has ended. At every Alice turn the actual spoke imbalance is -D, so at least one free spoke remains. In particular the last spoke is red, all obligations have been discharged, and Bob starts on the remaining leaf board.

## The remaining game

Complete p by matching all unassigned opposite signs and fixing the excess positive if still required. The played leaf edges come in pairs exchanged in color by p. Therefore the free graph is invariant and the signed leaf scores reverse if the fixed leaf's one positive spoke is ignored. By the [signed symmetry argument](starinterrupt.md#signed-symmetry-and-terminal-exchanges) Bob as first player can force the sum of maximum and minimum to be at most zero in that comparison. Restoring one point at one coordinate increases this sum by at most one. All real final scores are odd, so it remains at most zero. A leaf of score at most minus one covers x. This proves the theorem.

## A broader online condition

There is no need to test whether the red interruptions form a matching. Keep the same strategy with this more general test at each interruption before stopping.

* Alice avoids all currently possible unpaid images.
* After assigning new partners, none of the possible images of her interruption is the interruption itself.

These two local tests suffice. Indeed, the new image cannot be an earlier blue move by injectivity. If it is an earlier red interruption, the new interruption would be blue already or a possible unpaid image. An ambiguous image is paid later under the first test alone. In particular already assigned nonpartners with no pending conflicts can be used repeatedly. All earlier protected-image arguments show that a matching always passes the two tests. For example, on order n congruent to two modulo four, first split all but one spoke with ordinary moves, without committing any partners. Use disjoint red edges on two positive leaves at a time until the (n-2)/2 negative leaves are all used as partners. Each of these moves has an immediate blue image. Fix the one remaining positive leaf when needed. Alice may now take one edge in every unused two-element orbit before playing the last spoke. This gives quadratically many interruptions with repeated endpoints.

The same relaxation works in [odd order](matching_odd.md) with its additional restriction on exhausting a two-leaf pool. There the first test after the terminal comparison means avoiding all still-unpaid blue images until the last spoke. The second test is no longer needed once the comparison starts.

## Checks

Run `python3 -B matching_star.py`. The [script](matching_star.py) checks the invariants up to the terminal comparison, exhaustively for orders 4, 6 and 8 and by sampling for larger orders. The argument after that comparison is mathematical.
