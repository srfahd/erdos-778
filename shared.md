# Two red partner edges and a common blue endpoint

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed conventions of [the star comparison](starinterrupt.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The following is a terminal lemma. It requires the indicated configuration when Bob starts on the leaves. It does not assert that Bob can always arrange it.

## A decision with two extra edges

Let $G$ be a remaining board on at least two vertices with initial signed scores $c$ which reverse under an automorphism of $G$. Write $F$ for the sum of maximum and minimum. Suppose the completed scores in this game are all even, or all odd. Now add two more free edges $ij$ and $ik$, off the board $G$, and adjust the initial scores so that coloring $ij$ blue and $ik$ red restores precisely $c$.

**Lemma.** Bob as first player on the enlarged board can force $F\le0$. If the enlarged board has at least three edges he can exclude a final all-zero vector.

If Bob as second can ensure $F\le0$ on $G$, take $ij$ in blue immediately, concede $ik$ red and play second on $G$. The [spare rule](adaptive.md#1-a-stronger-game) handles a red move on the concession. If Bob cannot do this, Alice as first can force $F\ge2$ by parity. By reversing signs and applying the automorphism Bob as first can force $F\le-2$ on $G$. Start that game and split the two extra edges. Relative to the preferred coloring the opposite split increases a single score by two at $j$, decreases one by two at $k$, and leaves $i$ unchanged. Hence $F$ increases by at most two, by the [single-coordinate inequality](starinterrupt.md#signed-symmetry-and-terminal-exchanges). In both cases the last exchange, applied to the actual enlarged game after establishing the nonpositive bound, excludes all zeros.

## Application to two fixed red edges

Let an involution $p$ pair $a,a'$ and $b,b'$. With odd order also pair $s,t$ and with even order use $s=t=h$, a fixed point. Suppose away from the moves listed below the free graph is invariant and the leaf scores reverse, except for one additional point on $h$ in even order. The center is at most two in odd order and at most one in even order. In the actual position the red edges $aa',bb'$ and the blue edges $as,ab$ are occupied. Their two blue images $a't,a'b'$ are still free. We require at least three remaining moves on the leaves. Assume Bob starts.

Provisionally color $a'b'$ blue and $a't$ red. The remaining graph is invariant. The two fixed red edges add two to each of their partner sums. The two blue edges from $a$ and the new colors on the two images exactly cancel these changes. Indeed the increments at $a,a'$ are minus one and one, those at $b,b'$ are zero, and $s,t$ receive opposite increments. Thus the comparison is symmetric, apart from the extra point in even order.

For odd order the lemma applies with $i=a'$, $j=b'$, $k=t$. The minimum leaf score is at most minus two after excluding all zeros.

For even order temporarily suppress the extra point at $h$. If Bob wins as second on the resulting symmetric game, choose the preferred split as above. Restoring one point increases $F$ by at most one and the final $F$ is even. Otherwise Bob starts that symmetric game with a guarantee of $F\le-1$, using strictness alone. With the preferred split he loses at most one point. With the opposite split the entire correction, including the suppressed point, is plus two at $b'$ and minus one at $h$. Thus $F\le1$ either way and parity again suffices. The minimum leaf score is at most minus one.
