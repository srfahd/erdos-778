# Four possible defects give a bipartite graph

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) with a positive even number of free edges. Bob can force a strict win as second player but cannot force a heavy win as first player. Let $D$ consist of all possible locations of the negative vertex in light colorings.

**Theorem.** If $|D|=4$, then the active graph is bipartite with one part $D$.

By [connectivity](connected.md) and [the defect cover theorem](defectcover.md), every edge is incident with a center, meaning an element of $D$. Call the other active vertices rows. Every row has at least two neighbors. By [the finite classification](twoactive.md), we can take the number $g$ of edges to be at least fourteen, so there is at least one row.

## The internal data

Suppose the set $E$ of edges between centers is nonempty. Write $d_i$ for the degree in $E$, and $l_i$ for the full free degree. The number $r$ of red edges in $E$ is constant over light colorings since every row $u$ has red degree $W_u=(l_u-s_u)/2$, where $s_u$ is its initial score. In particular
```math
 2r=\sum_{i\in D}W_i-1-\sum_{u\notin D}W_u .
```
Every edge can have either color, so $0<r<|E|$.

Put $w_i=\min(W_i,d_i+1)$ for centers. Then $\sum_{i\in D}w_i>2r+1$. This follows from the count above if there is no truncation. Otherwise choose a truncated vertex $i$ and a light coloring with another center negative. At $i$ its internal red degree is at most $w_i-1$. At every other vertex the internal red degree plus the indicator for being negative is at most $w_j$. Summing gives the strict inequality.

The [reader](fourinner.py) enumerates every labeled $E$ on four vertices, the choices $1\le w_i\le d_i+1$, and the allowed $r$. For each choice start with all pairs $(v,R)$ of a negative center and a set of $r$ internal red edges with the degree bounds just given. For every internal blue $vu$, all red edges incident with $u$ must be internal, as exchanging colors would otherwise move the negative vertex to a row. Thus its internal red degree must be $w_u$ and each exchange with such a red edge must give another possible pair. Repeatedly remove pairs failing either requirement. This preserves all actual light colorings.

Require every center to occur as the negative vertex, each internal edge to occur in red and each internal edge to occur in blue incident with the negative vertex. The last condition is proved in [the exchange argument](defectcover.md#moving-the-negative-score). Run `python3 fourinner.py`. Up to simultaneous permutation of edges and capacities the list is as follows.

| Internal edges | $w$ | $r$ |
| --- | --- | ---: |
| 01 02 12 | 1,1,1,1 | 1 |
| 01 02 03 12 | 2,1,1,2 | 2 |
| 01 02 03 12 13 | 2,2,1,3 | 3 |
| 01 02 03 12 13 23 | 2,2,2,4 | 4 |

## Bounding the rows

In each case the only center with $w_i=d_i+1$ is vertex 3. Write $W_3=w_3+c$. The number of red edges to rows is $1+c$ by the displayed count. At least $c$ of these are at vertex 3 since its internal degree is $d_3$. Thus at most one red edge to a row avoids vertex 3. For each row consider a light coloring with its edge to vertex 3 blue, if such an edge exists. This proves $W_u=1$ for every row, since each has at least one red edge. Consequently there are $1+c$ rows. Now $W_3=d_3+1+c\le l_3$, so vertex 3 meets all rows and $W_3=l_3$.

The total excess of row degrees over two is $2r-|E|$ by counting red edges and using $g/2=r+1+c$. This excludes the first line. There is at most one row of degree two. Indeed if there were two such rows, omit their two edges at vertex 3 as a split pair using [projection](contraction.md#removing-pairs). Project both second-player strategies. The heavy test depends only on the remaining moves, since vertex 3 gets zero contribution from the omitted pair and the two rows can only finish between minus two and two. Start the projected strict strategy with a prescribed blue edge between vertex 3 and another center, using [the exact spare move](criticaltime.md#a-prescribed-red-edge). Against the projected strategy preventing a heavy win, its simulated completion must be light. But vertex 3 has at least two blue incidences and $W_3=l_3$, giving score at most minus four.

The total excess is now at most two. The only way to have at least fourteen edges is the last line with three rows of degrees $2,3,3$ and exactly fourteen edges.

## The last board

At vertex 3 pair the six edges arbitrarily. Bob can get one blue in each pair, giving a score at most minus six. The rows have $W_u=1$ and degree at most three, so each scores at most four. The other three centers have $W_i=2$. To cap their scores at four, Bob needs at least $l_i-4$ blue edges at each. Their degrees total fourteen, with each between three and six. At most two require blue edges and at most one requires two. For a vertex needing two, take four edges avoiding vertex 3 and pair them. For the vertices needing just one, successively take two unused edges avoiding vertex 3 and pair them. Each such vertex has four edges avoiding vertex 3 and at most one can have been taken at another center. Thus all pairs are disjoint.

Bob as first player can hit all these pairs by answering any fresh pair with its mate and making a spare move when necessary. This gives a heavy win, the final contradiction.
