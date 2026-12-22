# Bob wins the maximum-degree game on fourteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778), Bob wins on $K_{14}$. Together with the [earlier strategies](adaptive.md), this gives Bob every order from 4 through 14. The argument below proves the case of fourteen independently of the earlier computations. It is a computer-assisted partial result on [Conjecture 7 of Cambie and Provoost](https://arxiv.org/abs/2505.03497).

Alice and Bob take turns claiming one free edge, Alice first in red, Bob in blue. Alice needs a strictly larger maximum degree when all edges have been claimed. Write $D_i$ for red degree minus blue degree. On a complete board red degree is $(n-1+D_i)/2$ and blue degree is $(n-1-D_i)/2$. Thus Bob wins precisely when

```math
 \max_i D_i \le -\min_i D_i .
```

Call this inequality the comparison. Decreasing any of the scores preserves it. If each part of a partition passes the comparison using the full scores on that part, their union passes it. Two vertices pass exactly when their sum is nonpositive.

## 1. The two vertices can share a target

Consider $P_{10}$ on a fresh $K_{10}$ with Alice first. Add two to $D_0$ before testing the comparison. Put $B_i$ equal to the final blue degree and $a_0=4$, $a_i=3$ otherwise. The modified scores satisfy

```math
 D_i=3+2(a_i-B_i).
```

Our strategy chooses two distinct vertices $i,j$ during play. It guarantees

```math
 B_k\ge a_k\quad(k\notin\{i,j\}),\qquad
 B_i+B_j\ge a_i+a_j+5 .
```

Then $D_i+D_j\le -4$. Both scores are odd, so at least one is at most $-3$. If the maximum is in the pair, its other member suffices for the comparison. Otherwise the maximum is at most three and again Bob wins. This works even if one of the chosen vertices exceeds three.

The earlier [score bound](cap.md) permitted three kinds of strict loss and the [replacement pairing](repair.md) resolved one particular branch. The joint target above works from the start against all red moves. It neither prescribes one minimizing vertex in advance nor requires a separate cap on the two chosen vertices.

**General form.** On $K_m$ allow nonnegative even integer bonuses $c_i$ in the scores. Choose a positive integer $t$ of the same parity as $m-1$. Write $a_i=(m-1+c_i-t)/2$. The same implication holds with

```math
 B_k\ge a_k\quad(k\notin\{i,j\}),\qquad
 B_i+B_j\ge a_i+a_j+2t-1 .
```

Indeed $D_k=t+2(a_k-B_k)$, so the two scores sum to at most $2-2t\le0$. If both were greater than $-t$, they would each be at least $2-t$ by parity, a contradiction. Thus the pair covers the maximum wherever it occurs. The contraction in Section 3 works with $2t-1$ in place of five. This is a sufficient condition in all orders. We certify its attainability here for $P_{10}$ with $t=3$.

## 2. Transfer to fourteen vertices

A pair of moves is split by answering Alice's first move in it with its mate. Write the first red edge as $ux$. Take $uv$ in blue with $v$ fresh. Pair $uy$ with $vy$ for each $y$ outside $u,v,x$. The vertices $u,v$ have final signed sum at most $1-2+1=0$, counting the red edge, the blue edge and the still unknown color of $s=vx$. Each $y$ has zero adjustment from its split pair.

This leaves a complete graph on twelve vertices including $x$, and the special move $s$. Wait through any paired moves until Alice first plays in this remaining game. Choose names as needed, with distinct letters denoting distinct vertices in each row.

| Alice | Bob | Set aside | Extra pair of moves | Possible mark |
| --- | --- | --- | --- | --- |
| $s$ | $xb$ | $x,b$ | none | none |
| $xb$ | $xc$ | $x,c$ | $s,cb$ | $b$ |
| $bc$ | $xb$ | $x,b$ | $s,xc$ | $c$ |

For each vertex of the remaining ten pair its two edges to the newly set-aside vertices whenever both are still free. These pairs and the indicated extra pair account for all remaining moves outside the ten-vertex core.

In the first row the initial contributions at $x,b$ sum to zero, including $ux$ and $s$. In the second row those at $x,c$ are $1,-1$ before the extra pair, and in the third those at $x,b$ are $0,0$. The extra pair contributes zero to their sum in either case. Hence this second part passes too. Each core vertex has external adjustment zero except the possible mark, which has one red edge and one more edge of either color. The adjustment there is at most two.

