# Eight consecutive edges at 6 after 34/56 and 05

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [the triangle game T](triangle.md), play red 34, blue 56 and red 05. Bob moves next. Suppose the next eight moves use the eight remaining edges at 6 in some order. We call these edges spokes. The classification below decides the winner **with unrestricted play after those eight moves**, for all 40,320 orders.

Let $B$ be the four blue spokes. Let $q$ count how many of 67, 68 and 69 belong to $B$.

* If 06 is blue, Bob wins precisely when $q\ge 2$, or when $q=1$ and both 16 and 26 are blue.
* If 06 is red, Bob wins precisely when the blue spokes are 16, 67, 68 and 69.

This gives 17 blue wins among 70 distributions. Since each distribution occurs in $4!^2$ orders, there are 9,792 blue wins and 30,528 red wins. These counts have no probabilistic interpretation.

## Proof of the classification

Only the set of blue spokes matters. Each spoke is played once and the free graph and scores reconstruct the whole position. It is Bob's turn on 31 free edges. Interchange 3 with 4, and permute 7, 8 and 9 independently. These permutations preserve the position before the eight moves. The six blue orbits are below. The last column gives one winning next edge for Bob in the representative. Transport it by the same permutation as the blue set.

| Blue spokes | Orbit size | Blue reply |
| --- | ---: | --- |
| 06, 16, 26, 68 | 3 | 28 |
| 06, 16, 68, 69 | 3 | 89 |
| 06, 26, 68, 69 | 3 | 89 |
| 06, 36, 68, 69 | 6 | 89 |
| 06, 67, 68, 69 | 1 | 89 |
| 16, 67, 68, 69 | 1 | 08 |

In the last row, 07, 08 and 09 are equivalent. The answers need not be unique.

Run `python3 -B spokes8.py` in the repository root with a C++17 compiler and assertions enabled. The [manifest](spokes8.txt) gives the prefix to replay for 15 red and five blue cases. After a red stream name comes the entire prefix up to the last spoke. Each blue stream adds two parameters, the maximum number of extra rounds and the generator budget, before the prefix and a winning blue reply. The [driver](spokes8.py) decompresses [the proof files](certificates/spokes8), checks each red case with `auditRed.cpp` and each blue case with both `replayT.cpp` and `auditT.cpp`. These use the [same verification rules](responses.md#5-reproduction) as in the five-position analysis.

The last red orbit has representative 06, 26, 36, 68. This is [A](responses.md#2-a-and-b) followed by blue 36 and red 46. The driver requires a successful unrestricted red verification with that first red move. For the last blue row the driver runs `switchT.cpp` with `BLUE_ADVICE` and checks the verified reply. Finally it checks disjointness and coverage of the orbits and the stated criterion for every distribution.

## Consequence for changing the early strategy

If Bob insists on playing at 6 while a spoke remains, Alice can win by playing at 6 herself. On each of her four turns she takes the first free edge of

```math
06,\ 67,\ 68,\ 69,\ 16,\ 26,\ 36,\ 46.
```

If her first move is 06 she gets at least one of 67, 68 and 69 on her next turn, denying the exceptional blue set. Otherwise Bob began with 06. Alice takes 67 and at least one of 68 and 69. If Bob takes one of these three spokes he must do so by his third move. In that case Alice already has two of the three before her third move, and Bob has at most one other edge besides 06 and that spoke. Thus Alice can take at least one of 16 and 26 on her third move, excluding the remaining blue win. The driver independently checks all 384 possible sequences of blue choices against this rule.

For instance, the change to 16 in response to 67 avoids the particular line into A but still fails if Bob stays at 6. The theorem leaves open strategies that switch to another vertex before the last spokes are used.
