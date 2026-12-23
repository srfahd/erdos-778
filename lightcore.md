# Switching the row pairing after the last core move

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [maximum-degree game](degree.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778). The score of a vertex is its red degree minus its blue degree. Write $F$ for the sum of the largest and smallest scores on a specified set. A partition into sets with $F\le0$ suffices for Bob.

**Conditional transfer.** Let $m\ge7$ with $m\equiv3\pmod4$. Suppose Alice has a winning strategy on $K_m$. Then Bob wins on $K_{m+3}$ under the following restriction on interleaving. There is no restriction on the first two red moves, on the number or order of core moves or on play after the core fills.

## Opening and restriction

Use two of the [three opening positions](degree.md#2-three-extra-vertices). There are three exterior vertices $v,p,q$, two special core vertices $x,y$ and $m-2$ ordinary core vertices. After two rounds the core has a single blue edge. Outside it $pq$ is blue, $vx$ red and the only other played edge is red $vy$ in case II, red $py$ in case III.

To see why these suffice, start with 01/23 and use the following table up to symmetry. The red 02 case changes the exterior vertices from the original argument.

| Second red | Second blue | Case | $v,p,q$ | $x,y$ | Core blue |
| --- | --- | --- | --- | --- | --- |
| 02 | 45 | II | 0,4,5 | 1,2 | 23 |
| 04 | 56 | II | 0,2,3 | 1,4 | 56 |
| 24 | 56 | III | 0,2,3 | 1,4 | 56 |
| 45 | 06 | III | 4,0,6 | 5,1 | 23 |

Call a row at $z$ the three edges joining $z$ to $v,p,q$. An ordinary row starts unused, regardless of earlier moves inside the core. While the core has free edges, every further **exterior** red move must be of one of these forms.

* Take $pz$ or $qz$ in an unused ordinary row. Bob takes the other edge, giving a **split row**. This row is now used.
* Take $vz$ in an unused ordinary row when at least two are unused. Bob takes $vt$ in any other unused ordinary row. Both rows are now used.

This allows up to $m-2$ early exterior red moves, including interruptions at the same exterior vertex on every turn. In particular it allows the whole core to be played first.

## Reading the core outcome

On the core Bob uses the assumed first-player win with the colors reversed. Every blue opening is equivalent. Its edge count is odd, so it ends on a blue move. Alice then plays first on all remaining edges.

Let $s$ be the vector of final scores using only core edges. It has even entries, sum $-2$ and $F(s)\le-2$. If its minimum is at most $-4$, continue with the [ordinary splits](degree.md#3-comparing-degrees). Split the two edges from $p,q$ at each available row except at $y$ in III, where $qy,vy$ split. Split $pv,qv$. Pair remaining edges at $v$ among themselves and concede the last one to Alice. These choices extend all earlier replies. Every core score rises by at most one, the final sum at $p,q$ is nonpositive and $v$ scores at most three. Hence Bob wins. As usual a concession can be implemented with [spare blue moves](adaptive.md#1-a-stronger-game).

Otherwise the minimum is minus two and every entry is nonpositive. There is exactly one $w$ with $s_w=-2$, the other entries being zero. If $vw$ was already taken in blue, the ordinary splits also suffice. They leave $w$ at minus three.

## Changing the pairing in the light case

For every early pair $vz,vt$ with red $vz$ and blue $vt$, plan to split $pz,pt$ and $qz,qt$. This gives zero net contribution to each exterior vertex from these two rows, and opposite final scores at $z,t$ if neither is $w$. If $z=w$, **exchange its role with $x$** before applying this rule. Indeed each has a red edge to $v$ and both other edges free. Keep the exceptional row as the new $x$, pairing the previous $x$ with $t$. This works in both II and III. Only scores and free exterior edges matter now.

Let $T$ be the contribution at $p$ from the early split rows, with $-T$ at $q$. Put $h=T\bmod 2$ in $`\{0,1\}`$. Among the ordinary rows outside the preceding pairs, the split rows have parity $h$ in number and the unused rows have parity $1-h$.

* Retain $h$ split rows and $1-h$ unused rows, with the following adjustment. Include $w$ if it belongs to either class. When that class has even size, retain two of it instead of zero.
* Pair off all remaining rows within each class. For two split rows pair their remaining edges at $v$. For two unused rows pair the two edges at each exterior vertex separately.

Each removed pair has opposite final scores and makes no further change to the exterior scores. In particular two unused rows can finish at three and minus three. Keeping every row at most one is no longer necessary.

The reduced game consists of the three exterior vertices, $x,y$ and either one or three retained ordinary rows. Use scores from the opening outside the core, add $T,-T$ at $p,q$ and minus two at $w$. The retained split rows have no other contribution since their two occupied edges cancel. All remaining edges are those of these rows, the two special rows and $pv,qv$.

## At most thirteen remaining moves

If $|T|\ge8$, use the ordinary splits on the reduced game. One of $p,q$ begins at most $-8$ and has at most five edges left, hence ends at most $-3$. Their final sum is nonpositive as before. All other scores are at most three.

For $|T|\le7$ run `python3 -B lightcore.py` with assertions enabled. [The finite proof](lightcore.py) names $v,p,q,x,y$ as $0,1,2,3,4$ respectively. It tests both cases, the four possibilities for $w$ and all fifteen values of $T$, including combinations that might not occur at small orders. In each of the 120 games Bob can achieve $F\le0$. The recursion tests all red moves and requires one successful blue reply on each blue turn. Scores are updated at both endpoints until the exact terminal comparison. The table gives the sum of the numbers of distinct states visited with a fresh cache at each root.

| Opening | $w=x$ | $w=y$ | Unused | Split |
| --- | ---: | ---: | ---: | ---: |
| II | 4,726 | 4,698 | 65,011 | 14,799 |
| III | 5,072 | 5,472 | 103,397 | 18,992 |

Answer moves in the removed pairs immediately while playing this game. If it fills with paired moves still free, Bob may need to open a pair himself. Leave its mate to Alice and renew on a capture. All pairs still split.

This proves the conditional transfer. [The obstruction to a uniform comparison](universal3.md) allows a different core profile to be selected after all the exterior moves. Here the remaining row pairing uses the actual profile. The argument leaves open the unrestricted interleaving in this residue.
