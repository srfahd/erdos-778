# Letting the first red move determine the splits at eighteen

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two exceptional positions](reply46two.md) in the approach to [Erdős 778(iii)](https://www.erdosproblems.com/778). The last red edge was 89 in case A and 9A in case B. Answer **2B**, with B fresh. Use the same withdrawn pairs 2B, 46, 57, concession 47 and 36 equal-type splits as in [the earlier construction](outside18.md), but **do not yet make either mixed split**. Write $z$ for the sum at 2B. The other withdrawn sums are nonpositive. We aim at $z\le-4$ so that at least one of the two odd scores is at most minus three.

**Proposition.** Of 64 first red moves outside those splits and the concession, this strategy wins after 60 in A and 62 in B. It suffices to win three specified degree games to cover the remaining six moves across both boards. The other moves of the game can interleave arbitrarily. If Alice plays 47 before starting this board, use the [earlier strategy after a concession](first18.md).

## The 64 moves

Label the twelve remaining vertices by $0,\ldots,11$ as in [the first-move test](first18.md). The roles $4,5,6$ represent original $8,9,10$ in A and $9,10,8$ in B. Let $`T=\{0,1,3\}`$. The active moves are the three links from $T$ to the coordinate $z$, and the 61 edges on twelve outside the five holes

* A has 01, 03, 13, 14, 45.
* B has 01, 03, 13, 16, 45.

The starting score at $z$ is minus five. At each clique vertex $i$ it is the number of incident holes minus one if $i$ belongs to $T$, and simply the number of incident holes otherwise. Crucially this description remains true if Alice takes any clique edge and we **add that edge to the holes**. Its original status no longer matters.

## Removing two vertices

Call a vertex ordinary if no hole touches it. In all plans choose $u,v$ outside $T$, take $uv$ in blue and split the two crossings to each common free neighbor. Normally both $u,v$ are ordinary and their final sum is at most minus two. We will also use a plan with one missing crossing. As usual this sum only needs to be nonpositive, since a maximum here is covered by the other member.

**A first red link.** Split the other two links. In total at least one link is blue and $z\le-4$. In the remaining ten vertices the starting score bounds are now their numbers of incident holes. For each vertex, the initial bound plus the remaining free degree is nine. Thus three blue edges on the remaining clique per vertex ensure a final score at most three. We call this the uniform game. It has five holes and 40 free edges.

**A first red clique edge.** There are now six holes. We can meet the same ceiling after removing two ordinary vertices by demanding three blue edges at each of the ten remaining vertices and one at $z$ on the whole remaining board, including links. Indeed at each corner the extra link adds back the incidence subtracted in its initial score. This gives 39 clique edges and three links, with Alice next. Try the following simplifications first.

1. Choose $x$ in $T$, split the other two links and split $xz$ with a free clique edge $xw$ going outside $T$. Together these splits supply one blue at $z$ and one at $x$. Demand two further blue incidences at $x$ and three at the other nine. We may disregard the favorable contributions of blue at all other vertices of these splits.
2. Suppose a vertex $u$ has exactly one incident hole $xu$ where $x$ is in $T$. Use this $u$ and an ordinary $v$ for the withdrawal instead. The sum after blue $uv$ is minus one. The unmatched crossing $xv$ can add at most one. Split $xv$ with $xz$, and split the other two links. This cancels at $x$, whose score equals its number of holes **after** deleting $xu$. All other bounds give the same uniform game with five holes as in the first red link case.

In the uniform game reserve two free clique edges at a vertex $x$ of $T$, both going outside $T$, as a split. This gets one blue incidence at $x$. In either simplification we are left with 38 free clique edges, with demand two at $x$ and three elsewhere. If the seven holes, sending $x$ to 1, match one of the six verified boards in [the first-move test](first18.md), the result follows.

## Count and remaining games

Run `python3 -B mixed18.py`. The [checker](mixed18.py) reconstructs the scores and holes from both original histories, tries the indicated splits and checks equality of the hole lists up to relabeling. It permutes $T$ and the remaining support separately, preserving the exceptional demand. Unused isolated labels of the hole graph may be assigned arbitrarily. All reserved clique edges can be chosen before selecting the ordinary vertices to withdraw. With six holes at most three edges besides the triangle occur, so at least three ordinary vertices remain. Even if both extra edges in a uniform game meet ordinary vertices there is room for the removal.

| Case | First link | First simplification | Second simplification | Remaining first moves |
| --- | ---: | ---: | ---: | --- |
| A | 3 | 43 | 14 | 04, 34, 05, 35 |
| B | 3 | 43 | 16 | 06, 36 |

The exchange of 0 and 3 preserves the board. Thus the remaining sufficient tests are A04, A05 and B06 in the 42-move game with three links. The [driver](mixed18.cpp) uses the [direct recursion](tenof12.md#direct-verification) with room for eleven vertices. The exact key now takes at most 122 bits, or 123 with a stored result bit. A failed search is inconclusive.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 mixed18.cpp -o "$work/mixed"
"$work/mixed" A04
"$work/mixed" A05
"$work/mixed" B06
```
