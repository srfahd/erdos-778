# A limit on independent transfers by four vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), a strict first-player victory on a smaller clique can sometimes be used by Bob [on a larger board](degree.md). Here is an obstruction at a gap of four. It concerns a different plan from the [four-vertex reduction](adaptive.md#2-two-and-four-extra-vertices) using a win as **second** player on a marked clique.

Assume that Alice wins the ordinary game on $K_m$ and that $m\ge6$. On $K_{m+4}$ consider the following plan.

* At some Bob turn choose a still untouched induced clique of order $m$. Call the other four vertices the exterior vertices. The **exterior edges** consist of all edges outside the clique and all edges crossing to it.
* In a separate continuation on the free exterior edges with Alice playing first, guarantee a nonpositive final signed sum on the four exterior vertices together. The signed score is red degree minus blue degree. Count every incident edge, including the opening. This requirement holds in particular if Bob guarantees a nonpositive sum on each of two exterior pairs.
* For every exterior outcome of this strategy, require a win for Bob as **first** player on the clique with those exterior contributions included. The comparison on these $m$ vertices is that the maximum plus the minimum signed score is nonpositive.

**Proposition.** Alice can prevent this plan. The obstruction allows Bob's strategy on the clique to depend on the entire outcome of the separate exterior game. It applies also if he specifies coordinatewise upper bounds in advance and wins the clique game with those bounds as initial scores.

Under Alice's matching opening from Section 1 the first two conditions alone force an adversarial possibility. If the chosen clique admits **any** separate strategy meeting the exterior sum requirement, then against **every** exterior strategy Alice can arrange exactly two contributions of $+2$ on the clique and zero on all other clique vertices. This assertion about the opening uses no hypothesis on the winner of the smaller game.

The sum condition is only a restriction on a class of plans. A nonpositive sum on four vertices does not by itself guarantee the comparison there. We do not cover strategies exploiting an additional move on the clique while the exterior game is in progress. This conditional obstruction supplies no order $m\ge6$ where Alice wins.

## 1. The sum condition

Alice makes a matching for her first five edges or until Bob chooses the clique. When $i\le3$ red edges have been chosen, at least four vertices remain untouched by red and at most three blue edges have been taken, so another red edge of the matching is available. After four red edges there are at least two vertices still untouched by red. If there is a free edge between such vertices, take it. Otherwise a blue edge already joins two of them. Every possible choice of the four exterior vertices must use one endpoint of each red edge, so this blue edge would be inside the clique, which is impossible. Five red edges would also require at least five exterior vertices. As the set of occupied edges only increases, if an untouched clique has become impossible it stays impossible.

At the decision point there are $s\le4$ red edges and $s-1$ blue edges, all exterior. Let $\ell$ be the number of red edges between exterior vertices and $k$ the number of blue crossing edges. The matching requires $s+\ell\le4$.

**Claim.** A separate exterior strategy guaranteeing a nonpositive sum on the four exterior vertices exists exactly when $\ell+k\le s-3$.

Give each exterior edge weight equal to its number of exterior endpoints. The current exterior sum is
```math
 (s+\ell)-(2(s-1)-k)=2-s+\ell+k.
```
There are $4m+6-(2s-1)$ free exterior edges, an odd number. Alice can take a free edge of largest weight each time. Every response has at most that weight and her last move gains at least one. Thus $3-s+\ell+k\le0$ is necessary.

Conversely, if Bob always answers with a largest remaining weight, the contribution of the free edges to the final exterior sum is at most two. To see this, group each blue move with the **following** red move, leaving only Alice's first move unpaired. If $\ell+k\le s-3$, the final exterior sum is therefore at most one. That sum is even, since all four final scores have the same parity. This proves the claim.

The two inequalities leave exactly the possibilities
```math
 (s,\ell,k)=(3,0,0),\quad(4,0,0),\quad(4,0,1).
```

## 2. Exactly two bonuses

For a clique vertex call its four edges to the exterior its row. There are three or four **red-only rows**, each starting with one red edge and no blue. The other rows are fresh or contain a single blue edge, possibly accompanied by one red edge.

Alice reserves two pairs of moves in every fresh row. In every other row she reserves one pair of its free edges. This leaves one spare edge in each red-only row and also in the possible blue-only row.

* With three red-only rows, there is no blue-only row. Alice designates one of the three spare edges for her first move and pairs the other two.
* With four red-only rows, pair their four spare edges in two pairs. Designate the spare edge of the blue-only row for Alice's first move if that row exists. Otherwise designate any free edge between exterior vertices. Such an edge exists because at most three of the six have been played.

Pair the remaining unreserved edges arbitrarily. This is possible since the free count was odd. Alice takes the designated edge and answers every blue move with its mate. She gets exactly two red edges in every row outside the red-only rows. Among the red-only rows she gets exactly three red edges on two rows and two on the rest. The two rows with three red edges may depend on the play. Thus she achieves exactly the stated contributions, regardless of Bob's later choices.

## 3. Reversing the opening

Let $x,y$ be the two vertices with adjustment two. Even if Bob opens the clique, Alice wins with these adjustments. She uses her strict first-player strategy on an ordinary $K_m$ with first move $xy$, which she may prescribe by symmetry. Simulate this move by conceding the actual edge $xy$ to Bob. The two bonuses of two and this blue edge give $+1$ at $x,y$, precisely the contribution of the simulated red opening. The other scores are unchanged.

In the remaining simulation Bob moves next, as required. If he spends a turn on the conceded edge, Alice takes a spare edge and leaves it free in the simulation. If a simulated red reply is already red, take another spare edge if possible. Real blue moves outside $xy$ stay legal in the simulation, and any unfinished simulation may be completed hypothetically. Every real signed score is at least the corresponding simulated one. This proves the proposition.

## 4. Finite illustration

Run `python3 -B four.py` to enumerate representative openings for $m=6,7,8,9$. The [script](four.py) fixes the four exterior labels, labels distinct red crossing endpoints in the clique in order, and uses consecutive fresh labels for additional blue endpoints in the clique. The three cases in Section 1 have 60, 20 and 240 patterns respectively at each order. The script checks the exact sum criterion by a separate minimax on the two multiplicities and checks all choices affecting the row totals in Alice's split strategy. The proof does not depend on these checks.
