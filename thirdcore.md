# The first new spoke in case III

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778) with $m\ge7$, $m\equiv3\pmod4$. Suppose Alice wins on $K_m$ and use [case III of the transfer](lightcore.md#opening-and-restriction) on $K_{m+3}$. In the notation there, $vx,py$ are red, $pq$ is blue, and the core has a single blue edge. Alice moves next. A row is the three edges joining a core vertex to $v,p,q$. The ordinary rows are all rows except $x,y$.

**Reduction.** Bob has a winning continuation unless one of the following occurs.

* While the core is unfinished, the first red move on $qy$ or any remaining edge at $v$ other than $vp,vq$ is $vy$. Bob's reply $qy$ leads to the position described below.
* The core fills before any such red move, and all the exceptional conditions in Section 3 hold. In particular Alice must have played $px$ or $qx$ and left at most one ordinary row untouched.

Thus, for example, if the only restrictions until the core fills are that Alice never plays $vy,px,qx$, Bob wins. All ordinary rows can be used, including the last ordinary edge at $v$.

## 1. Before the core fills

Use the strict Blue win with colors reversed on the core. Split $vp,vq$ when played. In every row other than $y$, including $x$, split the two edges to $p,q$. An ordinary row is now either fresh or split, according to whether its two edges at $p,q$ remain free or have been divided. Continue until the core fills or one of the following red moves occurs.

**On $qy$ take $vy$.** The score at $v$ is now zero. Pair all ordinary edges at $v$ with one conceded to Alice. Keep the other splits. The final score at $v$ is at most one, the sum on $p,q$ is zero or less, and each core score rises by at most one from outside.

**On $vz$ for any ordinary $z$ take $vy$.** This works whether $z$ is fresh or split. The score at $v$ is now one. Pair the remaining $m-3$ ordinary edges at $v$ and concede $qy$. Keep the other splits. Again the final score at $v$ is at most one and the sum on $p,q$ is nonpositive. The blue $vy$ ensures even row $y$ has score at most one.

Both rules win without any further restrictions. The strict core victory gives maximum plus minimum at most $-2$ before counting rows and some score at most $-2$. Increasing each core score by at most one preserves the comparison and leaves a score covering $v$. Use [ordinary interleaving](adaptive.md#1-a-stronger-game) for the single concession.

**On $vy$ take $qy$.** This gives $v$ score two and $p,q$ a sum of minus two. Row $y$ is full with contribution one. Row $x$ is either full with contribution one or has only its red edge to $v$ used. The $m-2$ ordinary spokes at $v$ are all free, each in a fresh or split row. The two edges $vp,vq$ are either free or split. This is the entry point for the [last-spoke argument](lastvx.md) with one special row already full and possibly some ordinary rows already split.

## 2. When the core fills first

The core has an odd number of edges and finishes on a blue turn. Alice starts the remaining game. The core scores have even entries, sum $-2$ and maximum plus minimum at most $-2$. If the minimum is at most $-4$, continue all the earlier splits, split $vy,qy$ and pair the ordinary spokes at $v$ with one conceded. This is [the ordinary comparison](lightcore.md#reading-the-core-outcome), covering $v$ even at three.

Otherwise there is one score $-2$ at a vertex $w$, with all others zero. Write $T$ for the current score of $p$. The scores of $v,p,q$ are
```math
 1,\quad T,\quad -1-T.
```

If $`T\notin\{-2,-1,0,1\}`$, one of $p,q$ already scores at most $-3$. Pair all remaining edges incident to $p$ among themselves, and do the same at $q$, including $vp,vq$ if free. Then pair the remaining edges at $v$ among themselves. Concede any leftovers. Since the final scores are odd, a vertex starting at most $-3$ stays at most $-3$ if it rises by at most one. The final sum on $p,q$ is even and at most $-1+2$, hence nonpositive. There are an even number of free crossings at $v$, namely $vy$ and the ordinary spokes. Thus $v$ finishes at most three even allowing both $vp,vq$ red. Every core vertex also scores at most three. This wins.

## 3. Exact small comparisons

For the remaining four values of $T$, the only exceptional endings satisfy **all** of the following.

1. The core minimum is $-2$ at $w=x$, and $px,qx$ have split.
2. There is at most one fresh ordinary row.
3. Either $vp,vq$ are free, or $T<0$.

Let $a$ indicate that $px,qx$ have split and $b$ indicate that $vp,vq$ have split. The parity of the number of split ordinary rows is $h=(T-a-b)\bmod 2$, since each split contributes one or minus one to $T$. Fresh ordinary rows have parity $1-h$ in number.

Retain $h$ split ordinary rows and $1-h$ fresh rows with the following adjustments.

* Include $w$ if ordinary, retaining two of its class instead of zero when necessary.
* If $w=x$ and $a=1$, retain two additional fresh rows whenever at least two fresh rows are available. This is possible even for odd fresh count since then at least three are available.

Remove all remaining ordinary rows in pairs within their classes, splitting the two remaining edges of each column separately. The removed rows have opposite final scores and make no further change to the exterior scores. The reduced game has an odd number of moves. If it finishes with pairs left over, Bob opens a pair and renews on each capture of the outstanding mate.

Run `python3 -B thirdcore.py` with assertions enabled in the repository root. [The test](thirdcore.py) labels $v,p,q,x,y$ by $0,1,2,3,4$. It constructs the remaining edges and scores and uses [the alternating recursion](lightcore.py) on at most thirteen moves. Every red choice needs a successful blue continuation unless already at the terminal comparison. The table counts positions with a fresh cache at each root.

| $a$ | $b$ | Games | Positions | Failures |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 0 | 16 | 34,069 | 0 |
| 0 | 1 | 16 | 9,550 | 0 |
| 1 | 0 | 20 | 88,913 | 4 |
| 1 | 1 | 20 | 20,143 | 2 |

The six failures are exactly the stated exceptions. In these cases Alice can win the remaining exterior game for the specified core outcome. Indeed the only omitted rows are split rows with just their spokes at $v$ free. Alice follows her winning reduced strategy and answers any blue move on an omitted pair by its mate. She ends the reduced game in red, so Bob must open any pairs still left. These pairs give scores one and minus one. The reduced game already has a fixed score minus one at $x$, so the pairs cannot lower its minimum. This last assertion concerns the continuation with those data, without claiming Alice can force that core outcome.
