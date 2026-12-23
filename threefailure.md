# Classification with three missing assignments

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [notation and strategy assumptions for two missing assignments](borderhall.md). There are $2r$ moves on $n$ active vertices. Bob can force a strict win as second player but cannot force a heavy win as first player.

**Theorem.** If the minimum initial score is at least minus one and the maximum deficiency is at most three, the game belongs to [the two-center family](twoactive.md#the-family-and-its-application).

It remains to exclude maximum three. The [finite result](twoactive.md) lets us take $r\ge7$. We have $2r+2-2n=d(V)\le3$, giving $n\ge r$. The total demand is $2r+1-n\le r+1$, and the initial slacks $t_i=s_i+2$ are all positive.

## Choosing the opening

Let $Y$ consist of the vertices of positive demand. Let $K$ be the intersection of all subsets of $Y$ of deficiency three. This family is nonempty since dropping vertices of zero demand cannot decrease deficiency. By supermodularity $d(K)=3$. We have $|K|\ge5$ by simplicity and $e(K)\ge |K|+3$. Removing any $i\in K$ shows that its degree within $K$ is at least $t_i+1\ge2$.

For $P\subseteq K$ put
```math
 c(P)=3-d(K\setminus P).
```
This function is submodular and is at least one for every nonempty $P$. The inclusion-maximal sets of cost one are disjoint, since two intersecting sets of cost one have union of cost one. Call an edge within $K$ good if no set of cost one contains both ends.

Suppose there is no good edge. Then the maximal sets of cost one partition $K$, since there are no isolated vertices. No edge joins two parts. Thus each part has deficiency one and there are exactly three parts. No subset of a part can have larger deficiency, since replacing the part by such a subset would increase $d(K)$ beyond three.

Assign to each part all moves meeting it, treating crossings as singles there. This is disjoint. On the remaining board every set $X$ outside $K$ has deficiency $d(X\cup K)-d(K)\le0$, so Alice can pair the demands there. On each part she uses [the one-unit lemma](almosthall.md), saving a red move. As in that lemma she answers the board where Bob plays when needed, initiating an outstanding task on a free turn. The three savings meet every demand within $r-2$ red moves, contradicting [the timing restriction](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

## Consequences of every good opening

Fix a strict second-player strategy for Bob. Alice opens on any good edge $xy$. Every subset $X$ of $Y$ of deficiency two meets this edge. Indeed supermodularity gives $d(X\cap K)\ge2$, so either $K\subseteq X$ or $K\setminus X$ has cost one. Sets of deficiency three contain both ends. The maximum remaining deficiency is therefore at most one.

At least two eligible edges remain, meaning edges with both ends still demanded. Indeed let $D$ be the subset of $x,y$ whose demands were exhausted. In the original graph $d(K\setminus D)\ge3-2|D|$, since each removed demand is one. If $D$ is nonempty, at least
```math
 |K|-|D|+3-2|D|\ge2
```
edges remain within $K\setminus D$, since the original slacks there were positive. If $D$ is empty just omit the opening from the edges inside $K$.

By [the second saving argument](thirdsaving.md#the-second-saving), Alice can answer Bob with an eligible red move leaving maximum deficiency at most one, and at most one zero slack apart from isolated zeros. This uses only positive slacks and maximum deficiency at most one before Bob's turn, with at least two eligible edges. If maximum one remains, set aside isolated zeros with their pairs and apply [the one-unit lemma](almosthall.md) to save a third move, impossible by timing. Thus a Hall assignment exists. If $n>r$ the two savings already meet all demands within $r-2$ moves, also impossible.

So $n=r$. The [three unassigned moves lemma](nopending.md) gives $|K|\le |Y|\le6$. By [the intact links lemma](intactpair.md), the original graph contains a unique pair of vertices $A,B$ joined to every other vertex, and **none of these links can have been used in the opening**. This applies to every good opening.

## A good opening on a link

Since the original graph has just four edges besides the links, $K$ must contain at least one of $A,B$, say $A$. Every set of cost one has at most two vertices, since its complement in $K$ has deficiency two, hence at least four vertices, and $|K|\le6$. At most one maximal set of cost one contains $A$. Choose a vertex of $K$ outside $A,B$ and outside any such set containing $A$. This is possible since $|K|\ge5$. Its link to $A$ is a good edge, a contradiction.
