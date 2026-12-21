# Bob wins the biased clique game through twenty vertices

Fahd AfwAllah · 21 December 2026

AI-assisted research note for review. [Disclosure and verification](README.md)

## 1. Statement

In the second game of [Erdős problem 778](https://www.erdosproblems.com/778), Alice takes one free edge of $K_n$ in red, then Bob takes two free edges in blue. Repeat until all edges are colored, taking only those available in the last turn. Bob wins exactly when his largest blue clique is **strictly** larger than Alice's largest red clique.

**Theorem.** Bob has a winning strategy for $8\le n\le20$.

The [July report](https://erdosproblemaday.com/report/778) covers $4\le n\le7$. The [October report](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed) covers 8 and 9 and reviews the [large-order result of Didin and Pimenov](https://zenodo.org/records/21813052). Thus the range contributed here relative to those reports is 10 through 20. The question for all $n>3$ remains open in this note. See also [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) for clique games and the biased potential criterion, and [Cambie and Provoost](https://arxiv.org/abs/2505.03497) for the game where Bob takes three edges.

We give an opening followed by a greedy defense. The [finite verifier](check.py) uses integers only. It checks positions and extremal weight estimates, without searching a game tree.

## 2. Defense

In round $i$, denote Alice's move by $A_i$ and Bob's reply by $B_i$. Fix $k=4$ or 5. A live $k$-set contains no blue edge. Give it weight $3^r$ if it contains $r$ red edges. Let $P$ be the sum of these weights. The load of a free edge is the sum over live sets containing that edge.

Once Bob has a blue $K_k$, it suffices to have

```math
 P<3^{\binom{k}{2}}
 \tag{1}
```

just after an Alice move. A red $K_k$ by itself would violate (1). From then on Bob repeatedly colors a free edge of maximum current load, recalculating after each edge. Each blue choice removes its load from $P$ and no other available load increases. If another red move follows, its edge has load at most each of the two loads removed in the preceding turn. The red move increases $P$ by twice that edge's load. This preserves (1). A short final turn of Bob can only decrease $P$.

## 3. Opening for 8 through 11

Name the first red edge $02$ and play $01,12$ in blue. After $A_2$ choose $y$ outside $0,1,2$ with no red incident edge and take $0y,1y$. After $A_3$ choose distinct $z,w$ outside $0,1,2,y$ so that $zw$ and all their edges to $0,1,y$ are free. Indeed at least four candidates exist. For each of $A_2,A_3$ discard one candidate endpoint if available. Two survivors suffice.

Take $0z,1z$. If $A_4$ leaves $yz$ available, take it. Otherwise take $0w,1w$ and after $A_5$ take an available one of $yw,zw$. Either way Bob has a blue $K_4$ and one more edge to play that turn.

Let $m,d$ be the largest and second largest loads, counting ties. Take an edge of load $m$. After the next red move the potential is at most $P-m+2d$. We check this expression on eleven vertices. Padding by free vertices is valid because $P-m$ is the minimum remaining potential after a blue edge. Every old edge leaves at least its former remaining potential, and an edge using a new vertex leaves all old contributions. Also the second largest load cannot decrease.

The two possible templates, using two digits for an unordered edge, are

| Turn | Fixed red | Blue |
| --- | --- | --- |
| $B_4$ | 02 | 01, 12, 03, 13, 04, 14, 34 |
| $B_5$ | 02, 35 | 01, 12, 03, 13, 04, 14, 34, 05, 15 |

In the second row name $w$ as 4, its partner in the new edge as 3, and the remaining member of the pair $y,z$ as 5. Exactly three further red edges occur in each row. The function `small` in [check.py](check.py) chooses every triple among the remaining edges, even allowing choices that cannot occur in play. It evaluates $P$ and the loads by listing live four-sets. The maxima of $P-m+2d$ are 707 over 16,215 choices and 683 over 13,244 choices, both below $729=3^6$. Section 2 applies.


## 4. Opening for 11 through 20

Again begin with $02$ red and $01,12$ blue. The anchors are 0 and 1. Bob maintains a set $S$ of vertices outside $0,1,2$ joined to both anchors in blue. Initially $S$ is empty. With $t=|S|$, just after $A_{t+2}$, do the following.

* If the free edges on $S$ include a book of two triangles sharing an edge, take the common edge and any other free edge. Alice's next move can spoil at most one page. Complete a blue triangle on the other page on the next turn, using any spare move arbitrarily. Together with the anchors this gives a blue $K_5$.
* Otherwise add a vertex outside $S$ and $0,1,2$ whose edges to the anchors and $S$ are free. Prefer a vertex outside **both endpoints of $A_2$** whenever possible. Color the two edges to the anchors blue and repeat.

Before the book is chosen there are no blue edges within $S$. Any red edge with both ends in $S$ was played when both endpoints were already in $S$, by the recruitment rule. Thus at most $t-1$ such edges exist for $t\ge1$, coming from $A_4,\ldots,A_{t+2}$.

For $t=4,5,6$, absence of a free book requires at least $2,4,6$ red edges inside $S$, respectively. Indeed every four vertices would need at least two red edges. For five vertices with only three red edges or six vertices with only five, deleting a vertex of red degree at least two contradicts the preceding lower bound. Fewer red edges can only make a free book easier to find. The function `no_book_minimum` also checks this by trying subsets of at most 15 edges. In particular a book is forced by $t=6$. Recruitment is always possible when required. There are $n-3-t$ candidates and at most $t+1$ exclusions from $A_2,\ldots,A_{t+2}$, with each red edge inside $S$ saving one exclusion. For $0\le t\le3$ we have $n-3-t>t+1$, and for $t=4,5$ the savings give strict inequalities as well. Preference for avoiding the endpoints of $A_2$ applies only among eligible choices.

If six vertices are recruited, all four edges $A_4,\ldots,A_7$ must have been internal to the first five recruits. In this case none of those first five recruits is an endpoint of $A_2$. Indeed before each such recruitment there are at least four candidates. Excluding the two endpoints of $A_2$ and at most one vertex due to $A_3$ leaves a choice, since any of the four internal red edges already played cannot exclude a candidate. This is the reason for the preference rule.

Just after $A_{t+4}$ the blue $K_5$ has been built and there are $t+4$ red edges. The number of red edges inside $S$ is at least $\ell_t$, where

```math
 \ell_4=0,\qquad \ell_5=2,\qquad \ell_6=4
```

by the previous failed book test when $t>4$. We now bound $P$ at this time for $k=5$.

## 5. Computing upper bounds by shifting

Define $T(v,k,e,d)$ on $v$ vertices with $e$ red edges and $d$ marked vertices. It is the maximum sum over all $k$-sets of $3^{a+b}$ where $a$ counts internal red edges and $b$ counts marked vertices in that set. Marks represent red edges to one fixed anchor outside the set of $v$ vertices. It is harmless to increase the edge count up to a feasible upper bound.

For $i<j$ move each edge $jx$ to $ix$ if $x\ne i$ and $ix$ is absent, leaving $ij$ alone. Also move a mark from $j$ to $i$ if the latter is unmarked. Sets containing both or neither of $i,j$ retain their weights. Pair each remaining set with the one swapping $i,j$. Their exponents have unchanged sum, and the exponent on the $i$ side becomes at least the previous maximum, since every neighbor and mark contributing on either side now contributes there. Convexity shows the weight sum does not decrease. Each nontrivial shift decreases the sum of all endpoint and mark labels. Repeat until stable.

Using labels $0,\ldots,v-1$, marks then form an initial segment. The edges from $i$ to larger labels occupy the first $a_i$ available positions $i+1,\ldots,i+a_i$. The positive lengths form a strictly decreasing initial segment, since if row $i+1$ is nonempty then row $i$ reaches at least its last endpoint. Thus `maximum` need only enumerate strictly decreasing positive parts summing to $e$, largest at most $v-1$, with the empty shape allowed.

### The case of nine edges

For nine red edges on 18 vertices we also use the size of their support, meaning the vertices incident to a red edge. With support of size exactly six the five-set weight sum without marks is at most 57,972. With support of size at least seven it is at most 52,432.

To check these assertions, `on_support` enumerates every graph with nine edges on six or seven vertices without isolates, retaining only nonincreasing degree order by relabeling. A subset of $j$ support vertices is counted with multiplicity $\binom{18-h}{5-j}$ for support size $h$. This gives 57,972 and 52,432 respectively. Starting from a larger support, each shift loses at most one support vertex. Stop when the size is seven or the graph is stable. In the latter case the first row has length at least six since the support has size $a_0+1$. The same partition enumeration with this restriction gives at most 52,432.


## 6. Potential after the five-clique opening

Pad the position with free vertices to twenty. This only increases $P$. Let $d_0,d_1$ be the red degrees of the anchors, $d=d_0+d_1$, $q=t+4-d$. As $01$ is blue, $q$ counts red edges among the 18 other vertices. We have $d_0\ge1$ because of $02$, and $\ell_t\le q\le9$.

Let $M$ bound the weight of all five-sets among the 18 vertices, ignoring blue for now. Let $u$ bound the number of red edges among those vertices outside $S$. Use the following choices.

* For $q\le8$, set $M=T(18,5,q,0)$ and $u=q-\ell_t$.
* For $q=9$ we must have $t=6,d=1$. The support has at least six vertices. Indeed $A_4,\ldots,A_7$ touch at least four vertices of $S$, and $A_2$ is disjoint from them by Section 4 and avoids the anchors since $d=1$. For support size exactly six set $M=57972,u=1$, since at most two support vertices are outside $S$. For larger support set $M=52432,u=q-\ell_t$.

Of the five-sets avoiding both anchors, at least

```math
 3\binom{16}{3}-2\binom{15}{2}=1470
```

contain an edge of Bob's completed triangle in $S$. Each counted at least once in the weight estimate before imposing blue exclusions. No live set contains both anchors. A live set containing 0 avoids $S$ and 1, while one containing 1 also avoids 2 because $12$ is blue. Thus

```math
 P\le M-1470+T(18-t,4,u,d_0)+T(17-t,4,u,d_1).
 \tag{2}
```

The function `large` evaluates (2) for each $1\le d\le t+4-\ell_t$ and $1\le d_0\le d$. The largest upper bounds for $t=4,5,6$ are respectively 51,114, 57,796 and 57,999. All are below $3^{10}=59049$, so the defense of Section 2 completes the proof.
