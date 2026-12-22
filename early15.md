# Can Bob leave the star before Alice does?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [eleven-vertex game](strategy15.md) with two added at a marked center $m$. Let Alice keep taking spokes. After $k-1$ split rounds, $1\le k\le5$, she takes a spoke in round $k$. Suppose Bob now plays an edge $xy$ between leaves and selects two vertices $u,v$ to remove by the sum bound of [Section 2](strategy15.md#2-leaving-a-pair-behind). He commits to splitting the two edges from every common free neighbor to $u,v$. These are the only required pairs of moves.

**Proposition.** Of 665 labeled choices satisfying the removal rule, in 635 Alice can force $D_m\ge4$ with **all** scores at least minus two. These include all 225 choices with the removed pair equal to $xy$. Bob wins the game in the other 30. Thus the earliest winning departure in this family is round four. Leaving the star and immediately setting aside the two endpoints of the blue reply never works for Bob.

This concerns a restricted class of replies. It applies also to the actual position on fifteen vertices after the [25 exterior rounds](limits15.md#1-attacking-the-marked-vertex) with all exterior scores at least minus two. Here a win by Alice with the stated bounds gives a red maximum at least nine and a blue maximum at most eight.

The required pairs can be kept exactly split. Reply there whenever Alice opens one. In the rest of the game implement any simulated pass using a spare real edge outside these pairs, leaving it free for the simulation. If that part finishes on a red move and only unopened pairs remain, Bob opens a pair himself. He answers in any new pair Alice opens and opens another whenever she closes the outstanding pair. This still gives one edge of each color in every required pair.

## 1. Counting the options

Let $B$ be the $k-1$ blue neighbors of $m$ just before $xy$. The center has score three and every other score is at least minus two, so $m$ cannot be removed. For $uv=xy$ every choice works for the nonpositive sum test. Each removed leaf having a red spoke now has score zero, each with a blue spoke has minus two, and each untouched leaf has minus one. The only possible unpaired crossing is one spoke incident with an untouched leaf.

If $uv\ne xy$, the internal edge $uv$ is free. The removed sum upper bound, with $c$ common free neighbors, is
```math
 20 - 2(c+p+q),
```
where $p$ counts shared endpoints between $uv$ and $xy$ and $q$ counts members of $B$ in the removed pair. This follows by assigning all free incidences red except the $c$ blue incidences in the common pairs. There are $8-p$ common leaf neighbors, and the center is common only if both removed leaves have untouched spokes. Thus both vertices must belong to $B$, and then the test passes with equality. There are $45$ choices with $uv=xy$ at each $k$ after fixing the spoke labels, and $44$ other choices of $xy$ for each two-element subset of $B$.

## 2. Playing out the pairs

Alice opens all common pairs herself and chooses which end gets red. When $uv=xy$ she can keep both scores at least minus two even allowing any asymmetric spoke to be blue. With eight common neighbors give four reds to each. With nine, both spokes were untouched and four and five suffice. When $uv\ne xy$ and $p=0$, both removed vertices are blue neighbors. Give four reds to each, allowing $uv$ to be blue. This covers $225+28\sum_{k=1}^5\binom{k-1}{2}=505$ cases.

In the remaining cases rename so that Bob's edge was $uy$. There are seven common pairs. Give four reds to $u$ and three to $v$. Their scores become minus one and minus two, with $uv$ and $vy$ still free. If $y$ is outside $B$, Alice reserves these two moves as a pair, giving $v$ one of each color. This also protects $u$ and guarantees both scores at least minus two even if no credit is taken at $y$. This covers another 130 cases.

In each case Alice now takes a free spoke and plays second on the residual game. For each survivor with current score $d_i$ and $f_i$ free incidences including unpaired singles, the required red count is
```math
 (f_i-d_i+t_i)/2,\qquad t_m=4,\qquad t_i=-2\quad(i\ne m).
```
In the extra 130 cases remove the single at $y$ **after** computing this demand. It is then budgeted as blue. A free $uv$ outside the reservation has no effect on a survivor. The usual [spare-move argument](deficiency.md#the-hall-assignment) with colors reversed handles passes or extra turns. The [verifier](preemption.cpp) tries a red spoke and then checks these demands against all blue moves. On the other 30 inputs it keeps the single at $y$ and checks the same bounds on the **nine survivors only**. All 665 therefore rule out a strategy based on winning separately on the nine, even though Bob might exploit a lower score at a removed vertex.

| $k$ | Passing the sum test | Red bounds on all eleven |
| ---: | ---: | ---: |
| 1 | 45 | 45 |
| 2 | 45 | 45 |
| 3 | 89 | 89 |
| 4 | 177 | 171 |
| 5 | 309 | 285 |
| Total | 665 | 635 |

## 3. What changes in the other 30 cases?

Now $u,v,y$ are distinct members of $B$ and $uy$ is blue. There are $(k-1)(k-2)(k-3)$ choices, six at $k=4$ and 24 at $k=5$. Ignore interleaved common pairs, replying on the mate. If Alice's first other move misses the center, Bob attacks the center as long as possible. Its current score is three and its remaining free degree is odd, so it ends at most two. If she takes a spoke, Bob takes $yv$. Alice must now take $uv$, or Bob takes it and the final sum at $u,v$ is minus six. After a red $uv$, Bob attacks $y$. He already has $my,uy,vy$ there and can take at least four of the seven other edges. Thus Alice cannot force the simultaneous bounds.

## 4. A win for Bob in the remaining 30 cases

**The 24 cases at $k=5$.** The [fifth-round check](fifth.cpp) uses the following three possibilities for Alice's first move outside the seven pairs. The sum for $u,v$ equals $-3+2\sigma(uv)+\sigma(vy)$ where $\sigma$ is one for red and minus one for blue. This always passes the comparison.

* On $uv$ or $vy$ play the last spoke. Allow both edges $uv,vy$ red, which gives upper scores on the nine. Their remaining position has the center fixed at two and eight leaves with five positive and three negative unit offsets. The adaptive solver certifies the comparison.
* On $yz$ with $z\ne v$ play $yv$. If Alice takes $uv$, play the last spoke and win on the nine, checked for every $z$. Otherwise take $uv$. The removed sum is minus six, ensuring a score at most minus four by even parity. Bob can cap all nine at four after every such second red move.
* In every other case take $yv$ and reserve $uv$ with a free $yz$. Budget $yz$ as red on the nine. Bob can get three more blue edges at $y$ and cap the other eight at four. If $uv$ is blue the removed sum is minus six. If $yz$ is blue, $y$ has at least seven blue incidences and hence score at most minus four. The program tries every first red edge of this type and finds a suitable $z$.

**The six cases at $k=4$.** The [fourth-round check](fourth.cpp) covers the last two bullets with three spokes free instead of one. In the second bullet, when Alice takes $uv$ after $yz,yv$, Bob selects a free spoke. The removed sum is now minus two, so in addition to the usual targets Bob may simply cap every surviving score at two. This explains the extra `pair_credit` option. In every case the first and second moves mean moves outside the seven common pairs.

It remains to answer an initial $uv$ or $vy$. Bob plays one of the three free spokes. Budget both $uv,vy$ as red. An unplayed edge among these can be ignored in the simulation. The removed pair passes the comparison and the nine survivors have the following board.

* Center 0 has score two. Vertices 1 through 4 have score one. Vertices 5 and 6 have score minus one. The last two have score zero.
* The eight leaves span a free complete graph and 07 and 08 are free. Alice plays next.

The [certificate](certificates/degree/common4.gz) proves Bob can win on the nine alone. The following first responses cover all 30 red edges by symmetries within the three classes of leaves.

| Red | 21 | 62 | 80 | 87 | 71 | 75 | 65 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Blue | 51 | 85 | 70 | 65 | 65 | 86 | 87 |

The [verifier](verify4.cpp) visits these seven continuations in order, clearing the cache after the first and third. Each new position starts with a byte. A zero requires the all-red upper bound to pass the comparison or the fixed-demand solver to prove a single or joint commitment. A one continues the tree. A two first reads and verifies a permutation of all nine vertices and applies it to the scores and graph before continuing. For each free red edge $ij$, in increasing $i$ and then increasing $j<i$, read one byte $9a+b$ naming a legal blue reply and recurse. Cache keys include the entire graph, demands and depth as in [the main proof](strategy15.md#5-reproduction-and-checks). There are no singles or deletions in the open phase of this certificate. Only fully proved states can be reused. The verifier checks 5,694,118 states, 20,649,466 blue replies and 3,891,864 stops, excluding the seven initial replies above.

To generate a new certificate one can use the [optional search](make4.cpp). Its extra pruning can only cause a search to fail. The verifier is independent of these decisions. The following commands build and check a new uncompressed tree.

```sh
work=$(mktemp -d)
c++ -std=c++17 -O3 make4.cpp -o "$work/make"
c++ -std=c++17 -O3 verify4.cpp -o "$work/check"
for group in a b c
do
    "$work/make" "$group" > "$work/$group" || exit 1
done
cat "$work/a" "$work/b" "$work/c" | "$work/check"
```

Verification of the supplied file and the other checks are part of `sh check_stars.sh` as described in the [reproduction notes](strategy15.md#5-reproduction-and-checks).
