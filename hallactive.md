# Classification when pairs can be assigned at the vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) with $g=2r>0$ free edges. Write $V$ for the active vertices and $n=|V|$. For $i\in V$ define
```math
 b_i=W_i-1,\qquad W_i=(l_i-s_i)/2.
```
Write $`Y=\{i\in V:b_i>0\}`$. For a set $X\subseteq V$, let $e(X)$ count the free edges with both ends in $X$.

**Theorem.** Suppose Bob can force a strict win playing second but cannot force a heavy win playing first. If
```math
 e(X)\le\sum_{i\in X}(s_i+2)\qquad(X\subseteq V),
```
then the free graph and scores are exactly [the two-center family](twoactive.md#the-family-and-its-application). This condition holds throughout the family. No bound on $g$ is needed.

## Pairs and the time when heavy outcomes become impossible

By [the two-color argument](twoactive.md#reducing-to-a-finite-list) every edge occurs in each color in some light outcome. Thus $b_i\ge0$ on $V$. All isolates have score zero by [the last exchange](twodefect.md#exchanges). We have
```math
 \sum_{i\in V}W_i=2r+1,\qquad \sum_{i\in V}b_i=2r+1-n.
```
With $t_i$ red edges at $i$, the final score is $2(t_i-W_i)$. Alice wants to reach $b_i$ red incidences at every active vertex, making a heavy outcome impossible.

The hypothesis is precisely Hall's condition for assigning $2b_i$ distinct incident edges to each $i$, with no edge assigned twice. Indeed the number of edges incident with $X$ is $\sum_{i\in X}l_i-e(X)$. Conversely in the two-center family only the centers can have positive demand. Each has $2b_i\le r$, and their incident edge sets are disjoint.

Pair the assigned edges at each vertex. Alice can get a red in every pair using one red move per pair. If Bob opens an untouched pair she answers by its mate. Otherwise she opens an untouched pair while one exists. This also works for an assignment made during play with Bob next.

Here is a restriction on timing. If Alice can reach all the demands in at most $r-2$ moves, consider the game against the strict second-player strategy just after as many blue replies. There are $k\ge4$ free edges. Every continuation following the strategy must be light. At a vertex $i$ let $W'_i$ be $W_i$ minus the red incidences already played there, using zero on the original isolates. Then $0\le W'_i\le1$, and $\sum_i W'_i=k+1$. Every vertex still incident with a free edge needs $W'_i=1$ since Alice can take that edge. Each free edge is adjacent to at most one other. Otherwise Alice takes it and then a still available adjacent edge, exceeding some $W'_i$. So the free edges form single edges and two-edge paths, using at least $3k/2$ vertices. This contradicts $3k/2>k+1$.

The assignment uses at most $2r$ edges. By the timing restriction, it uses at least $2(r-1)$. Thus $n=r+2$ or $n=r+1$.

## The case of two unused edges

Suppose $n=r+2$. If an edge joins two vertices of $Y$, Alice starts with it. Both demands decrease by one. For the residual assignment simply discard the played edge if assigned and trim the lists at its ends. Alice reaches all demands with at most $1+(r-3)=r-2$ moves, impossible. Thus $Y$ is independent.

In a light outcome each of the $r$ red edges needs an end outside $Y$. Each such vertex has $W_i=1$ and can receive at most one red, so $|Y|\le2$. We may take $r\ge4$ by [the finite classification](twoactive.md). A single vertex of positive demand would need degree at least $2r-2>n-1$, and the demands sum to $r-1$. Thus there are two such vertices. Now the $r$ vertices outside $Y$ leave no room for a red edge between them. Since every edge can be red in some light outcome, no such edge exists. All $2r$ edges run between the two parts, giving $K_{2,r}$. The noncenters have degree two and $W_i=1$, hence score zero. Both centers together finish at minus two in every coloring with $r$ red edges. Only the centers can be negative in a light outcome, so [the two-defect theorem](twodefect.md) gives the result.

## When every edge is assigned

Suppose $n=r+1$. We will exclude this case. It suffices to do so for $r\ge5$ by [the finite classification](twoactive.md). Direct every edge toward the vertex to which it is assigned. Each $i\in V$ has indegree $2b_i$ and outdegree $s_i+2$. Thus every head lies in $Y$ and $V\setminus Y$ is independent. A set of vertices in $Y$ is tight in Hall's condition exactly when no edge points from it to its complement.

Call an edge within $Y$ a possible first move. For such an opening $xy$ by Alice, call a different edge within $Y$ eligible if each of its ends has positive demand after subtracting one at $x,y$. The following observation will be used twice.

**Observation.** Suppose each vertex of $Y$ without outgoing edges belongs to $`\{x,y\}`$. Then there is at most one eligible edge.

Indeed suppose there are at least two. Let Bob answer with $h$. Alice wants to take an eligible edge $f$ so that Hall's condition still holds after the two red moves and one blue move, with demands reduced for each red incidence. Only subsets of $Y$ need be tested. For any set with $m\ge1$ of those red incidences, its demand for edges has decreased by $2m$ and the number available has decreased by at most $m+1$. Thus only originally tight sets incident with $h$ and missing $x,y$ could cause trouble. It suffices for $f$ to touch every such set.

If there are no such sets, take any available eligible edge. Otherwise each such set contains the head of $h$ and all vertices reachable from it by directed paths. Among the reachable vertices choose a strongly connected component with no outgoing edge. It avoids $x,y$, and has at least three vertices, since a singleton would have no outgoing edge at all and a simple graph cannot have a directed two-cycle. Hence it contains an edge $f$ other than $h$. This edge is eligible and works for all the sets at once. The two red moves have satisfied four units of demand. Alice can now meet the rest using at most $r-4$ more moves, violating the timing restriction. This proves the observation.

## A vertex with no outgoing edge

First suppose some $z\in V$ has outdegree zero. Pair all incoming edges at each vertex. Alice can split every pair with any prescribed first red move, by the procedure above. Against Bob's strict strategy this forces a light outcome. At each vertex the number of red incoming edges is $b_i$, so there is exactly one red outgoing edge at every vertex except the negative one. Hence $z$ is the only vertex of outdegree zero. There is no vertex of outdegree one either. Alice could start by taking the mate of its unique outgoing edge and make that edge blue. The $2r$ edges and $r+1$ vertices now imply that every vertex other than $z$ has outdegree two.

Write $q=|Y|$. We have $z\in Y$, since its degree is positive and all its incident edges point to it. Within $Y$ there are $2q-2$ edges, counting the outgoing edges. The case $q=1$ is impossible since one vertex could not receive $2r$ edges in a simple graph on $r+1$ vertices. Thus $q\ge4$ by simplicity.

If $z$ has a neighbor $y\in Y$, take $zy$ as first move. If $b_z\ge2$, all edges within $Y$ avoiding $y$ are eligible, at least $2q-2-(q-1)=q-1$ of them. If $b_z=1$, its degree is two, leaving at least $2q-2-2-(q-1)+1=q-2$ edges avoiding both ends. Both cases contradict the observation.

Otherwise set aside the pairs at $z$. Their edges only go to vertices outside $Y$. On the other edges the same observation holds with $`Y'=Y\setminus\{z\}`$, counting only the remaining demands. More explicitly, Alice starts within $Y'$, answering any intervening blue opening of a pair at $z$ by the mate until the first blue move elsewhere. The observation's Hall calculation applies unchanged to the other edges, since all assignments there are to $Y'$ and each vertex there has outgoing edges in $Y'$. The pairs at $z$ still use just one red move each, so saving two moves elsewhere gives the same timing contradiction. But $Y'$ spans $2|Y'|$ edges. After any opening there, at least $2|Y'|-2(|Y'|-1)+1=3$ edges avoid both ends, impossible.

## Positive outdegrees

It remains to consider the case where every vertex has an outgoing edge. The subgraph on $Y$ has $q=|Y|\ge3$ vertices and $M\ge q$ edges. Write $d_i$ for its undirected degrees. By the observation, for every edge $xy$ in this subgraph at most one edge avoids both ends. Consequently
```math
 d_x+d_y\ge M.
```

We first prove $q\le4$. Suppose $q\ge5$. If there is a leaf, its neighbor has degree at least $M-1\ge q-1$, so $M=q$ and the graph is a star with one extra edge. This extra edge misses $q-3\ge2$ star edges, a contradiction. Otherwise the minimum degree $\delta$ satisfies
```math
 q\delta/2\le M\le\delta+q-1
```
by taking an edge at a vertex of minimum degree. Thus $\delta=2$ and $M$ is $q$ or $q+1$. The first case has every degree two, contradicting the degree sum bound on edges. In the second, a neighbor of a degree-two vertex is adjacent to all others. The two edges outside that star must touch every other vertex. This requires $q=5$ and two disjoint edges. Each has degree sum four instead of the required six, also impossible.

The directed graph on $Y$ thus has a unique strongly connected component with no outgoing edge, since each such component has size at least three. Write $S$ for its vertices. Every nonempty tight set in $Y$ contains $S$.

If some $u\in V\setminus Y$ has degree at least three, at least one of its neighbors lies in $S$. Alice plays from $u$ to that neighbor first. Whatever Bob's answer, she then plays from $u$ to another neighbor. These moves satisfy two units of demand in $Y$. The Hall calculation in the observation still works, since every nonempty tight set in $Y$ already received the first red incidence. Thus Alice can meet all remaining demands with her $r-2$ moves. Every score then finishes at least minus two, while $u$ finishes at least two by $W_u=1$. This contradicts strictness.

Hence every vertex outside $Y$ has degree at most two. Counting their edges gives
```math
 2r-M\le 2(r+1-q),\qquad M\ge2q-2.
```
Since $3\le q\le4$, this requires $q=4$ and the subgraph on $Y$ to be complete. Some $x\in Y$ has $b_x\ge2$ since the demands sum to $r\ge5$. On opening any edge $xy$ within $Y$, all three edges of the triangle avoiding $y$ are eligible. This final contradiction proves the theorem.
