# A uniform transfer fails even with arbitrary final comparisons

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), take the [three-vertex transfer](degree.md) in the remaining residue $m\equiv3\pmod4$. Scores are red degree minus blue degree. A row is the three edges from a core vertex to the three exterior vertices. The exterior game consists of the rows and the exterior triangle.

**Proposition.** Let $m\ge7$ and $m\equiv3\pmod4$. Alice can prevent the following plan on $K_{m+3}$.

* Just after some blue move, choose a core of order $m$ with exactly one blue edge played in it and no red edge.
* With Alice first on the remaining exterior edges, obtain an exterior coloring that gives Bob a nonpositive maximum plus minimum on the full board **for every strict Blue win on the core consistent with its first edge**.

A core coloring must have the counts of an alternating game with Blue first. No upper bound on the rows or the exterior scores is imposed here. Bob can use any comparisons between the final scores. The result strengthens the [obstruction with a variable singleton](variable.md) in this residue.

The adverse core coloring can depend on the exterior outcome. We do not assert that Alice can force that coloring against a particular winning strategy on the core. Transfers using additional properties of such a strategy or interaction between the two games remain open.

## 1. The exterior game

Use [the matching opening](variable.md#all-choices-of-the-core). Alice can play four disjoint edges unless Bob commits earlier, and four disjoint reds exclude every possible core. At commitment let $s\le3$ be the number of completed rounds and $\ell$ the number of internal exterior red edges. The matching gives $s+\ell\le3$. There are $s-1$ blue exterior edges, so at most five rows have been touched.

We claim that Alice can achieve both of the following.

1. Each exterior score is at least $-1$.
2. Either some row is all red, or no row is all blue and some exterior score is at least three.

Keep five rows including all those touched. The remaining $m-5$ rows are untouched and can be put in pairs. In each pair of rows match the two spokes at each exterior vertex. Whenever Bob plays a matched edge, Alice takes its mate. On the other edges she plays first in a game on $18-(2s-1)$ free edges, ending with a red move. Thus Bob opens any matched edges left over after this game. The matched edges cancel at every exterior vertex, and if a paired row is all blue its partner is all red. Consequently the two requirements on the five-row game suffice.

To check the claim run `python3 -B universal3.py` with assertions enabled. [The checker](universal3.py) numbers exterior vertices $0,1,2$ and rows $3,\ldots,7$. Red takes $(i,3+i)$ for $0\le i<s-\ell$, and also $12$ if $\ell=1$. The blue choices can use all of these rows and two additional rows, since at most two blue exterior edges have been played. The numbers of openings checked for $(s,\ell)=(1,0),(1,1),(2,0),(2,1),(3,0)$ are respectively $1,1,13,10,105$.

The recursion records the exterior scores, the free internal edges, the red and blue masks of each row and the player to move. Row order is irrelevant to the two requirements. It seeks one successful red choice and requires success against every blue choice, evaluating the conditions only at completion. The run visits 159,426 distinct positions.

## 2. Two possible core outcomes

Write $m=2k+1$, so $k\ge3$ is odd. For any prescribed first blue edge the following signed core scores are possible, with the indicated vertices specified in advance.

* At $h$ the score is $-2$, and elsewhere it is zero.
* At $h$ the score is $-4$, at $l\ne h$ it is $2$, and elsewhere it is zero.

In either case the score sum is $-2$, giving Blue exactly one extra edge, and the maximum plus minimum is $-2$. To construct the blue graph start with the complete bipartite graph on parts $A,B$ of sizes $k,k+1$, with $h\in A$. Vertices of degree $k$ have score zero.

For the first profile delete a matching covering $`A\setminus\{h\}`$ and join the $k-1$ affected vertices of $B$ by a perfect matching. Only $h$ has degree $k+1$.

For the second profile put $l\in B$. Add an edge $ha$ within $A$. Delete $al$ and one other crossing at $a$, then one crossing at each vertex of $`A\setminus\{h,a\}`$, using distinct endpoints in $B$ for all $k$ deletions. Match the $k-1$ affected vertices of $B$ other than $l$ among themselves. Now $h$ has degree $k+2$ and $l$ degree $k-1$.

In the second construction $hl$ is present, both special vertices have ordinary blue neighbors, and there is a blue edge between ordinary vertices. In the first construction both edge types occur as well. Relabel ordinary vertices to include the prescribed first edge. The colors of the remaining edges can be played in alternating order.

## 3. Combining the scores

The sum of the row scores is at least $-1$. Indeed the exterior edges have two more reds than blues, one extra red before commitment and one after. The triangle accounts for at most three of that excess. Consequently, besides any specified row there is another positive row. Otherwise the sum is at most $3-(m-1)<-1$.

If a row at $l$ is all red, put the second profile on the core with $h$ at a different positive row. The full score at $l$ is five. The score at $h$ is at least minus three, and so is every other score.

Otherwise no row is all blue. Put the first profile on the core with $h$ at a positive row. Every full score is at least minus one and some exterior score is at least three.

Both colorings give Alice a strictly positive comparison. This proves the proposition.
