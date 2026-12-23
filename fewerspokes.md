# Reducing the two-copy bound to 41 leaves

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**The [two-copy obstruction](dualspokes.md) holds for every $m\ge41$.** This proof uses [Tutte's factor theorem, Theorem 1.1 in Brewster, McGuinness and Nielsen](https://faculty.tru.ca/smcguinness/gf_factorfinal.pdf#page=3). The original larger bound has a self-contained degree adjustment argument.

## The local stage

Use exactly the same waiting, early departure and finite lemma. In the case with at most one positive, the absolute label bounds are already 19 by the two calculations in the proof.

For the shortcut at two positives, let $a$ be the number of completed undisturbed waiting columns. These give at least $(a-2)/2$ reds per label. At most twenty more columns are touched when invoking the shortcut.

* With no early departure, the initial column and the final fourteen suffice.
* For an early departure at most five columns are exceptional initially. During further waiting the attack that secures a second positive uses one column and at most three more touched by Blue. After waiting, play involves only the reserve and eleven final columns.

In the still untouched columns pair free moves **within each label**. Answer each blue opening of an intact pair by its mate and play arbitrarily when free. This works whichever color is next. Even with $a>m-20$ the resulting number of reds per label is at least
```math
 (a-2)/2+(m-a-21)/2=(m-23)/2\ge9.
```
If two positives occur only at the end of the reserve the completed waiting columns alone meet the requirement.

## The exterior coloring

Keep all choices of special scores. With at most one positive the absolute special score prescribed is at most 19. Thus with $m\ge41$ each color is needed at least seven times there. With two special leaves this still holds at peak $m-13$. There are always enough ordinary leaves to put the double blue on an unused edge, avoiding the at most three nonzero columns when there is at most one positive.

Let $q\ge m-2$ be the number of ordinary leaves. We verify the same bounds on their required scores on board I.

* In the case with no special leaf both label sums are two, since together they total four. With one special leaf, the sum on I of that leaf and the center scoring $M$ lies between two and four. The other center has absolute score at most 19. Thus in either case the absolute remainder required on I is at most $25<q$.
* For two special leaves $2m+8<3q$ still holds. The bound minus ten on the ordinary scores in II is enough since $m-13\ge28$.

It remains to realize these scores in I after coloring the edges outside the ordinary set. Let $G$ be the free graph on the $q$ ordinary vertices. Each misses at most five neighbors there. Let $f_i$ and $g_i$ be the remaining numbers of red and blue incidences needed at each ordinary vertex. Their sum is its free degree. The sum of the $f_i$ is even by the same total score identity as before. Since every required score has absolute value at most four, and at most $m-q+2+5$ edges at a vertex are fixed,
```math
 \min(f_i,g_i)\ge (m+1-4)/2-(m-q+7)
 = (q-17-(m-q))/2 \ge (q-19)/2.
```

For disjoint vertex subsets $S,T$ put $w=|S|+|T|$. Tutte's left side before subtracting the component count is bounded below by
```math
 f(S)+g(T)-e_G(S,T)\ \ge\ w(q-19)/2-w^2/4.
```
For $1\le w\le q$ this concave quadratic is at least the smaller of its endpoint values, which are $(2q-39)/4$ and $q(q-38)/4$. Both exceed six since $q\ge39$. There can be at most six remaining components, by choosing one vertex from each and using the missing degree bound. When $w=0$, $G$ is connected because two nonadjacent vertices have a common neighbor. Its single component does not count by evenness of the sum of the $f_i$.

Thus the factor theorem supplies the red edges on $G$. Give II the opposite colors and finish the plays as before.

## Allowing early exterior choices

An additional option for Blue might help a two-board comparison. Here is a quantitative obstruction. As before a single Red player controls both strategies. Whenever both copies await Blue with local moves remaining, Blue may now **start with an exterior edge** in either copy. Count these choices in a graph $P$ on the leaves. Red can immediately take a different exterior edge, causing the usual blue copy, then take the counterpart of the original edge. This returns the choice to Blue. All other rules are unchanged.

**Proposition.** If $\Delta(P)\le D$ throughout and $m\ge12D+61$, Red can still obtain two strict wins. The choices in $P$ may be adaptive and need not be announced. This allows linearly many arbitrary early choices, and even quadratically many choices under the degree restriction.

### Protecting the exterior completion

Call the different edge chosen in the response above a balancing edge. Maintain a graph $Q$ of all balancing edges and all transfers used for switching boards before the final pause. Do not include the counterparts of edges of $P$. The number of edges of $Q$ never exceeds $2m+mD/2$. Red can maintain
```math
 \Delta(Q)\le2D+8.
```
Indeed just before adding an edge fewer than half the vertices have reached $2D+8$, by the strict inequality on the number of edges so far. Among the others any vertex has at most $3D+8$ unavailable neighbors in $P\cup Q$, including the pending exterior choice if present. There are more than $3D+9$ such vertices, so a free edge exists. All exterior edges outside the pending choice have identical availability in the two copies. Each early exterior choice is thus answered without using any local move. The graph $P$ has bounded size and Blue must eventually resume local play.

At the usual pause $P\cup Q$ has maximum degree at most $3D+8$. Use the construction above, with just one change in the special scores. With at least two positives the local argument now gives label scores at least $1-m+2(m-23)/2=-22$. Thus choose the special peak from 24 and 25 by parity. It sums to at least two with every center. The two special scores on I still sum to between two and four. All absolute values of the prescribed peaks are at most 25, so each color is required at least $(m-24)/2$ times. At most $3D+11$ incidences at a special vertex are fixed before completing its colors, which fits. We can still choose the possible double blue between ordinary leaves, avoiding all nonzero columns when there is at most one positive, by the degree bound.

The ordinary scores on I are unchanged in their bounds. On II they are at least minus ten in the case of two or more positives, sufficient for the new peak. Each ordinary vertex misses at most $3D+9$ neighbors in the remaining free graph. Thus the same factor argument now uses
```math
 \min(f_i,g_i)\ge(q-29-6D)/2,
 \qquad f(S)+g(T)-e_G(S,T)\ge w(q-29-6D)/2-w^2/4.
```
For $q\ge12D+59$ the lower bound is at least $q/4$ at both endpoints $1,q$, hence throughout the interval. This exceeds $3D+10$, the maximum possible number of components. For the empty test sets the graph is connected by the same common-neighbor argument. The same completion and turn order now work. In particular Blue has no further opportunity to start with an exterior edge during the transfers after the pause.
