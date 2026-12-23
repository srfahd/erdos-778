# Groups of four declared after the opening round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [crossing lemma](fourblocks.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), with a red edge contributing one at each endpoint and blue contributing minus one.

**Proposition.** Let $n=4r+s$ with $r\ge4$ and $0\le s\le3$. After one red and one blue move Bob declares $r$ disjoint groups of four and guarantees final score sum at most zero on each. Suppose both ends of the red edge are grouped. In particular this is automatic for $s=0$. Alice can force maximum plus minimum at least two.

At an Alice turn a positive group sum could be preserved by playing edges with as many endpoints as possible in that group. Thus the original blue must have met exactly the same groups with the same multiplicities as the first red. While Alice plays only on grouped vertices, each blue reply has the same obligation. If the opening was between groups, finish that crossing first as part of the disjoint initial crossings in the lemma. The first move of the local strategy can be carried to the given red edge by relabelling within both groups, since both start at zero. This covers that case outright.

Suppose the first round was inside a group $S$. Complete its internal block at once, giving every vertex at least one red edge and thus score at least minus one. Alice can take the edge opposite her opening if it is free. If Bob already took it, play any remaining edge, then an edge at the only vertex still untouched by red. It has two edges left before the intervening blue reply.

## The remaining crossings

In units of two, play the crossings of the other $r-1$ groups as in the lemma, starting with disjoint pairs of groups. At the end their greatest height $H$ is at least two and some group $L$ of height $H$ is good. Keep the internal scores of $S$ separate and count its crossing scores only, also in units of two.

Play first the crossing of $L$ with $S$. Use the same reduced profile for $L$ as in the lemma, either $(-2,0,0,2)$ or $(-1,-1,0,2)$. The crossing scores of $S$ start at zero. Require all four of these scores to finish in $[-1,2]$. In $L$ let $A$ be the new score of the original last vertex of the reduced profile, and $d',c'$ the two smallest new scores. Require
```math
      A\ge2,\qquad d'+A\ge0,\qquad
      d'+A\ge1\quad\text{or}\quad c'+A\ge2,
```
where the disjunction is the third requirement. Both tests succeed as verified below. By the margin argument of the crossing lemma, $L$ remains good at its new height $H'\ge H$. Indeed its provisional height is $H+A-2$, and if the actual maximum is even larger the group is automatically good.

For every further crossing with $S$, the current sorted crossing scores of $S$ belong to
```math
 (0,0,0,0),\quad (-1,0,0,1),\quad (-1,-1,0,2),\quad (-1,-1,1,1).
```
These are all integral profiles in $[-1,2]$ of sum zero. Use the fixed lower profile $(-2,-1,0,0)$ for the other group. Require $S$ to stay within the bounds and the lower profile to finish with minimum at least minus two. These four tests also succeed.

In fact the other group's scores before meeting $S$ are at least $(-H,1-H,2-H,2-H)$ coordinate by coordinate. For the third inequality, three scores at most $1-H$ and a maximum at most $H$ would have negative total. Thus the real minimum after the crossing is at least $-H$. The maximum is at most $H+2$ since no score changes by more than two in the crossing.

## Internal moves and extras

Return to ordinary signed scores. In $L$ use the good-group rule of the crossing lemma, giving a maximum at least $2H'+1$ and minimum at least $1-2H'$. In $S$ all scores are at least $-3\ge1-2H'$.

In any remaining group the four scores are even and lie between $-2H$ and $2H+4$. To reach minimum $1-2H$ it suffices to give two red edges to vertices at $-2H$ and one to those at $2-2H$. There are at most three vertices with positive demands, since the total is zero. If two need two each there cannot be a third vertex with positive demand, since
```math
     -4H+(2-2H)+(2H+4)=6-4H<0.
```
Hence the demands are bounded up to relabelling by $(2,2,0,0)$ or $(2,1,1,0)$. Alice opens on the first two vertices. In the first case she can then take one edge from each of their two disjoint remaining pairs. In the second, she takes the edge from the first to the third vertex if available. If Bob took it, she takes the last edge of the first vertex, then one of the third vertex's two remaining edges after one intervening blue. This gives minimum at least $1-2H\ge1-2H'$ throughout these groups.

The [rules for the extras](fourblocks.md#the-extras) now apply with $H'$ in place of $H$. For one extra the replies are still forced into the current group since each other edge touching it has been played, except for its links to the extra. This yields the stated strict comparison.

## Verification

Run the [six local tests](latefour.cpp) with

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra latefour.cpp -o "$work/check"
"$work/check"
```

The program prints `verified 6 18862077`. It uses the alternating search and complete ternary keys of the crossing lemma, with the six profiles and terminal checks above.
