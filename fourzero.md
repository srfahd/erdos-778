# Four missing assignments with one zero

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](incidence.md) with both strategy hypotheses. All slacks are nonnegative. Let $K$ be the smallest set attaining maximum deficiency $D$ among the vertices of positive demand.

**Theorem.** Suppose $D\le4$ and at most one vertex of $K$ has slack zero. Then the game belongs to [the two-center family](twoactive.md#the-family-and-its-application). This includes the case of at most one initial score of minus two and all others at least minus one.

By [the bound for three units](threezeros.md) we may assume $D=4$. Then $n\ge r-1$, where $2r$ is the total number of moves, and we take $r\ge8$ by [finite classification](twoactive.md). Give $K$ all incident edges. As usual the exterior has a Hall assignment on moves missing $K$ by deficiency subtraction.

## A choice leaving positive slacks or separate cyclic tasks

Call the maximal subsets $P$ of $K$ with $d(K\setminus P)=3$ blocks. They are disjoint by [the cost argument](threefailure.md#choosing-the-opening), and each is connected since the cost is additive over its components and positive on every nonempty subset. An edge within $K$ not contained in a block is good. Such an opening leaves maximum deficiency at most two on the board of $K$, since every set there of deficiency three meets it.

If no good opening exists then $K$ consists of four separate boards of deficiency one, each of them cyclic since there is at most one zero. Each gives a saving by [the cycle criterion](tightpath.md). Four savings against a total demand of at most $r+2$ contradict [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

If $K$ contains no zero, take any good opening. If the unique zero $z$ is in no block, open at $z$. This is possible since every vertex of $K$ has an internal neighbor by minimality. Then all remaining slacks in $K$ are positive.

If $z$ lies in a block $P$ with an edge to $K\setminus P$, take that crossing. It is good. The deficiency on $K\setminus P$ drops by just one, to two. Dropping exhausted demands cannot lower it, so there is a minimal set of deficiency two missing $z$.

In the last case the block containing $z$ is a whole component of deficiency one and is cyclic. Choose any good opening. It must miss this component. If a minimal set of maximum deficiency after opening contains $z$, it includes this entire component, since every proper subset of the component has nonpositive deficiency. It is therefore either that component alone or the disjoint union of two cyclic minimal boards of deficiency one. The second board, when present, has positive slacks.

Thus after our opening we may select an inclusion-minimal set $M$ attaining the remaining maximum on the board of $K$. Write $p$ for that maximum. If $p=0$, take $M$ empty. Otherwise $M$ has positive slacks or is one or two cyclic boards as just described. All demands outside $M$ have pair assignments using only moves missing $M$, by deficiency subtraction within $K$ and the original exterior assignment.

## At least as many vertices as rounds

For $n\ge r$ and $p>0$, the minimal board gives at least one further saving by [the positive slack result](secondboard.md) or the cycle criterion. If $n>r$ this contradicts timing. If $n=r$, there are $r-1$ remaining demands and $2r-1$ moves. Apply [the cyclic board lemma](cyclicboard.md) for $p=1$, and [the two-unit obstruction](secondzero.md#a-consequence-for-the-residual-game) for positive slacks and $p=2$. Two cyclic boards would instead give two further savings, also impossible.

If $p=0$, the [one unassigned move argument](fourbelow.md#scope-of-the-counts) excludes $n=r$, and timing excludes $n\ge r+2$. Finally $n=r+1$ allows at most two remaining demanded vertices by [the three-move argument](zeroslack.md#an-opening-and-three-moves-left-unassigned). This would give $|K|\le4$, impossible since $e(K)\ge |K|+3$.

## One fewer vertex than rounds

Suppose $n=r-1$. There are $2r-1$ free moves and $r$ remaining demands. In particular $p\ge1$ since $p=0$ would give a pairing. If $M$ has positive slacks, apply [the proof with one fewer vertex](fourbelow.md) from the choice of the designated board onwards. Its rules only need positivity on $M$. The exterior uses only pair assignments. In particular the restoration proof applies with the full exterior of $M$, using the pairs just obtained.

If $M$ consists of two cyclic boards, use their cycle strategies, also splitting the exterior pairs. Initially one move outside the boards is unassigned. On a free turn start a cyclic board with any internal edge. As long as both cyclic boards are pending, a bridge reply giving an internal saving and retaining a cyclic side is impossible, since the two pending cyclic savings would give four savings overall including the original opening. Otherwise a bridge reply pairs the repaired side and retains a smaller cyclic board without that extra saving. Each such reply spends one demand and two moves. Eventually a red internal saving leaves one board paired and the other cyclic. The [cyclic board lemma](cyclicboard.md) now applies, since with $B$ demands remaining the number of moves is $2B+1$. The pending board received no ignored red incidences, as each bridge separating it was blue.

The only case left is a single cyclic $M$ of deficiency one. We give the details to allow an initial bridge to an isolated zero.

## A single cyclic board

All exterior moves are paired since $p=1$. Follow [the earlier opportunity rule](fourbelow.md#an-earlier-opportunity-for-the-second-saving). Before the first blue move on $M$, split exterior pairs unless Bob opens at a head $u$ with a different free edge $uv$ to a live vertex. The live vertices are those in $M$ or those retaining exterior pairs. At the first such opportunity take $uv$. If $v$ is exterior the [cyclic board lemma](cyclicboard.md) applies on $M$, as in that proof. If $v\in M$ the crossing restores Hall there, so [restoration and one unassigned move](fourbelow.md#restoring-the-initial-exterior-pairs) give the contradiction.

If Bob first enters $M$ without such an opportunity, use the cycle strategy. An ordinary internal reply leaving a pairing again permits restoration. In a bridge split keep a cyclic side. Taking an internal red edge at the other endpoint when available repairs its side and allows the cyclic board lemma on the retained side. Otherwise the discarded side is one vertex $z$ with slack zero, since it is connected and its only neighbor within $M$ was on the blue bridge.

Let $Q$ be the set of positive demands just after the original opening, before any exterior splits, and let $q'=|Q|$. If $z$ then had a neighbor in $Q$ outside $M$, their link is still free and the neighbor has all its pairs untouched. Otherwise the first such pair opening would have offered an earlier opportunity. Alice takes this link, discarding one pair at the neighbor and pairing all remaining incidences at $z$. This gives the second saving and the cyclic board lemma applies once more.

Thus after the blue bridge all remaining moves at $z$ miss $`Q\setminus\{z\}`$. If its demand was $b_z$, then $2b_z-1\le n-q'$. Alice takes one such move and sets the others aside in pairs, fixing the negative score at $z$. Put $k=n+1-b_z$. Counting before the initial exterior splits and omitting all remaining pairs at $z$, there are now $2k-1$ moves for $k$ demands with Bob next, and
```math
 2k\ge n+q'+1,\qquad q'\ge4
```
since the surviving cyclic side has at least three vertices besides $z$.

These are precisely [the counts and position after fixing the negative score](lonelycycle.md#fixing-the-negative-score), with $n$ in place of its original number of rounds. Use that proof from there, with the cyclic side as its designated board. For clarity, two points ensure the transfer.

* Restore the initial exterior splits for counting only. They belong to the same exterior lists, no move at $z$ has affected another positive demand, and the cyclic side was untouched before the blue bridge. No restored pair opening can offer an earlier opportunity under the rule of that proof. Such an opportunity would already have occurred with the original larger live set. Thus all deviations used there occur in the actual game after the present red response.
* A saving on the remaining board followed by a second saving leaves the three unassigned moves used in [the final count](lonelycycle.md#counting-after-the-saving). A further saving contradicts timing, because our original opening already saved one against total demand $r+2$. As in that count, a second fixed negative vertex contradicts strictness, and otherwise a vertex would have to meet at least $2k-6\ge n-1$ edges missing $z$ on just $n$ active vertices.

This last impossibility completes the proof.
