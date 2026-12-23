# An exact obstruction to the one-unit incidence lemma

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md), allowing single moves. There is a positive integer demand $b_i$ at each vertex, the number of incidences there is $l_i$, and the slack $t_i=l_i-2b_i$ is nonnegative. The maximum of $d(X)=e(X)-\sum_{i\in X}t_i$ is one.

**Theorem.** Let $M$ be the smallest set of deficiency one. With Bob first, Alice can meet every demand if and only if the graph on $M$ contains a cycle. When she can, at most $\sum_i b_i-1$ red moves suffice.

Equivalently, the obstruction is an induced tree on at least two vertices in which each vertex has slack exactly its tree degree minus one. A path with zero slack at both ends and slack one inside is one example. Checking only paths misses branching obstructions.

## The smallest set

The [supermodularity identity](almosthall.md#the-first-reply-on-the-minimal-board) shows that the intersection of two sets of deficiency one has deficiency one. Thus $M$ is well defined. It is connected, since every proper subset has deficiency at most zero. Removing a vertex $i$ gives
```math
 \deg_M(i)\ge t_i+1.
```
If $M$ is a tree, equality holds everywhere by summing, since $\sum_{i\in M} t_i=|M|-2$.

Conversely, an induced tree with the stated slacks has deficiency one. Every proper subset has deficiency at most zero. Indeed each connected component of the subset has at least one tree edge leaving it, so the sum of its slacks is at least its edge count. Thus the tree is precisely $M$.

## Bob against the tree

Bob takes any tree edge. No remaining move meets both pieces. After Alice's response choose a piece she did not touch. There every demand is unchanged, and the slack of each vertex is its new tree degree minus one. Repeat on this smaller tree. When a single vertex is left, it has $2b_i-1$ moves still available and Bob plays next. He can take at least $b_i$ by playing there whenever possible, leaving fewer than $b_i$ for Alice.

## Alice when there is a cycle

Use induction on the size of the smallest set. As in [the one-unit proof](almosthall.md), assign moves meeting $M$ to its own board and treat the rest by pairing. The restriction to that board retains the same slacks on $M$. A red start there can use any internal edge. For a blue start the entire [first reply argument](almosthall.md#the-first-reply-on-the-minimal-board) uses only nonnegative slacks, up to the case of two disjoint tight sets $X,Y$ separated by the blue bridge $xy$.

In this case at least one of the two parts, say $Y$, contains a cycle. On $X$ answer at $x$ with any remaining move, which exists because $l_x\ge2b_x$. Complete the demands there by pairing as in the original proof.

On $Y$ the deficiency after the bridge was taken is one. For each proper subset $Z$ of $Y$, its new deficiency equals the old deficiency of $X\cup Z$ since $X$ was tight and $xy$ was the only crossing. Thus every such deficiency is nonpositive. In particular all slacks on $Y$ are nonnegative by the singleton test, since $Y$ contains a cycle. The smaller board therefore has $Y$ itself as its smallest deficient set. Induction supplies the saving. The [same interleaving rule](almosthall.md#timing) completes all boards within the claimed number of red moves.

## Small independent check

Run `python3 -B tightpath.py` with assertions enabled. The [minimax reader](tightpath.py) enumerates all simple graphs on up to four labeled vertices with zero, one or two single moves at each vertex. It tests every positive demand vector with nonnegative slacks and maximum deficiency one. It verifies the stated budget when the smallest deficient set contains a cycle, and tries the entire game without a restrictive move budget when that set induces a tree.

| Vertices | Cycle | Tree |
| ---: | ---: | ---: |
| 1 | 0 | 0 |
| 2 | 0 | 1 |
| 3 | 6 | 30 |
| 4 | 632 | 1,204 |

This check tests the two alternatives on small boards. The proof has no order bound.