The core is untouched and Alice has the first move on it. Use $P_{10}$ with the possible mark as zero, or any mark in the first row. The real scores are coordinatewise at most the modified ones. Moves in different parts can be interleaved since each red opening of an exterior pair has its own reply. If Bob needs to pass when the core is exhausted, use the simulation below. This proves the transfer for any sequence of Alice's moves, including those that cross between the parts.

The same opening with an $m$-vertex core proves that a win in $P_m$ gives a win on $K_{m+4}$ for every $m\ge2$, where $P_m$ uses the same bonus of two at one vertex. After just the first round, allowing $s$ to be red instead gives the transfer from $P_m$ to $K_{m+2}$. These are the [previous transfer rules](adaptive.md). They do not give a new marked win from an ordinary win.

## 3. Operations used in the certificate

The certificate works on the ten-vertex game. A residual board has a simple graph of ordinary moves and possibly **singles**, moves contributing at just one currently tracked vertex. A red move deletes the move. A blue move also subtracts one from the remaining demand $b_i$ at each tracked endpoint. Demands start at $a_i$.

**Interleaving.** Strategies on disjoint lists of moves can be combined when their guaranteed blue incidences suffice together. Bob replies in the list Alice used. If a simulated strategy passes on an ignored move or at the end of a list, Bob takes any spare real edge, leaving it free in the simulation. If a simulated reply is already blue, he again takes a spare when one exists. At each stage the simulated free moves consist of every free real move and possibly some real blue moves. This invariant applies separately at each level of simulation, using that level’s move names. Every real red move is available in the simulation. If the real game ends first, finish the simulation hypothetically. Every simulated blue edge is blue in real play, and any extra real blue edges only help. Thus it suffices to prove lower bounds in the simulation.

**Reservations.** Two singles at the same vertex can be reserved as one split pair, reducing that demand by one. A vertex no longer needed as a target can be removed once its remaining demand has been covered. A graph edge to a surviving vertex then becomes a single at the survivor. An incidence ignored at a removed vertex can only improve its guarantee.

**Dominance.** When Alice has a choice of a single at $i$ and a free edge $ij$, it suffices to cover the edge. For a real red single simulate the red edge and exchange those two move names thereafter. A simulated blue single becomes an actual blue edge at both vertices. No other simulated blue move changes. All guaranteed blue incidences are preserved or increased. This applies before as well as after the choice of the target pair, since every successful final set of inequalities is monotone in blue incidences. The same argument identifies indistinguishable singles at a vertex.

**Contraction.** On choosing $i,j$, replace their two demands by one at $i$ equal to $b_i+b_j+5$. Ignore any remaining internal edge $ij$, allowing it to be red. A blue edge from either vertex to a third vertex contributes one to the joint demand. If both edges to a third vertex are free, reserve them as a split pair, reducing the joint demand and that third demand by one each. Combine the two lists of singles. The remaining graph is simple again. Any previous blue occurrence of $ij$ has already reduced both demands, exactly as required.

**Fixed demands.** After contraction, use the [deficiency lemma and its proof](deficiency.md). If $f_i$ is the number of free incident moves including singles, set $s_i=f_i-2b_i$. Require $s_i\ge0$. For a subset $T$ of the remaining vertices let $e(T)$ be its internal edge count. Compute the inclusion-minimal set $S$ maximizing

```math
 \delta(T)=e(T)-\sum_{i\in T}s_i.
```

A maximum of zero permits Bob to finish by pairing. A maximum of one permits him to finish when $S$ contains a cycle. When the maximum exceeds one, it suffices to play on $S$, keeping all moves there and turning each crossing edge into a single. The lemma proves these rules for any number of vertices.

## 4. Checking the strategy

Run `sh check_joint.sh` from the repository root with GCC or Clang in C++17 mode and gzip. The [verifier](replay_joint.cpp) starts from the complete marked board. It reads the uncompressed [certificate](certificates/degree/P10.joint.gz) depth first. It uses no search code.

