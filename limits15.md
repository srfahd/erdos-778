# Which thresholds can survive the step to fifteen vertices?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

The [proof for fourteen vertices](joint.md) reduces the game to an untouched core with two added to the red-minus-blue score at a single vertex. At order fifteen the same opening leads to $P_{11}$. In this game Alice and Bob alternate claiming one edge of $K_{11}$, red first. Write $D_i$ for the final score including the bonus. Bob needs $\max_i D_i+\min_i D_i\le0$.

**Update.** The [later proof](fifteen.md) establishes a Bob win on both the marked eleven and the full fifteen. This note records an earlier result and its limitations.

**Result.** In $P_{11}$ Alice can force any winning play by Bob to end at the exact extremes $4,-4$. Among positive even thresholds for the [joint criterion](joint.md#1-the-two-vertices-can-share-a-target), only four could work as a fixed threshold. The attainability of four, the winner of $P_{11}$, and the winner on $K_{15}$ remain undetermined here.

## 1. Attacking the marked vertex

**Claim.** Alice can force at least one modified score of at least four and no modified score below minus four. Thus Bob cannot guarantee the joint target with threshold two, even choosing his pair after play. Indeed all scores above two must belong to the pair and the sum of its scores must be at most minus two. The companion of a score of four or more would have to be at most minus six. At any even threshold $t\ge6$ the pair would need sum at most $2-2t\le-10$, also impossible. The same play rules out all fixed thresholds except four for the simpler simultaneous bounds $\max_i D_i\le t$ and $\min_i D_i\le-t$. Even if Bob chooses $t$ at the end of this play, he needs $t=4$ and both extrema must be attained. This still permits a tie.

**Proof by finite search.** Name the mark zero. Alice plays at zero as long as Bob also does so. While this continues we may name the successive opponents of zero in order of play, starting at one. No other edges have been touched. The aim of at least minus four requires three red incidences at an ordinary vertex and two at the mark. Raising either requirement by four raises the score bound to plus four.

* If the first departure by Bob occurs after red $0j$, the odd integer $j$ has five possibilities and Bob has 45 edges outside the star. In each of these 225 cases Alice takes another edge at zero and ensures six red incidences there and three everywhere else.
* If Bob stays on the star for five rounds, the mark finishes at score two. Relabel the other ten vertices from zero to nine, putting those with a red star edge first. The first five need two further red incidences and the rest need three. Within her next twelve moves Alice selects a vertex and adds four to its demand. She can meet these demands against every continuation.

Compile and run the [search](test_star.cpp) with GCC or Clang using C++17.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 test_star.cpp -o "$work/star"
"$work/star"
```

The main routine checks the two branches. In the second, `search` tries a red move and either selects a target immediately in `ready` or recurses over **all** blue moves, decrementing the remaining depth. The depth is determined by the number of free edges. In both branches a choice of target enters `win` on Bob's turn, with the remaining demands stored in `D`. The [deficiency lemma](deficiency.md) and [reservation and dominance arguments](joint.md#3-operations-used-in-the-certificate) apply with colors reversed. At a positive deficiency exceeding one, after reduction the search checks every free graph edge and every remaining single for Bob and finds a red reply for each. All other filters and move priorities can only remove red strategies or change the search order. In particular the negative slack filter on generated moves can only apply to red replies, since the incoming slacks are checked to be nonnegative before Bob moves. The code uses separate tables for the open and fixed phases. The two tables store the ordered graph and all demands in full, with singleton counts in the fixed phase. A collision of table indices can cause a recomputation. Reuse requires equality of both encoded words. This proves the claim by induction on remaining moves.

At most 55 moves are ever present, and no move duplicates are created in the open phase. Each key uses a leading one and four bits per active vertex in one word, plus at most 55 bits of adjacency in the other. The code checks the field ranges. The last bit in the second word stores the answer. The output must report 225 off-star responses and success for the split star. The call counts can depend on sorting ties.

**Consequence for the actual board.** Use the second row in [the transfer](joint.md#2-transfer-to-fourteen-vertices) with eleven core vertices $0,\ldots,10$. Play $ux/uv$, $x0/xc$ and $c0/vx$, each listing red first. Split the twelve remaining pairs $uy,vy$ evenly between the two centers, and likewise the ten pairs $xy,cy$ with $y$ in the core other than zero. Here the twelve choices include $y=c$. All exterior edges have now been played in 25 rounds. The exterior red degrees at $u,v,x,c$ are respectively $7,6,7,7$. Vertex zero has adjustment two, all other core adjustments are zero, and Alice opens the core.

Alice can now ensure a red maximum of at least nine and a blue maximum of at most nine, since the four exterior scores belong to $[-2,0]$. If Bob wins against this play both maxima must equal nine. This concerns the prescribed opening, with Alice playing the exterior pairs first. It places no requirement on Bob to choose this opening.

## 2. Why perfectly balanced exterior vertices can still fail

A tempting alternative is to keep the certified ten-vertex game and add an odd number $w$ of exterior vertices. Suppose every exterior vertex finishes with score zero and each core vertex gets a crossing adjustment of $+1$ or $-1$. Even under these assumptions the joint guarantee alone does not imply a win.

**Proposition.** Put $w=2q+1$ with $q\ge0$. Require 23 internal red edges in the core and the correct total number of red edges for Alice moving first. For every compatible assignment of the ten signs and every choice of mark there is a full coloring that meets the marked joint guarantee with threshold three and gives Alice a strict win on $K_{10+w}$.

**Proof.** The unmodified core scores sum to two. The full scores sum to two for $q$ even and zero for $q$ odd by the parity of the number of edges. Thus there must be five positive signs for $q$ even and four for $q$ odd. Denote this count by $k$. Give the positive signs the first $k$ labels starting at zero. Choose the internal red edges

```text
05 06 07 08 09 02 34 35 36 37 89 18 28 48 56 57 59 12 14 67 69 24 79
```

The unmodified internal score vector is

```math
 (3,-3,-1,-1,-1,1,1,1,1,1).
```

Use label 4 for the mark if its sign permits, and otherwise label 5 for even $q$ or 3 for odd $q$. The bonus then leaves every score at most three and the scores at 1 and 2 summing to minus four. Removing the bonus and adding the prescribed signs gives a maximum of four and a minimum of minus two. This argument works with any exterior coloring giving the specified adjustments.

For completeness every such pattern can be realized. Use exterior labels $0,\ldots,2q$ separate from the core labels. Within the exterior color the edges of cyclic distances $1$ through $\lfloor q/2\rfloor$ red. Use the procedures below and color everything else blue.

* For even $q$, join the first five core vertices in red to exterior labels $0,\ldots,q$ and the remaining five to the complementary set. Each exterior vertex has $q$ red neighbors outside the core and five inside.
* For odd $q$, join core vertices 0 through 3 in red to exterior labels $0,\ldots,q$ and core vertices 4 through 7 to the complement. Join core vertex 8 to labels 1 through $q$ and vertex 9 to labels $q+1$ through $2q$. Finally traverse the exterior cycle of step $q$ from zero. Add its first, third and subsequent odd-numbered edges in red, including its last edge. This cycle is Hamiltonian since $\gcd(q,2q+1)=1$, and its edges have a new distance. Exterior zero gains two incidences and every other exterior vertex gains one. Thus exterior zero has $q+1$ red neighbors outside the core and four inside. All others have $q$ outside and five inside.

In both cases every exterior red degree is $q+5$, half the full degree. The crossing adjustments and total red count are exactly as required. This completes the proof.

Run `python3 -B test_odd.py` for [finite checks](test_odd.py). The proposition is about a numerical implication. It does not show that Alice can force the given core coloring against the certified replies.

**Sufficient coordination.** If the two target vertices in the marked game both receive effective adjustments of at most minus one, the extension does work under the same exterior assumptions. Here the effective adjustment is the crossing sign minus two at the mark and the crossing sign elsewhere. The two scores then sum to at most minus six. Both are even, so one is at most minus four. Every other score is at most four. The difficulty is to ensure this coordination when Alice interleaves the exterior moves with the core moves.

## 3. An experiment with variable thresholds

The [exploratory search](explore11.cpp) uses the marked eleven-vertex game. It tries both two and four on each visit. It tests a single witness with score at most $-t$ and a cap of $t$ elsewhere, or the joint target in Section 1. It looks for a strategy committing to such demands within the specified number of full rounds. In particular it restricts the initial search to strategies keeping all current scores at most four after every blue move, applies additional feasibility filters, and concedes any remaining internal target edge to Alice at contraction.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 explore11.cpp -o "$work/search"
"$work/search" 9
```

This run found no strategy. It is an experiment with a restricted search space. No negative mathematical conclusion is drawn from it. Neither this program nor its filters are used in the proofs above.
