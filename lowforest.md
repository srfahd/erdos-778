# Acyclic low components in the deficiency-two lemma

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md). A pseudoforest is a graph in which every connected component contains at most one cycle. The low graph is induced by vertices whose slack is at most one.

**Lemma.** In [the deficiency-two theorem with one zero](secondzero.md), the hypothesis $L\ge2$ may be replaced as follows. In the minimal board $M$ the low graph is a pseudoforest and its component containing the zero is acyclic. The same replacement works in [the residual consequence](secondzero.md#a-consequence-for-the-residual-game).

## Opening a connected board of deficiency three

First record two observations for the [tree-cutting lemma](cuttrees.md) on a connected minimal board $H$ of deficiency three with nonnegative slacks.

* With at most two zeros, it always applies. The case not included there is two zeros with all slacks at most one. As in [the connected case for three units](threezeros.md#the-connected-case), an edge at a zero outside all blocks is good. A block containing a zero has exactly one edge to its complement and contains just that zero. Taking the crossing is good and separates the zeros. This leaves a pairing or maximum one with the smallest deficient set cyclic.
* With exactly three zeros it suffices that the low components are all pseudoforests, the three zeros do not all lie in one low component and every low component containing two zeros is acyclic. Indeed there is now at most one path between two zeros in the low graph. The proofs for [two together and a third apart](cuttrees.md#two-zeros-together-and-a-third-apart) and [three distinct components](cuttrees.md#three-distinct-low-components) need the bound on $L$ only to prove acyclicity of a component containing two zeros in the presence of a Y. This acyclicity is now given. If there is no Y, use the unique path if present or any good edge otherwise.

## The proof with one zero

Follow [the original proof](secondzero.md). The disconnected case, a red opening and a blue single are unchanged. If a blue edge touches the zero $z$ and $z$ has internal degree one, pair what remains there after the reply. A new zero, if present, is a neighbor of $z$ originally of slack one. Its new low component is a subtree of the old one. If no zero remains, use [the positive slack lemma](secondboard.md). At higher internal degree, when the other end had slack one, there is no alternative low path to it since the low component of $z$ is acyclic.

Suppose Bob takes an internal edge $xy$ missing $z$. If this creates at most two zeros and the board remains connected, use the first observation. If it creates three, both $x,y$ had slack one. The new low graph is obtained simply by deleting $xy$ from the old low graph. All three zeros cannot lie in the same component, since that would give a cycle through $xy$ in the old component of $z$. Any two zeros in one component lie in a tree. This follows for a pair involving $z$ by the original hypothesis. For the other pair, if $x,y$ remain connected after deletion, their old component lost its only cycle. Thus the second observation applies.

Finally suppose $xy$ was a bridge. As in [the original proof](secondzero.md#the-blue-edge-misses-the-zero) only the case of a tree of deficiency one and another component of deficiency two containing a zero needs a check. Then there are three zeros. The tree is a path with two zero ends. It cannot contain both $x,y$, since they are on opposite sides of the deleted bridge. Thus one end is $z$ and the other, say $x$, was a neighbor of $y$ in the original low graph. Hence $y$ also lay in the original tree containing $z$, and its component remains acyclic. Induction applies on the component of deficiency two.

This strategy has exactly the same accounting as in [the original residual proof](secondzero.md#a-consequence-for-the-residual-game). If two savings are impossible, any reductions at pendant zeros end in an internal red move leaving pair assignments. The current minimal board still had at least four vertices since it had deficiency two with at most one zero. The same three unassigned moves give the contradiction.
