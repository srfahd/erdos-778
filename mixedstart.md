# Reducing the mixed interruption to two successive contacts

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [mixed interruption](minseven.md) at the fifth spoke round in the marked game of [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $a$ has score three, with the last spoke $a6$ free. Before counting the interruption, leaves 0 through 5 have score minus one, leaf 6 has score zero, and leaves 7 through B have score one. The interruption is red 57. Bob moves next.

**Take 01.** Call the next red edge $g$. If necessary exchange the names 0 and 1 so that $g$ misses 0. Choose 2 from the remaining three untouched negatives off $g$. **Take 02.** Write $h$ for the next red edge.

**Bob wins unless $g=1x$ and $h=0y$.** This covers 3,915 of the 4,095 ordered red continuations. More precisely $g$ has 65 choices and $h$ has 63. Of these, the exceptions have 20 choices of $g$ and nine choices of $h$. No loss is asserted in the exceptions.

In either finish charge the last spoke to red, whether already played or still free. Thus the center finishes at most four, and leaf 6 counts as positive. We use [interleaving](adaptive.md#1-a-stronger-game) for split pairs and concessions. At the end all scores are even.

## When both moves avoid 1 and 2

Take 12. Leaves 1 and 2 now have sum minus six. Split their two edges to each common free neighbor. Both edges to 0 are already blue. The ten survivors, apart from the center, have at most three holes from 57, $g,h$. With Alice next get three blue incidences at each by [the four-hole lemma](paths18.md#four-holes), adding arbitrary disjoint holes on untouched vertices to reach four. There are enough untouched vertices since $m$ holes meet at most $2m$ vertices.

Every survivor finishes at most $1+9-2\cdot3=4$. A maximum on the withdrawn pair is covered by its sum, and one member finishes at most minus four.

## When at least one move meets 1 or 2

In the cases claimed here $h$ misses 0. The score of 0 is minus three. Let $W$ be the nine leaves 3 through B. Let $S\subseteq W$ consist of the vertices joined to 1 or 2 by $g$ or $h$. Choose $w\in S$ if possible, otherwise any $w\in W$. Use $w=7$ whenever $7\in S$.

Take **$0w$**, fixing 0 at minus four by splitting its eight remaining edges in pairs. Concede 12 to red if still free. Split the two crossings from 1 and 2 to each vertex of $W$ where both are free. Pair the unmatched crossings among themselves and concede one if their number is odd. This keeps the sum on 1 and 2 nonpositive. Indeed the starting signs and 01, 02 give minus four, and 12 costs two. In the crossings to $W$ at most two edges are already red, and the number of unmatched crossings has the parity of that count. Their total contribution to the pair sum is at most two.

At each $i\in W$ the cost of the incidences to the three leaves set aside is at most
```math
                 1+2\mathbf1_{i\in S}-2\mathbf1_{i=w}.
```
Thus the cost is at most one except possibly at a single vertex of $S$ other than 7, where it is at most three. For a cost of one, the required blue incidences on $W$ for a ceiling of four are two at each negative and three at each positive. A cost of three increases the requirement by one. These counts include the effects of all reds within $W$, since the original degree within $W$ is eight.

Only 57 and at most one further red edge are used inside $W$. If a requirement is increased then both $g,h$ run from $`\{1,2\}`$ to $W$, so only 57 is used. It remains to verify the following tasks with Alice next.

* With 57 and any one further edge unavailable, meet the original requirements. This also covers 57 alone by concession.
* With only 57 unavailable, meet the requirements with one increase at any vertex except 7.

These give a maximum of at most four on $W$. As 0 finishes at minus four and 1 and 2 cover their own maximum, Bob wins.

## Verification

Run the [checker](mixedstart.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 mixedstart.cpp -o "$work/check"
"$work/check"
```

The order of $W$ in this check is $3,4,5,7,6,8,9,\mathrm A,\mathrm B$, so 57 becomes 23. The [direct fixed recursion](replay15.cpp) checks 35 additional holes and eight possible increases. In our run all 43 tasks passed, with 10,602,859 verified replies and 514,688 cache misses.
