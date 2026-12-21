# Nested blue stars in the one-against-two clique game

Fahd AfwAllah · 21 December 2026 · [AI disclosure](README.md)

**Theorem.** In the second game of [Erdős problem 778](https://www.erdosproblems.com/778), Bob wins for every $n\ge136$.

Alice starts and takes one free edge of $K_n$ in red. Bob then takes two free edges in blue. Play continues in this order until all edges have been colored, taking only those available on the last turn. Bob needs a strictly larger final clique.

[Didin and Pimenov](https://zenodo.org/records/21813052) proved that Bob wins for sufficiently large $n$ by controlling the blue density in every sufficiently large subset while preventing a large red clique. The argument here gives an explicit small threshold by growing blue stars on successively smaller boards. We use the biased potential method for defense, as in [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and Didin and Pimenov. The new accounting concerns the turns spent entirely on attack.

## 1. Two kinds of rounds

Choose a target $k$. All vertices start active. Bob can retire vertices, never activating them again.

* If Alice plays within the active set, call her edge an **attack-round red edge**. Bob uses his turn to build a blue clique.
* Otherwise call it a **defense-round red edge**. Bob takes two greedy defensive edges by Section 5. The attack pauses.

For the attack we can simulate play with only attack rounds. Extra blue edges may be regarded as free. If a prescribed edge is already blue, Bob uses that choice on any free edge. A real red move inside the active set is legal in the simulation. No defense-round red edge can ever interfere with a future attack move since the active set only shrinks.

If the board fills before the simulated attack ends, complete the simulation with hypothetical legal moves. Every simulated free edge on the active set is then blue in reality. In particular any further simulated blue edges are already Bob's. If the board fills during a turn, process all actual red moves in the simulation or defense as appropriate.

## 2. One star

At the start of a stage the $s$ active vertices carry a red matching of size $m$ and no simulated blue edges. There are $e$ blue choices left from the previous turn, where $0\le e\le2$. At the very beginning $e=m=0$. Define

```math
 T=2s-m+e.
```

For the star step we only need $T\ge21$. Pick an unmatched center if possible and put $x=0$. Otherwise put $x=1$, choose any center and retire its mate. There are $a=s-1-x$ candidates. To select a candidate is to color its edge to the center blue. Begin with the $e$ carried choices.

Always select unmatched candidates first, referring to the red matching on the remaining candidates. In the case $x=1,e=2$, select both ends of a matched pair first.

While there are unselected candidates process each attack round as follows.

1. If Alice's edge touches an unselected candidate, retire one such endpoint. Count these moves by $r$ and count those retiring a previously matched candidate by $z$.
2. Otherwise the edge joins two selected candidates, since all their edges to the center are blue. If at least one endpoint was previously matched, retire such an endpoint. Count these moves in this second case by $p$, and the retirements among them by $d$.
3. Bob selects two remaining unselected candidates, or all if fewer remain.

These rules preserve the matching on the surviving candidates. No surviving candidate has a red edge to the center. When no unselected candidate remains, retire the center and carry the $e'$ unused choices to the next stage. Every blue clique constructed subsequently extends by this center. The new parameters satisfy

```math
 s'=a-r-d,\qquad m'=m-x-z+p-2d,\qquad 3r+2p=a+e'-e.
```

Indeed an edge in the second case either adds one matching edge or causes the loss of one existing edge. Exactly $a-r$ candidates have been selected, including any subsequently retired.

Let $L=s-1-2m+x$ be the initial number of unmatched candidates. At most one new unmatched candidate appears on an Alice move. Thus the number of unselected unmatched candidates, measured just before each attack-round Alice move, never increases and stays zero once it reaches zero. On each of the $r-z$ moves retiring an unmatched candidate, it drops by three or reaches zero. Consequently

```math
 r-z\le\left\lceil\frac{L-e}{3}\right\rceil.
```

This remains true for $L<e$, since then the ceiling is zero. We claim

```math
 T'\ge(2T-5)/3. \tag{1}
```

In fact substitution gives

```math
 6T'-4T+10=L+2-4x-e+3e'-3(r-z)+3z.
```

For $x=0$ the ceiling bound suffices. For $x=1$ we have $L=0$ and $r=z\ge1$. The first attack-round red edge must touch an unselected candidate, even with two carried choices because we selected a matched pair. The displayed expression is now $-2-e+3e'+3r$, nonnegative except possibly for $e=2,e'=0,r=1$. That case contradicts $3r+2p=a+e'-e$ since $a=s-2$ is even.

## 3. Finishing the attack

We give a short four-turn win for Bob from two local positions in which Bob has two choices now. The labels in this section are local.

* On six vertices with just $01$ missing, take $23,45$. By symmetry Alice now takes $24$ or $02$. Against $24$ take $03,35$. Against $02$ take $12,13$, giving a blue triangle on $1,2,3$ and the blue edge $45$ with all cross edges free. After Alice's next turn label the triangle $x,y,z$ and exchange 4 and 5 if needed so that any red cross edge is $x4$. Take $y5,z5$. The two ways to finish, $x5$ and the pair $y4,z4$, are disjoint.
* On seven vertices with $01,23,45$ missing, take $06,16$. Alice must hit one of $2,3,4,5$, say 2 by symmetry. Take $36,46$.

For the cases still to finish, Bob now has a blue base $uv$ and two pairs $A$ and $B$ as in the table.

| Board | Base | $A$ in order $a,a'$ | $B$ |
| --- | --- | --- | --- |
| Six after $24$ | 35 | 0, 1 | 2, 4 |
| Seven | 36 | 4, 5 | 0, 1 |

All edges between $A$ and $B$ are free. To be joined in blue to both base vertices, $a$ lacks one edge, $a'$ lacks two, and each member of $B$ lacks one. All these missing connections are free.

If Alice takes one of the base connections of $A$, finish the connections of its other member. Each member of $B$ now gives a separate two-edge completion. Otherwise choose a member $j$ of $B$ whose base connections and edges to $A$ are untouched. Complete its base connections and take $ja'$. Now each member of $A$ gives a separate two-edge completion. In both cases Bob finishes on his next turn. Passing or playing elsewhere does not help Alice. In the first responses above an irrelevant move can also be treated as a fictitious red edge, with the simulation ignoring any future move on it.

We can apply these positions whenever $T\ge13$. Discard surplus carried choices on arbitrary edges if needed, ignoring them in the simulation. We may retire surplus vertices before applying a local strategy.

* For $s=6$, either $m=1,e=2$, or $m=0$ and Bob may simply wait for one attack-round red edge, spending any carried choices first.
* For $s=7,m=3$ we have $e=2$. For $s=7,m\le2$, let Alice play one more edge. If there is a vertex of red degree two, retire it, leaving at most one red edge on six vertices. Otherwise the red edges form a matching.
* For $s\ge8$, keep eight vertices and let Alice play once. A vertex of red degree two can then be retired to leave a matching on seven. If the red edges still form a matching, remove an endpoint of a matching edge, or any vertex when there are no red edges.

A smaller matching can always be extended by fictitious missing edges. The local strategy still succeeds, treating any move on such an edge as a pass. Values $s\le5$ are impossible since $T\ge13$.

Define

```math
 b_4=12,\qquad b_{j+1}=\left\lfloor(3b_j+5)/2\right\rfloor.
```

By (1) and the terminal cases, $T>b_j$ guarantees a blue $K_j$. In particular the attack works if $2n>b_k$.

## 4. Ordering the red edges spent on attack rounds

At each retirement the vertex has at most two attack-round red edges to vertices still active. In a star this follows from the matching rule, including the edge just played. It also holds at any preliminary deletion in Section 3.

As soon as Bob finishes the attack, retire all remaining vertices one at a time. Their attack-round red graph consists of a matching plus at most three more edges, since the four-turn finish begins with Bob. Any subset of $t\ge4$ vertices spans at most $\lfloor t/2\rfloor+3<3t/2$ edges. A three-set spans at most three edges. Hence there is a vertex of degree at most two. Repeatedly retire one such vertex, using the same rule trivially for one or two vertices. This gives an order with at most two forward attack-round red edges per vertex. Only real red edges are counted.

In particular any $j\ge2$ vertices span at most $2j-3$ of these edges. This counts at most two edges per vertex except for the last two, which contribute at most one between them.

## 5. Defense

A $k$-set $A$ is live if it contains no blue edge. Give a live set weight $3^q$, where $q$ counts its defense-round red edges. Other sets have weight zero. When the first vertex of $A$ retires, multiply its weight permanently by $3^{d_A}$, where $d_A\le2$ counts the attack-round red edges from that vertex to the rest of $A$. At that moment $q=0$, since all members of $A$ have been active up to this point. No later attack-round red edge can meet the retired vertex.

Let $P$ denote the sum of weights, and let the load of a free edge be the sum of weights containing that edge. Write $M$ for the maximum load, zero if no edge is free. We track $P+2M$.

On each defensive turn Bob takes two free edges of greatest load successively, recomputing after each choice. Alice's preceding move has added at most twice the old $M$ to $P$. Since a blue edge only decreases loads, each of Bob's choices removes at least the new maximum measured at the end of his turn. Hence $P+2M$ does not increase over the round. This holds also on a short final round since then the new maximum is zero. Attack rounds cannot increase it except through retirement multipliers.

At a retirement with $u$ vertices still active afterwards, the increase in $P$ is at most

```math
 4\binom{u-1}{k-2}+4\binom{u-2}{k-3}.
```

Indeed expand $3^{d_A}=(1+2)^{d_A}$ over the at most two forward neighbors. Each single neighbor contributes twice the number of sets containing it and the retiring vertex. The pair contributes four times the number containing all three. Impossible choices count as zero.

For a fixed free edge the analogous increase in load is at most $8\binom{u-2}{k-3}$. In each single-neighbor term the free edge differs from the red edge, so at least three vertices are prescribed. The pair term already prescribes three. This also bounds the increase in $M$. Summing over retirements and adding the initial $P+2M$ gives

```math
 P\le P+2M\le F(n,k)=
 \binom nk+4\binom{n-1}{k-1}+22\binom{n-2}{k-2}.
 \tag{2}
```

Here the bound applies at the end of each round and after the last retirements. Once the attack is over, all further rounds are defensive. If the board fills earlier, finish the retirement order as above using the simulated attack. Hypothetical moves add no weight themselves.

A final red $K_k$ would have at most $2k-5$ attack-round red edges among its last $k-1$ vertices. Those from its first vertex were paid for by its multiplier. Its weight would therefore be at least

```math
 3^{H_k},\qquad H_k=\binom k2-2k+5.
```

It follows that Bob wins whenever $2n>b_k$ and $F(n,k)<3^{H_k}$.

## 6. Overlap for all sufficiently large orders

The values $b_4,\ldots,b_{12}$ are

```math
 12,\ 20,\ 32,\ 50,\ 77,\ 118,\ 179,\ 271,\ 409.
```

For $n\ge136$ choose $k\ge11$ with $b_k<2n\le b_{k+1}$. Since $b_{j+1}+5\le(3/2)(b_j+5)$, we have $n\le N_k=207(3/2)^{k-11}$. By (2),

```math
 \frac{F(n,k)}{3^{H_k}}
 \le
 \left(1+\frac{4k}{N_k}+\frac{22k(k-1)}{N_k^2}\right)
 \frac{N_k^k}{k!\,3^{H_k}}.
```

At $k=11$ this is less than $0.704$. The parenthesis decreases with $k$. The remaining factor has successive ratio

```math
 \frac{N_k(3/2)^{k+1}}{(k+1)3^{k-2}},
```

which is below $0.114$ at 11 and decreases by a factor $3(k+1)/(4(k+2))$ at each step. This proves the theorem.

The same argument also gives wins in the finite intervals $60\le n\le68$ with $k=9$ and $90\le n\le122$ with $k=10$. The [arithmetic check](stars.py) reproduces these endpoints and the two numerical comparisons above. The proof does not depend on a search for winning strategies.
