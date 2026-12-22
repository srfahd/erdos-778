# Closing the last pair in odd order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the maximum-degree game of [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Theorem.** For every odd $n$ at least five, Bob can answer the first red edge $xy$ by $xz$ with $z$ fresh and win if all red edges missing $x$ while any spoke at $x$ is free form a matching. Play after the star closes is unrestricted.

Use the pool, splits, ambiguous blocks, promised red spokes and protected delayed replies of [the odd-order matching proof](matching_odd.md). We give modifications to remove the restriction on the last pair. In ordinary play the pool has even size, equally many signed leaves of the two kinds and an even number of undecided leaves. An interruption committing one new endpoint removes two leaves from the pool, and one committing two new endpoints removes four. We retain the ordinary stopping rule just before the blue spoke that would settle the last uncertainty, including its virtual-completion argument.

The proof uses a second way to finish. We will switch to it on certain interruptions, before making their ordinary reply. The intended center score then changes from zero to two. Once we switch, every leaf is assigned. There may still be undecided splits and unresolved correspondences.

## How to enter the second ending

**1. Four leaves dropping to two undecided leaves.** This case needs only an ordinary move with altered timing. If exactly one new endpoint is used and ordinary assignment leaves exactly two leaves in the pool, both undecided, defer the reply even when its image is known. Its image is protected because the other endpoint is old, with its partner already touched by red under every compatible involution. Take one of the two remaining pool spokes blue and promise the other red. Keep these leaves in the pool with decided opposite signs. Apply ordinary virtual completion if this would settle the last uncertainty.

**2. Six leaves dropping to two undecided leaves.** If the ordinary assignment of two new endpoints would leave exactly two leaves in the pool, both undecided, switch to the second ending instead. Write $ab$ for the interruption and reserve two undecided leaves $u,v$ outside it that would have remained in the pool. Play $uv$ in blue immediately, pair $u$ with $v$ and promise both their spokes red.

On the other four leaves $a,b,c,d$, fix $a,d$ under the involution $p$ and pair $b,c$. Arrange opposite signs on $a,d$ and on $b,c$. The image of $ab$ is $ac$, protected by the red endpoint $a$. Keep it as an unpaid reply.

Here are all the sign choices.

* If the ordinary assignment would have provided two separate partners for $a,b$, use those partners as $d,c$ respectively. Reserve any fresh pair as a spoke split, including $a,d$ if needed. The fixed leaves will have opposite signs in either orientation.
* The only shortage leaving two undecided leaves is when $a,b$ exhaust the sole signed positive and negative. Now the two remaining leaves besides $a,b,u,v$ are undecided. Split their spokes. Whichever receives the sign of $a$ will be $c$, the other $d$. Until the split is settled either correspondence is allowed. In particular the image $ac$ may yet depend on this choice.

The new occupied edge $uv$ is fixed as an unordered edge. Its blue contributions cancel the two promised red spoke signs. Every other red interruption and its blue image, including pending ones in the envisaged completion, still cancel under $p$. All ordinary spoke signs reverse except at the two fixed points $a,d$.

**3. The last two pool leaves are taken together.** By the previous rules, these leaves $u,v$ already have opposite decided signs. There is still an intact split outside the pool, since ordinary play stops before the last uncertainty is settled. Pair $u,v$ under $p$. They have just received the red edge $uv$, fixed by $p$.

Choose an intact split and promise both its spokes red. This produces a pair $s,t$ under $p$ whose two spokes are now positive. For an ordinary split this is the split itself. For an ambiguous block first fix either correspondence as if the split received opposite signs. Increase the would-be negative sign to positive. Its partner was already positive. These two positive partners are $s,t$, and the other pair in that block still has opposite signs.

Play $us$ blue immediately and owe $vt$ as a protected blue reply since $v$ is red-touched. Both edges were free, because $u,v$ were unassigned. They are exchanged under $p$. On $u,v$ their blue contributions cancel the fixed red edge. On $s,t$ they cancel the two positive spokes. Thus after the pending replies the entire signed leaf vector will reverse and the occupied graph will be invariant. This is the second ending with no fixed leaves.

