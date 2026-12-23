# Using ordinary rows twice before the core fills

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the conditional three-vertex transfer](lightcore.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Suppose $m\ge7$, $m\equiv3\pmod4$ and Alice wins on $K_m$. Start on $K_{m+3}$ with either opening II or III from that proof. There is one blue core edge, blue $pq$, red $vx$, and red $vy$ in II or $py$ in III. Rows other than $x,y$ are ordinary.

**Extension.** Before the core fills, allow the two operations below on ordinary rows. Each row may now participate in both operations, in either order.

* On red $pz$ or $qz$, take the other edge of the two.
* On red $vz$, take $vt$ at any other ordinary row with this edge free. Require such a reply to be available.

No other exterior red moves are allowed until the core fills. At that time call an ordinary row **open** if only its edge to $v$ was played, and **full** if all three edges were played. Bob wins if the following conditions hold at that time.

1. At least as many open rows have blue as red at $v$.
2. If any row is full, at least one open row has blue at $v$.

There is no restriction after the core fills. The conditions concern the position then reached by the specified play. They include the [previous result](lightcore.md), where no row could be full. Here even a full row can contain the unique minimum of a light core. Up to $3(m-3)/2$ early exterior red moves are admitted. For example, pair the $v$ edges on all but one ordinary row. Leave one blue row of those pairs open and split the $p,q$ edges in every other ordinary row.

## Reduction after the last core move

As before, all scores are red minus blue. For a set of vertices let $F$ be the sum of its largest and smallest scores. A partition into sets with nonpositive $F$ suffices for Bob. Use the strict Blue win on the core by reversing the assumed winning strategy. Alice plays next when the core fills.

The [ordinary splits](lightcore.md#reading-the-core-outcome) still extend every early move. In particular every ordinary row gains at most one, the final sum on $p,q$ is nonpositive and $v$ finishes at most three. This wins if the minimum of the core scores is at most minus four. Otherwise there is a unique $w$ with core score $-2$ and all other core scores are zero. If $vw$ is already blue, the ordinary splits give $w$ score $-3$ and again suffice.

In what follows write $O_+,O_-$ for open rows with respectively red and blue at $v$, and $D_+,D_-$ for full rows with those signs. The other two kinds of ordinary rows are fresh and split, the latter having precisely the two edges at $p,q$ played. If $w$ is in $O_+$ exchange its role with $x$ as in the previous proof. Denote the number of rows of each kind by absolute value signs. Since all early moves at $v$ split in pairs, we have
```math
 r=|O_-|-|O_+|=|D_+|-|D_-|\ge0.
```
Write $T$ for the total contribution at $p$ from the split and full ordinary rows, with $-T$ at $q$.

Set aside the following groups, avoiding $w$.

* An $O_+$ and an $O_-$ can be removed together. Split their two edges at $p$ and their two at $q$. Their final scores are opposite.
* A $D_+$ and a $D_-$ already have opposite scores.
* Two $O_-$ and two $D_+$ can be removed together. Split the two edges at $p$ and the two at $q$ of the open rows. Their two scores sum to $-2$ and neither exceeds one. Both full rows score one. Thus this group has $F\le0$.

These groups make no further change to exterior scores. We may choose the groupings after seeing the core, independently of which edges at $v$ were paired in the early play.

This gives the following list of retained open and full rows.

| Case | Open rows retained | Full rows retained |
| --- | --- | --- |
| $r$ odd | $O_-$ | $D_+$ |
| $r>0$ even, $w$ full | two $O_-$ | two $D_+$ |
| $r=0$, $w$ full | $O_-,O_+$ | $D_+,D_-$ |
| $r$ even, $w$ elsewhere | none | none |

Indeed if $r>0$, remove all possible opposite pairs of the first two kinds, keeping $w$ if full among the $r$ surplus positive full rows. Apply the third removal until the specified number remain. If $r=0$ and $w$ is full, the second hypothesis ensures the availability of the open pair to retain. The full row at $w$ always has positive sign at $v$ since the blue case has already been settled.

Put $h=(T-r)\bmod2$ in $`\{0,1\}`$. This is the parity of the number of split rows since the number of full rows has the parity of $r$. Fresh rows have parity $1-h$ as the total of open and full rows is even. Retain $h$ split rows and $1-h$ fresh rows. If $w$ belongs to either class, include it, retaining two of its class instead of zero when necessary. Remove other rows in pairs within each class, splitting the remaining two edges at each exterior vertex. The two final scores in each such pair are opposite.

## Last moves

Use the opening scores outside the core, add $T,-T$ at $p,q$, and add the indicated signs at the retained open and full rows. The net contribution to $v$ of all early operations is zero. Add the core score $-2$ at $w$. The free edges are $vp,vq$, the remaining edges of $x,y$, and the remaining edges of the retained ordinary rows.

With no retained open or full rows this is exactly [the previous reduced game](lightcore.md#at-most-thirteen-remaining-moves). Otherwise there are at most fifteen moves. In the first row of the table there are at most thirteen moves from the previous reduction and two more from the open row. In the next two rows only one fresh or split row remains, so there are at most nine moves besides the four at the open rows.

For $|T|\ge9$ use the ordinary splits on this reduced game. Each of $p,q$ has at most six free incidences. These come from $v,x,y$ and at most three fresh or open rows combined. One of $p,q$ therefore finishes at most $-3$. Their sum remains nonpositive, and all other scores are at most three.

For $|T|\le8$ run `python3 -B usedrows.py` with assertions enabled in the repository root. [The test](usedrows.py) constructs these positions and calls [the original alternating recursion](lightcore.py), branching over all Alice moves and requiring a successful reply on each Bob turn. All 238 games give $F\le0$. The counts below sum the numbers of distinct states with a fresh cache at each of the seventeen shifts.

| Case | Location of $w$ | II | III |
| --- | --- | ---: | ---: |
| Odd | $x$ | 18,315 | 22,086 |
| Odd | $y$ | 18,330 | 21,986 |
| Odd | Fresh | 276,791 | 586,447 |
| Odd | Split | 61,486 | 97,041 |
| Odd | Full | 25,214 | 29,394 |
| Positive even | Full | 83,612 | 112,850 |
| Equal | Full | 151,269 | 251,891 |

As in the previous proof, answer any red move in the set-aside pairs with its mate. If only paired edges remain and Bob is to move, open one pair and renew whenever Alice takes the other edge of the outstanding pair. This achieves every split and proves the extension.
