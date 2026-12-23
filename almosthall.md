# Meeting incidence demands one short of Hall's condition

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

This is a local game used in [the residual classification](twoactive.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Take a finite simple graph on demanded vertices, also allowing arbitrarily many single moves at each vertex. A single counts as an incidence at just its vertex. Let $b_i$ be a positive integer demand there and $l_i$ its number of available incidences. Use
```math
 t_i=l_i-2b_i,\qquad d(X)=e(X)-\sum_{i\in X}t_i
       =2\sum_{i\in X}b_i-I(X)
```
where $e(X)$ counts edges inside $X$ and $I(X)$ counts moves meeting $X$. Alice wants to take at least $b_i$ incidences at each vertex. Bob starts, taking one move, and they alternate.

**Lemma.** Suppose every $t_i\ge0$, with at most one zero, and $\max_X d(X)=1$. Alice can meet every demand with at most $\sum_i b_i-1$ of her moves.

We can play this as a separate task, answering Bob when he plays in it. A useful move is one that meets a still unsatisfied demand. We count usefulness within each assigned board. The strategy makes at least one move meeting two demands still unsatisfied on that board. Whenever $d\le0$ on all sets, [Hall's argument](hallactive.md) assigns $2b_i$ distinct moves at each vertex without overlap. Pair those assigned at each vertex. Alice answers any opening of an untouched pair with its mate. On a free turn she opens a pair at a still unsatisfied vertex. Pairs for a vertex already satisfied may be discarded, so each move is useful. The same rule applies if Alice moves first on this paired board.

## A minimal set

Choose a smallest nonempty set $M$ with $d(M)=1$. Every proper subset has deficiency at most zero. Give the first board all moves meeting $M$, treating crossings as singles at their ends in $M$. Give the second board the remaining moves and demands outside $M$. For $X$ outside $M$ its deficiency on the second board is
```math
 d(X\cup M)-d(M)\le0.
```
The second board therefore uses only the pairing rule. A crossing claimed on the first board may also help outside. Ignore that benefit when counting moves separately on the two boards.

Write $\deg_M(i)$ for the internal degree. Removing $i$ gives
```math
 \deg_M(i)\ge t_i+1.
```
In particular there are at least two vertices. We prove the claim for this first board by induction on its number of vertices. Call a subset tight if its deficiency is zero.

## The first reply on the minimal board

If Alice gets to initiate this board, take any internal edge. Reducing both demands by one and deleting the move decreases the deficiency by three on sets containing both endpoints, by one on sets containing just one, and by zero otherwise. The remaining demands admit a pairing. As always, vertices reaching demand zero are dropped, converting their remaining crossings to singles.

Now let Bob start with $h$. This increases deficiencies by one on sets meeting $h$. Alice wants to take an internal edge meeting every proper tight set that meets $h$. That suffices, since the deficiency of $M$ after the blue move is two and an internal red edge decreases it by three. If $h$ is a single at $x$, take an internal edge incident to $x$.

Let $h=xy$. Consider proper tight sets containing $x$ and missing $y$, and the analogous family with $x,y$ interchanged. If one family is empty, say the first, take any other internal edge at $y$. Such an edge exists. Otherwise $\deg_M(y)=1$ and $t_y=0$, so $M$ minus $y$ is tight and belongs to the first family.

Assume both families are nonempty. Each has a smallest member by intersection, denoted $X$ and $Y$ respectively. Indeed, the union of two sets in one family is proper, and
```math
 d(A\cap B)+d(A\cup B)=d(A)+d(B)+e(A\setminus B,B\setminus A).
```
Here the last term counts edges between the two differences. This identity also shows $X\cup Y=M$, $d(X\cap Y)=0$ and $h$ is the only edge between the differences, since $h$ already contributes one.

If $X\cap Y$ is nonempty, take a red edge from this intersection to its complement in $M$. One exists since $M$ is connected, as otherwise its components are all proper sets of nonpositive deficiency. It meets both $X$ and $Y$. To see why it meets every proper tight set $Z$ containing both $x,y$, suppose $Z$ misses a vertex of $X\cap Y$. Then $Z\cap X$ contains $x$ and misses $y$ but is strictly smaller than $X$. It has negative deficiency by minimality of $X$. The identity forces $Z\cup X=M$. Likewise $Z\cup Y=M$. Thus $Z$ contains the entire complement of the intersection, as needed.

## When the two tight sets are disjoint

Now $h$ was a bridge between $X$ and $Y$, and no move still available meets both. Name the parts so that any original zero of $t$ is in $X$. Alice takes any remaining move incident to $x$ in $X$, including a single if necessary. There is such a move since $l_x\ge2b_x\ge2$. The only sets inside $X$ that could have become deficient contain $x$. This reply repairs them, so the remaining demands in $X$ have a pairing.

On $Y$ the only change in the initial parameters is that $t_y$ has decreased by one. All are now nonnegative with at most one zero. The deficiency of $Y$ is one, with no subset having higher deficiency. The induction hypothesis on this smaller board provides the saving of at least one move.

## Timing

At each stage there is at most one minimal board still to be started for a saving, plus boards with pair assignments. If Bob plays on the minimal board, make the prescribed reply there. A split into parts leaves only pair assignments and possibly a new, smaller instance of the same task. Answer an opening of a live assigned pair by its mate. On any other turn, either initiate the minimal board with an internal edge or open an assigned pair at a still unsatisfied vertex. Ignore contributions between tasks when counting. This rule allows play on moves irrelevant to the demands by Bob and never needs such a move by Alice before completing the designated tasks. It counts at least one double saving of incidences as one move, proving the bound.

## Small independent check

The [minimax check](hall_mini.py) enumerates all simple graphs on one through four labeled vertices with at most one single per vertex and every positive integer demand vector satisfying the hypotheses. For each such board it checks both starting orders. It tries every legal opposing move and searches for a reply meeting all demands in the stated budget, without using the minimal-set or pairing argument. This finite check only tests small examples. The proof above covers arbitrary orders and single multiplicities.

Run with assertions enabled.
```sh
python3 hall_mini.py
```
The counts by order are 0, 0, 3 and 82.