## Continuing the second ending

For each compatible choice of the undecided correspondences, all prior red interruptions except the special $uv$ in case 3 have a distinct blue image, possibly unpaid. The exceptional blue edges in cases 2 and 3 form complete orbits in the envisaged completion. For the special pair of blue edges in case 3 the first one has already been paid and the other is protected. No possible pending blue edge is available to Alice under the matching condition.

There are no new leaves left. Every ordinary pair of partners has at least one red-touched endpoint, except for $u,v$ in case 2 whose mutual edge is already blue. If two fixed leaves exist, one of them is red-touched. Thus no legal red interruption can be fixed by $p$ for any compatible choice. Nor can its image be an occupied edge or an unpaid blue edge. Indeed the completed set of occupied leaf edges including all debts is invariant under every compatible $p$, and Alice is obliged to play outside this set.

Answer each new interruption by its image if known. If ambiguous, defer it and open a relevant unresolved split with a blue spoke, promising its mate red. Every possible image is protected. To see this, an old endpoint either has a red-touched partner, is a fixed point itself now red-touched, or belongs to the exceptional pair $u,v$ of case 2. A legal interruption cannot use both members of that exceptional pair. Thus at least one endpoint gives protection for each correspondence. This also covers the variable fixed point of the shortage in case 2. Every resolution of a split restricts the previous choices and preserves the invariants.

Answer a fresh red spoke in a split by its mate. On a promised red spoke execute any determined debt, otherwise open an intact split in blue, promising its mate red, resolving a pending ambiguity if one remains. If neither a debt nor a split remains, start on the leaf game.

For precision, let $D$ be the number of unpaid blue leaf edges. At each Alice turn of this ending the number of promised red spokes is $D+1$. Just before the switch it was the old number of debts. In cases 2 and 3 we added two promises and one debt. The subsequent responses preserve this relation. In particular Alice takes the last spoke, all debts have then been paid and Bob starts the leaf game. The center has score two.

## Comparison

For the completed leaf scores $c$ before the residual game, the vector with entries $c_i+c_{p(i)}$ is zero in case 3. In case 2 it has only two nonzero entries, a two and a minus two at the fixed points. Thus in either case its two largest entries sum to at most two.

Bob starting on the invariant free graph can force $F$ at most zero by the [comparison inequality](two_even.md). Indeed if Alice moving second could force $F$ at least two by even parity, she could also force it moving first by a spare move. Play these two strategies against each other on copies related by $p$ and color reversal. Their final score vectors after relabeling sum to the same defect vector as the initial scores. The sum of their two values of $F$ is at most the sum of its two largest coordinates, contradicting a sum of at least four.

Writing $m=n-1$, there are at most $m/2$ red interruptions and only one more blue leaf edge. Thus at least $m(m-1)/2-m-1$ free edges remain, at least eight for $m$ at least six. The [last exchange](starinterrupt.md) excludes an all-zero ending. The minimum leaf score is therefore at most minus two, covering the center. In all plays where we never switch, the original virtual completion still applies. This proves the theorem.

## Four leaves

For $n=5$ the opening leaves four unassigned leaves with two undecided signs. The next red spoke would activate ordinary virtual completion. An interruption instead must use two unassigned endpoints and commits all four leaves. Thus none of the modifications is needed. Ordinary virtual completion applies since the two edges between partners are still free. On a board with at least two moves the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) works with two moves if its size is even and three if it is odd.

## Checks

Run `python3 -B last_matching.py` with [the modified simulation](last_matching.py) and [the even-order simulator](matching_star.py) in the same directory. It exhausts the 14 continuations on order five and 6,386 continuations on order seven up to the comparison for its choice of Bob's moves, and samples 400 continuations on each of orders 9, 11, 13, 17, 21 and 27. The checks include all compatible unresolved correspondences on each sampled play, the protection of payments, the absence of legal fixed interruptions after a switch, and the final two largest defects. The proof does not depend on these checks.
