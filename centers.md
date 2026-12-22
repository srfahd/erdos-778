# Two centers and three certificates for a blue five-clique

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md)

**Theorem.** In the one-against-two clique game of [Erdős problem 778](https://erdosproblemaday.com/problem/778), Bob wins for $47\le n\le56$ and $72\le n\le86$.

We use the attack and defense of [Nested blue stars](stars.md), Sections 1–5, with a choice of one or two centers. Sections 1–2 below prove a local lemma also used in [the seven-clique opening](seven.md). The latter gives a second attack for 47–56.

## 1. Local lemma

Start with a board of order $b$ with a red matching of size at most $m$ and all other edges free. Bob plays first, taking two free edges per turn. Between his turns Alice takes at most one free edge. A turn elsewhere counts as a pass. Bob can form a blue five-clique within the following numbers of turns. If $L$ is the number of blue turns up to completion and $i$ the number of intervening red moves on this board, the last column holds **for the same strategy**.

| $b$ | $m$ | Maximum allowed $L$ | Bound on $L-i$ |
| ---: | ---: | ---: | ---: |
| 9 | 1 | 9 | 5 |
| 10 | 3 | 8 | 5 |
| 11 | 5 | 8 | 6 |

We only need the last column for order 9. Relabel the vertices and, if necessary, complete the matching to size $m$ with fictitious red edges. Future real moves on those edges may be treated as passes. Ignoring a local red move in counting $i$ only makes the bound stronger. Bob can spend any spare choice elsewhere once he finishes.

## 2. Proof by certificates

The [verifier](verify.cpp) starts with one target per five-set containing no missing edge. A target records just the edges Bob still needs. Two targets with the same remaining edges are interchangeable. Renaming edges by a bijection preserves the game of completing a target, even when the renaming does not come from a vertex permutation.

A state consists of the remaining blue turn budget and the family of targets. On entry, a target of size at most two gives an immediate win with cost $L-i\le1$. Otherwise read Bob's two distinct choices from the [certificate](certificates). Both must occur in the union. Delete them from every target, discarding targets too large to complete in the remaining turns. At least one target must survive.

* If any surviving target has size at most two, Alice must hit **every** such target at once to avoid a win on the next blue turn. Check every edge in their intersection. Other moves, including a pass, cost at most two blue turns counting the present one.
* Otherwise check every edge of the surviving union. A red move deletes exactly the targets containing its edge. A pass or a move outside this union can be answered by simulating any one of these checked moves. This only discards options for Bob. No later target contains the fictitious red edge.

For a checked reply the current blue turn and the local red reply cancel in $L-i$. Use its child's bound. For a pass without a threat, choose the fictitious reply with the smallest child bound and add one for the present turn. Take the maximum over the checked replies and the pass case. This proves both bounds by induction on the budget. A state is stored only after all required children succeed. The checker compares the **entire** state before reusing a result.

### Encoding and reproduction

Label edges from zero in lexicographic order, with missing pairs $01,23,\ldots$ up to the stated matching size. Each target is a bit mask on the edge labels. Normalize a nonterminal family twice. Each pass orders used edges by decreasing lexicographic vector of their incidence counts in targets of sizes 0 through 10, breaking ties by increasing old label. Relabel consecutively from zero, sort the masks numerically and remove duplicates.

On first visiting a normalized nonterminal state, read two edge labels in the alphabet `0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz`. Whitespace is ignored. Visit the required red replies in increasing label order, depth first. Immediate wins and repeated states consume no data. Trailing nonwhite characters cause rejection.

```sh
c++ -std=c++17 -O3 -Wall -Wextra -pedantic verify.cpp -o /tmp/verify778
/tmp/verify778
```

| File | Initial targets | Blue decisions | Red replies checked recursively |
| --- | ---: | ---: | ---: |
| [k9.txt](certificates/k9.txt) | 91 | 86,047 | 237,653 |
| [k10.txt](certificates/k10.txt) | 102 | 54,127 | 230,935 |
| [k11.txt](certificates/k11.txt) | 112 | 227,478 | 2,224,102 |

## 3. One or two centers

As in [the star proof](stars.md), Alice's moves within the active set trigger attack rounds. Otherwise Bob takes two defensive choices and the simulated attack pauses. Real blue edges not used by the simulation can be treated as free, spending any duplicated choice elsewhere. If the real game ends first, continue the simulated attack hypothetically. Every simulated free edge in the active set is then blue in reality. Only real red moves count in the defense.

Use the state $(k,s,m,e)$ and the five counts $(x,y,a,b,c)$ of [Section 1 of the refinement](refine.md). The [recursion](centers.py) seeks a blue $K_k$ on $s$ active vertices with just a red matching of size $m$ and $e$ blue choices left. The four-clique finish is exactly [Section 3 of the star proof](stars.md). When enabled, the five-clique finish uses Section 1 above with two choices left. For $s>11$ retire all but eleven vertices first. These retirements cost at most one forward red edge each.

If there are no carried choices and no finish applies, process an attack-round red edge as in the refinement. Two unmatched endpoints increase the matching by one. Otherwise retire a matched endpoint, reducing both the order and matching size by one. With one spare choice we may also spend it on an arbitrary edge and ignore it.

With choices available try $d=2$ or $d=1$ centers, requiring $k-d\ge4$. Use unmatched vertices first. If necessary take one vertex from each of $h=\max(0,d-(s-2m))$ distinct matched pairs and retire their mates. Require $h\le m$. When $d=2$ spend one choice joining the centers. There are now $s-2m-d+h$ unmatched candidates and $m-h$ unselected pairs.

Selecting a candidate now costs $d$ choices, joining it to **all** centers. Make only whole selections, in the order unmatched, split pair, untouched pair. If fewer than $d$ choices remain, spend them arbitrarily and ignore those edges, unless carrying them to the next stage. When no unselected candidate remains, retire the centers and recurse on $(k-d,x+2a,a,e')$ with the remaining choices $e'$ or zero. Every subsequent blue clique extends by all $d$ centers.

The red transition table of [the refinement](refine.md) is unchanged. Every edge between centers or from a center to a selected candidate is already blue. If Alice's move touches an unselected candidate retire one such endpoint. Otherwise it joins selected candidates. Keep the new edge if both were unmatched, and retire a previously matched endpoint otherwise. This preserves a matching and costs at most two forward attack-round red edges at each retirement. The row retiring a selected member of a fully selected pair requires $x+a+b\ge2$, since the two vertices of a single such pair are already joined in red. The recursion terminates since candidates keep being selected or retired, each completed stage reduces $k$, and skipping one choice is followed by a full turn.

## 4. Defense with a larger terminal board

Use the primary potential and maximum load $P+2M$ of [Section 5 of the star proof](stars.md), with the first-retirement multiplier only. The bound is

```math
 F(n,k)=\binom nk+4\binom{n-1}{k-1}+22\binom{n-2}{k-2}.
```

For the four-clique finish the retirement argument there applies unchanged. For a five-clique finish keep the final $b$ vertices together without retiring any of them. As soon as the attack succeeds, classify **every** further round as defensive. The same potential bound holds, since there are fewer retirement charges and all subsequent red moves are charged as defense. The rule applies as well if the board fills during the simulated attack.

No red $k$-clique, $k\ge9$, lies entirely in the terminal board. At most one of the five blue clique vertices could occur, leaving at most $b-4\le7$ vertices in total. So every candidate for a final red $K_k$ has a first retirement, which pays for the forward attack-round red edges of that vertex.

Among the last $k-1$ vertices suppose $j$ belong to the terminal board. If $j\ge2$, these $j$ span at most $2j-1$ attack-round red edges. For order 9 the total is at most $1+8=9$. For orders 10 and 11 the subset has at most $\lfloor j/2\rfloor+7$, counting the initial matching and the at most seven intervening red moves. In each case take the minimum with $\binom j2$ to obtain the claim. Each earlier vertex contributes at most two forward edges, giving at most

```math
 2(k-1-j)+2j-1=2k-3
```

unpaid attack-round red edges. For $j=0,1$ the original $2k-5$ bound applies, since the last two vertices contribute at most one edge between them. Thus we lose at most two powers of three relative to the original threshold $3^{H_k}$, where $H_k=\binom k2-2k+5$.

## 5. Checks

[centers.py](centers.py) checks the attack on the smallest board in each row, starting with no red edges and zero blue choices, and the defense on the largest. Retire surplus vertices at the outset and always defend on the actual board. The factor $c$ is 9 when a five-clique finish is allowed and 1 otherwise.

| Orders | $k$ | $c$ | Upper bound on $cF(n,k)$ | $3^{H_k}$ |
| --- | ---: | ---: | ---: | ---: |
| 47–50 | 9 | 9 | 53,362,669,932 | 94,143,178,827 |
| 51–56 | 9 | 1 | 16,342,446,120 | 94,143,178,827 |
| 72–86 | 10 | 9 | 55,322,239,758,786 | 205,891,132,094,649 |

All inequalities are strict. Hence Bob makes a blue $K_k$ while ruling out a red $K_k$.
