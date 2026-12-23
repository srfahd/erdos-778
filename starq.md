# An obstruction to withdrawing pairs in Q

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win17.md) on $K_n$. In Q, Alice starts with a preplayed red edge incident to $a$. Let her take successive further red spokes at this same center. Bob's replies are arbitrary. Consider any point immediately after a reply and before Alice's first move missing $a$, even if the spokes have just run out.

## The withdrawal rule

Withdraw one or more vertex pairs, leaving a nonempty core. Reserve a game on that core, optionally keeping certain free crossings to the withdrawn pairs as links. One may also take free edges out of the core, as in the [order-seventeen ending](final17.md). On the remaining edges, including any such deleted core edges, use any strategy, Alice first, guaranteeing the following integral upper bounds at completion.

* Every withdrawn sum, including its current score but excluding future play of the links, is nonpositive.
* Each core score, including its current score but excluding future play of the reserved game, is at most $c_i$.

One can of course require a negative bound for a pair to pay for a link. Define the **augmented** core bounds $u_i=c_i+l_i$ where $l_i$ counts the links at $i$. This is a way of measuring the target. It does not oblige Bob to concede the links.

**Proposition.** Suppose each $u_i\le2$ and $\sum u_i\le4$. Then at most two pairs can be withdrawn.

1. If $\sum u_i\le2$, exactly one pair is withdrawn. The remaining board with bounds $u_i$ is P at $a$ after some number of split spoke rounds, possibly zero. That is, $u_a=2$, there are equally many positive and negative leaves with bounds one and minus one respectively, all other bounds are zero, and only the spokes to those signed leaves are occupied. No links or deleted core edges are possible.
2. With two pairs withdrawn, $\sum u_i=4$. The target is W at $a$ after split spoke rounds, with two more positive leaves than negative and otherwise as above. Again there are no links or deleted core edges.
3. If the center is withdrawn, there is one withdrawn pair. The core is a full clique with exactly two bounds two and the rest zero. At each of these two vertices a single crossing to the pair remains free before reservation. Both or neither can be links.

In particular on fifteen, targets of total at most two cannot bypass the marked thirteen or one of its spoke continuations by this mechanism. Removing two pairs would require W11 or one of its continuations. The [four-link target](lean27.md#two-and-four-links), of augmented total four, is impossible at either order. If the center survives, only the marked vertex of that target has positive unaugmented bound, equal to one. So $a$ would be that vertex and have score one. All blue moves would have been spokes, so after at least one reply the center would have three or more occupied spokes. It must have none to other surviving vertices in that target. Part 2 excludes two withdrawn pairs with links, and a single pair does not suffice.

## Proof

Write $d$ for current scores. On every Alice turn a coordinate subject to an upper bound must already be at most that bound. Alice can keep taking the available edge of greatest weight at the coordinate, counting both ends of a withdrawn pair's internal edge. Each red move scores at least as much there as the next blue move costs. A pair with internal edge free must even have sum at most minus one, since Alice can take it first, scoring two before Bob can recover at most one.

Thus $u_i\ge d_i+l_i$. Put $D$ equal to the negative of the sum of the withdrawn scores. The current total is two, so the core has current total $2+D$, with $0\le D\le2$. Whenever $\sum u_i=2+D$, we have $u_i=c_i=d_i$ everywhere in the core. There are no links and no deleted core edges, since opening one of the latter would force a blue reply at both endpoints.

Let $r$ be the number of red spokes, $b$ the number of blue spokes and $h$ the number of blue nonspokes. Thus $r=b+h+1$ and $d_a=h+1$.

## Center withdrawn

Its pair $X$ must have sum zero and the mate must have score $-h-1$, possible only at a blue spoke meeting all $h$ nonspokes. No other leaf can have score more than one. The core therefore contains at least $2+D$ leaves of score one. Each has a red spoke but no other occupied edge, hence exactly one free crossing to $X$. At each we must have $u_i\ge2$. Otherwise there is no link there, and Alice can take that crossing, forcing a reply at both $i$ and $X$.

Thus $\sum u_i\ge4+2D$. Equality with four forces $D=0$, exactly two positive leaves $v,w$ and no negatives in the core. No further pair can have been withdrawn since its own edge would be free. All occupied edges meet $X$, and each ordinary leaf has either two or no free crossings to it.

Only the crossings to $v,w$ can be links. Their number must be even since otherwise Alice can exhaust the odd number of remaining edges at $X$, forcing a positive sum. If both are links, $c_i=d_i$ on the core, precluding any deleted core edges.

Suppose there are no links. Every ordinary leaf $t$ is at its bound, so no deleted edge can join two ordinary leaves. And $t$ must have an even number of deleted edges since it has an even number of crossings and Alice can exhaust its edges in this part of the game. Thus any deletion there deletes both $tv,tw$. At most one such $t$ exists. Otherwise Alice takes two deleted edges at $v$ going to distinct ordinary leaves, and each reply is forced at the corresponding ordinary leaf, leaving $v$ above its bound.

If such a $t$ exists, open $tv$. Bob must reply at $t$. If he takes $tw$, Alice takes the sole crossing from $v$ to $X$, both now at their bounds. Otherwise he takes a crossing from $t$ to $X$. Alice takes the crossing from $v$ to $X$, and Bob must have $vw$ available as a deleted edge and take it. Then $X$ and $t$ are both at their bounds and Alice takes their only remaining crossing. This is impossible. Finally if only $vw$ was deleted, Alice takes it. At least one of $v,w$ then has score two and its sole remaining crossing free. Taking that crossing wins the attack. This proves part 3.

## Center retained

Now $h\le1$. If $\sum u_i\le2$, then $D=0$ and all $u_i=d_i$. Every withdrawn pair must have its own edge occupied, so $h=1$ and this edge joins the two withdrawn vertices. Both must have red spokes for their sum to be zero. Deleting them leaves $r-2=b$ positive spokes, as claimed.

Suppose at least two pairs are withdrawn. First exclude two pairs with both internal edges free. They would each have sum minus one since $D\le2$. Thus $D=2$, all $u_i=d_i$ and there are no links. Their mutual edges must be evenly many. Alice can play them out one after another. Bob must use the same type, since touching only one pair would leave the other at zero with its internal edge free. Similarly each of these pairs has evenly many free crossings to every core vertex. Here a reply outside that group would either leave the pair at zero with free internal edge or leave the core vertex above its bound.

Consequently neither pair meets a played nonspoke. Indeed its other endpoint could be neither in the core nor in the other pair by the two parity tests. Any additional pair has its own edge occupied and would use up the only possible played nonspoke. But then each of the two pairs with free internal edges has exactly one blue spoke and one unplayed spoke to give sum minus one. This violates parity at $a$.

There must therefore be precisely two pairs and one internal edge played, so $h=1$. The center has score two. It has no links and is at its bound. If $D=1$, the pair with free internal edge has sum minus one. Its vertices have precisely one blue spoke and one unplayed spoke. Alice takes the latter, forcing a reply at both the center and this pair, which is impossible. Hence $D=2$. All bounds are the current scores and the leaf scores sum to two. This proves part 2.

These forms are attainable when enough vertices are available. For P take the edge between the first two red leaves in blue and then split spoke rounds until withdrawal of those two leaves. For W do the same, withdrawing also two negative leaves and conceding their internal edge. For part 3 answer the second red spoke with a blue spoke and withdraw the center together with that blue leaf. Keep or split the two indicated crossings. In all cases split remaining crossings of the same type.

This rule concerns independent upper bounds. It does not exclude drawing a negative payment from the link game, using a larger augmented total, or waiting past the first interruption.
