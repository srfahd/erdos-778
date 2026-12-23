# Three exterior vertices with the comparison chosen at the end

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778). The [three-vertex transfer](degree.md) uses a strict first-player victory for Blue on a core of order $m$. Write all scores as red degree minus blue degree. A row is the three edges joining one core vertex to the three exterior vertices. The exterior game includes all rows and the three edges within the exterior.

A strict core win gives a maximum plus minimum of at most $-2$ there. For odd $m$ its minimum is at most $-2$. If every row has score at most one, the core comparison therefore remains nonpositive and some core score is at most $-1$. Write $H,L$ for the largest and smallest final exterior scores. It suffices that
```math
 H\le 1\qquad\text{or}\qquad H+L\le0.
```
Indeed, the first inequality covers every exterior vertex by the core minimum. The second covers them all by the exterior minimum. This allows the choice of the comparing vertices to depend on the entire play. It includes a nonpositive exterior pair and a third vertex of score at most one, even if the pair is chosen at the end.

**Proposition.** For every odd $m\ge7$, on $K_{m+3}$ Alice can prevent the following plan.

* At some point just after a blue move, choose a core of order $m$ with exactly one blue edge played in it and no red edge.
* With Alice first on the remaining exterior edges, guarantee both that every row has score at most one and that the displayed disjunction holds.

In particular, allowing the singleton in the [odd-gap obstruction](gapodd.md) to change during play does not suffice in the missing residue $m\equiv3\pmod4$. The proposition concerns a uniform exterior target. It leaves open transfers exploiting a stronger core minimum, the location of that minimum, or differences in the timing of the two games.

## The three standard positions

Here is a direct check for the [standard openings](degree.md#2-three-extra-vertices). In all three cases $pq$ is blue, $vx$ red and the exterior vertices are $v,p,q$. Whenever a row has two reds and its last edge is free, Bob must take it or Alice wins the row on her next move.

* In I the other red is $vp$. Take $px$, forcing $qx$, then take $qv$. The scores at $v,p,q$ are $3,1,-1$.
* In II the other red is $vy$. Take $px,qy$ in turn, forcing $qx,py$.
* In III the other red is $py$. Take $qx,vy$ in turn, forcing $px,qy$.

In II and III the scores are now $2,-1,-1$ and the remaining internal edges are $vp,vq$. Keep one fresh row $z$ and take $vz$. If Bob takes $vp$, take $pz$, forcing $qz$, then take $vq$. If Bob takes $pz$, take $vp$ and split $qz,vq$. The other replies are symmetric. This gives $v$ at least three and both $p,q$ at minus one. In each case all unused rows can be canceled in pairs as below.

## All choices of the core

Alice makes a matching for up to four moves. After three rounds she has at least four vertices missed by red and at most three blue edges, so a fourth disjoint red is possible. Earlier extensions are easier. Four disjoint reds exclude every red-free core of order $m$, even later.

Suppose Bob commits after $s$ rounds. Let $\ell$ count internal exterior red edges. The matching uses $s+\ell\le3$ exterior vertices. Name these vertices within $0,1,2$ and number the rows from 3. Up to relabeling the red crossings are $(i,3+i)$ for $0\le i<s-\ell$, with the edge $12$ added if $\ell=1$. The $s-1$ blue exterior edges can be anywhere still available. They touch at most two rows outside those already used by red, so it suffices to include the first $s-\ell+2$ rows when listing blue choices. The core blue edge has no effect on the exterior target.

Alice reduces the exterior game as follows.

1. In each row with red but no blue she chooses which of the two remaining edges to take, forcing Bob to take the other. This gives her the choice of the two opposite signs at their exterior endpoints.
2. Pair off the untouched rows, leaving at most one. For each pair, match the two spokes at each exterior vertex. Among the rows already containing blue, pair free spokes at each exterior vertex, leaving at most one such spoke there.
3. In the small remaining game keep the free internal edges, the possible untouched row, and the unpaired spokes from rows already containing blue. This gives at most nine edges.

The pairs in step 2 are reserved for Alice to answer Bob. Each pair contributes zero to all exterior scores. Any all-red row only helps Alice. The number of free exterior edges at commitment is $3m+3-(2s-1)$, which is odd. The reduced game still has odd size and Alice starts it. Whenever Bob plays a reserved edge she takes its mate, leaving the same reduced turn to Bob. After Alice ends the reduced game, Bob again opens any remaining pairs. This justifies the cancellation even if Bob alternates between the boards.

## Finite check

Run `python3 -B variable.py` with assertions enabled. [The checker](variable.py) tries the sign choices in step 1 and verifies for each opening that some choice wins the reduced game for Alice. In that game it requires one winning move on Alice's turn and checks every reply on Bob's. A completed all-red row wins immediately. Otherwise the terminal test is $H\ge3$ and $H+L>0$, since the exterior scores are odd. The symbols `PLAIN` and `ROW` distinguish a lone spoke in a row already containing blue from one in the last untouched row.

| $(s,\ell)$ | Blue choices counted before symmetry reduction |
| --- | ---: |
| $(1,0)$ | 1 |
| $(1,1)$ | 1 |
| $(2,0)$ | 13 |
| $(2,1)$ | 10 |
| $(3,0)$ | 105 |

The reduced games on $1,3,5,7,9$ edges occur $5,30,25,58,12$ times respectively. This proves the proposition.
