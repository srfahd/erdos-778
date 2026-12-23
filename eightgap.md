# A separation of two may fail for groups of eight

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game and group convention](rectangles.md). Each pair of groups of eight has a crossing block of 64 edges. Alice and Bob alternate claiming edges, red first. Suppose Bob has to guarantee a nonpositive final sum on each group. When all group sums are zero, any reply must be in the block chosen by Alice, since otherwise Alice could preserve a newly positive group sum.

**Proposition.** For every $h\ge6$ there are positions on $h$ groups of eight in which all crossing blocks have been split equally and the internal blocks are untouched. The greatest score is $H=2(h-1)$, the least is $-H$, and the second lowest score in each group is $2-H$. Yet Bob can force a nonpositive sum of the greatest and least final scores while obeying the group rule.

This is an obstruction to replacing the first profile $(0,4,4)$ in [the conditional finish](eightfinish.md) by $(0,2,2)$. It does not show that Bob can force these positions during the crossings.

## Positions

Give every group four high and four low labels, numbered 0 to 3 separately in each class. In each crossing initially mark the following edges red.

* All high to high edges.
* In each direction the high to low edges of equal index.
* The low to low edges joining row $i$ to columns $i$ and $i+1$ modulo four, with either side chosen as rows.

All other edges are blue. Thus each high label has red degree five and each low label has red degree three in this block.

Direct a cycle through the groups. In each crossing on the cycle, for $i=1,2,3$ transfer the red edge from high $i$ at the tail to high $i+1$ at the head to the edge from low $i$ at the tail to the same head vertex, with indices modulo four. The newly red edges were blue. Degrees on the head side stay unchanged. The tail loses one red incidence at each of its three indicated highs and gains one at each corresponding low. All blocks still have 32 red edges, so can be played in alternating order within each block. This gives in every group the scores
```math
    -H,\ 2-H,\ 2-H,\ 2-H,\ H,\ H-2,\ H-2,\ H-2.
```
Only the internal blocks remain. They each have 28 edges. It suffices to show that Bob as second player can win the individual comparison in each such block separately. He answers in the same internal block even if Alice interleaves them. Each group sum stays zero after each round, and the minimum in the group of the final maximum suffices for the comparison.

## The internal game

Since $H\ge10$, the lowest score stays among the four lows and the highest among the four highs. Index the lows by 0 to 3 and the highs by 4 to 7, and initialize
```math
    r=(4,3,3,3,4,5,5,5).
```
Reduce $r_i$ by one for each internal red incidence, without truncation. At completion a low scores $1-H-2r_i$ and a high scores $H+1-2r_i$. Thus Alice needs
```math
  \max_{j\text{ high}}(-r_j)\ge \max_{i\text{ low}} r_i.
```
Equivalently, she needs some integer $t$ with all lows satisfying $r_i\le t$ and at least one high satisfying $r_j\le-t$. This integer may depend on the complete play.

Run the [checker](eightgap.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra eightgap.cpp -o "$work/check"
"$work/check"
```

It prints `Bob 14461790 4778534`. The two counts give recursive calls and cache misses after shortcuts. A red turn takes the disjunction of continuations, a blue turn the conjunction. Every free edge is included in the move ordering. Each cache key stores the entire free graph and the eight current $r_i+4$ values, permuting labels only within classes. This takes $28+32=60$ bits, with each entry between zero and nine. The free graph determines the turn and the free degrees. Equality of full keys is required.

## Shortcuts

Write $f_i$ for the current free degree and $e=1$ if Alice is next, zero otherwise. The largest possible left side in the comparison above is $\max_{j\text{ high}}(f_j-r_j)$. By always playing at a chosen low $i$ when possible Bob can keep the number of additional red incidences there at most $\lfloor(f_i+e)/2\rfloor$. This suffices when $r_i-\lfloor(f_i+e)/2\rfloor$ strictly exceeds the largest possible left side.

The other shortcuts use disjoint pairs of free edges. A player can secure at least one move in each pair by taking its mate whenever the opponent opens it and moving arbitrarily otherwise. To secure $b_i$ incidences at each designated vertex this way, assign $2b_i$ distinct free edges to each, using an edge at most once overall. Hall's condition is checked on every subset of the four vertices of one class together with a selected fifth vertex in the other class. Replace negative demands by zero.

* For Alice, try a threshold $t$. Ask for $r_i-t$ further red incidences at every low and $r_j+t$ at one chosen high.
* For Bob, try a threshold $t$. Ask for $f_j-r_j-t+1$ further blue incidences at every high and $f_i-r_i+t$ at one chosen low. This forces the final left side at most $t-1$ and the final right side at least $t$.

Each successful shortcut uses a single simultaneous assignment. Failure to find one simply leaves the alternating search to decide.