* **Open phase.** All vertices start eligible. On entry exclude from future targets any vertex with $b_i+3>f_i$. This restriction is a choice of strategy. It need not describe every feasible target. Repeatedly remove the lowest-index ineligible vertex whose singles already suffice to cover its ordinary demand by reservations. Then reserve pairs of singles at all surviving vertices until at most one single remains at each. At a new state, byte 255 specifies another round. Otherwise a byte $10i+j$ selects two eligible vertices $0\le j<i<10$. Apply contraction and go to the fixed phase, still with Alice to play.
* **Fixed phase.** Apply the deficiency test above. The verifier may first drop vertices from the subset search when their degree within the current pool is at most their slack. Removing such a vertex from any candidate cannot decrease deficiency, hence no inclusion-minimal maximizer needs it. Scan all subsets of the remaining pool in increasing binary order, retaining the first maximizer. For maximum one reject unless the induced edge count is at least the vertex count, the cycle test for this connected set. For maximum greater than one reduce to $S$, reserve pairs of singles, and play a round at each new state.
* **Rounds.** Enumerate red moves in increasing order of $10i+j$, with $i>j$ for graph edges and $i=j$ for a single at an isolated vertex. For each move read one blue reply byte in the same encoding. Check legality and recurse on the resulting position before the next red move. Missing, illegal and trailing bytes are rejected, as are unresolved states with no red move.
* **Reuse.** Store a state only after all of its children have passed. Reuse requires equality under one relabeling of phase, all demands, all single counts, the entire remaining graph and eligibility where relevant. These are stored in complete strings. The sort weights used to choose the order of vertices do not decide equality. In the fixed phase, only the remaining demands matter as objectives, so no record of the chosen pair is needed.

This proves soundness by induction on the number of remaining moves, putting the fixed phase before the open phase for an equal count. The zero-move change of phase occurs at most once. In particular no correctness of a search heuristic or a search cache is needed.

| Quantity | Verified count |
| --- | ---: |
| Bytes | 54,865,342 |
| Blue replies | 54,448,368 |
| Distinct open states | 416,974 |
| Pair choices | 398,527 |
| Distinct fixed states requiring a round | 2,844,111 |
| Zero-deficiency stops | 6,107,257 |
| Deficiency-one cycle stops | 22,877,578 |

Stopping counts include repetitions. The accepted strategy proves the inequalities of Section 1. Section 2 then proves the theorem.

**Second check.** Run `sh check_joint.sh audit` with GCC or Clang supporting 128-bit integers. The [alternative verifier](audit_joint.cpp) uses incidence vectors and slack margins. It matches edges to slots by augmenting paths. The number of unmatched edges bounds every deficiency from above. Equality requires the endpoints of every unmatched edge to lie inside the maximizing set and every used slot inside it to be matched to an internal edge, with no free slots there. The verifier closes the required endpoints under this implication and checks equality. This gives the smallest maximizing set.

At deficiency one the second verifier uses cycles as a filter and requires explicit replies down to zero deficiency. This checks 1,710,907 different positions at deficiency one and 30,899,073 additional red moves, including 4,808,583 singles. The two checkers share the file conventions and the mathematical reduction.

For an optional fresh search with GCC or Clang, run the following. The [generator](make_joint.cpp) uses an orientation algorithm for the maximizing set, while the verifier inspects subsets directly. Different move orders can produce different proof files.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 make_joint.cpp -o "$work/generate"
c++ -O3 -std=c++17 replay_joint.cpp -o "$work/check"
"$work/generate" "$work/data"
"$work/check" "$work/data"
```

## 5. Supplemental tests

The following two cross-checks are optional. Keep assertions enabled.

```sh
work=$(mktemp -d)
for f in test_transfer test_deficiency
do
    c++ -O3 -std=c++17 "$f.cpp" -o "$work/$f" && "$work/$f"
done
```

* [The transfer test](test_transfer.cpp) checks coverage of every case of the opening. It verifies the edge partition and computes the worst signed adjustment to each part by summing absolute coefficients over the 21 move pairs. This checks 504,504 labeled decompositions, counting the possible choices of names and replies.
* [The deficiency test](test_deficiency.cpp) uses direct minimax on 175,261 small boards. It checks all simple graphs up to isomorphism through five vertices with up to two singles per vertex through order four and one at order five. It takes integer demands from zero through $\lceil f_i/2\rceil$. It compares the outcomes against the reduction, the rule for deficiency one and dominance. These finite tests supplement the proofs in Sections 2 and 3.
