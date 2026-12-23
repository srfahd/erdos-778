# Four arbitrary interruptions at the two centers

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), let Alice's first red edge be $xy$. Call the other $m=n-2$ vertices leaves. The spokes are all remaining edges incident to either $x$ or $y$. An interruption is a red edge between leaves played while **any spoke remains free**.

**Theorem.** For every $n\ge4$, Bob wins if Alice makes at most four interruptions. She may otherwise play at either center, then anywhere after both centers are full.

Use the [ordinary wins through order eighteen](win18.md) for smaller orders. For $n\ge18$ the [earlier reduction](doublefour.md) left a triangle with a pendant edge, with two of the four edges joining partners. We retain the pairing, the ordinary replies and the tables there. Two changes finish the proof. First, leave one endpoint of a blue response unspecified while a pair of spokes is still intact. Second, compare **different** possible blue responses by linking two plays. This is a strategy existence proof using a finite calculation. No bound on moves after the spokes is needed.

## Choosing both ends of a correction

Let $p$ pair the leaves with at most one fixed point, and write $a'=p(a)$. Use the [spoke pairs](doublehub.md), one pair of spokes from each center to $a,a'$, and at the possible fixed point one pair of spokes to both centers. The spoke contributions $s_i$ are zero at the fixed point and opposite within each pair of leaves. Use the fixed edges, corrections and captures of the [three-interruption proof](doublethree.md).

When starting or renewing the single correction $aw$ in the first three rounds, require $s_a,s_w\ge 0$. The pair of $w$ must be fresh for leaf play. The choice of $a$ is made immediately. If either spoke pair at $a,a'$ has been opened, choose as $a$ the endpoint with a red or reserved red spoke in that pair. If both pairs are intact, open one in blue, reserving its red mate at $a$. One red spoke suffices to give $s_a\ge0$.

If any spoke pair is intact, delay this payment by opening one, using the specified opening at $a,a'$ if needed. Leave the far endpoint $w$ **unspecified** while the payment is delayed. Until the fourth interruption or payment, process each new interruption as if $aw$ had used a pair fresh even after that new red move. Thus it can never capture this unpaid correction. An ordinary reply is still its image, a second correction $a'b$ depends only on the chosen $a$ and the intact orbits between the two fixed pairs, and a third correction $b'c$ uses the rule for $w$ outside the three fixed pairs. A capture of $a'b$ can renew that second correction without specifying $w$. No cancellation involves the unpaid $aw$. This argument also applies if $aw$ itself was a renewal after a capture of a previously paid move. Each later choice of the fresh pair therefore realizes the entire preceding history.

Use the same count of debts and outstanding red mates. Only pay a delayed $aw$ once no spoke pair is intact, choosing $w$ with nonnegative contribution in a still untouched pair. If a fourth interruption occurs with $aw$ unpaid, reserve a fresh pair outside that interruption as well. If a spoke pair is still intact, open one now and defer the fourth reply too. At the point all signs are known, settle the choice of $w$ before computing that reply. The possible delayed $b'c$ uses its own rule, including the switch to $b'c'$ if the fourth move conflicts. To see that the fresh pair for $w$ exists, the first three rounds touch at most six partner pairs counting a provisional pair for $w$, so at most five excluding it. The fourth red edge touches at most two more. Eight pairs suffice. After choosing $w$ the checker can name its pair as if it had already been chosen at the earlier round. It checks both orientations of $a$, both legal choices at the second fixed pair and the allowed third choices.

## Comparing different fourth payments

Use the [four-interruption timing](doublefour.md#timing) so the spoke contributions are known when choosing the last payment. On four leaves the red triangle with a pendant edge has edges $01,02,03,23$, with $01,23$ joining partners. The ordinary blue edges are $12,13$. Label the remaining blue edge $t4$ and the partner of $4$ by $5$. Interchanging $2,3$ if necessary gives $`t\in\{0,1,2\}`$. This is the type of the position. The extended checker below verifies that the surviving blue edge $t4$ was paid or reserved as a single correction. Thus both its endpoints have nonnegative spoke contribution.

Encode $s_0,s_2,s_4$ by a string of three digits, using $0,1,2$ for $-2,0,2$ respectively. Partners have opposite signs. The conditions $s_t,s_4\ge0$ give twelve strings per type. The [table](fourduo.txt) handles all but type $2$ with string `221`. Its columns are type, string, first proposed fourth payment $g$, second proposed fourth payment $h$, and a permutation $p$ written by successive images. The two payments are **alternatives**. Bob will make just one of them.

For a proposed blue payment $e$ write $d(e)$ for the resulting initial scores on the leaves. Assume Bob moving first cannot force $F\le0$ on either remaining board. On the first board, after payment $g$, Red can therefore force $F\ge2$ as second player by parity, and by strategy stealing as first player with any prescribed opening. On the second board, after payment $h$, use Red's second-player strategy.

Relabel the **first** board by $p$. Outside the six leaves extend $p$ by the original partner involution. Link common free moves identically. Biject the remaining free moves of the relabeled first board to those of the second. Start the linked sum at $p(d(g))+d(h)$. For every redirection $e\mapsto f$ add the incidence vector of $e$ minus that of $f$ in either sign. One sign may be prescribed positive by opening the first red play on the preimage of that source. All exterior entries vanish since no previously occupied leaf edge meets the exterior, and its initial signs cancel.

The [reader](fourduo.py) checks that the sum of the positive entries is at most two for every remaining choice of signs. Thus the two largest entries sum to at most two. This contradicts the two strict red guarantees by the [comparison inequality](two_even.md#a-comparison-up-to-one-edge). At least one of the proposed payments gives Bob a first-player win in the leaf comparison, so he can choose a winning one by finite determinacy. The same parity and last exchange arguments as for the other fourth moves cover the centers.

Run `python3 -B fourduo.py`. Of the 35 verified strings, 21 have different payments on the two boards. There are 17 rows with one redirection and 18 with two. The reader builds both free graphs, checks that the payments are legal, and enumerates the possible bijections and prescribed openings on the discrepancies.

## Type 2 with string 221

In this exception pay $04$ as the fourth blue. The scores on $0$ through $5$ with spokes counted are now $(4,-3,2,-1,-2,0)$. Bob starts on the remaining leaves. Consider two plans.

* **A.** Take $14$ blue and withdraw $0,1$, whose scores now sum to zero. Their edge is occupied. To every remaining vertex the two crossing edges are either both occupied or both free. Split each free pair. On the other vertices Alice starts, and the scores at $2,3,4,5$ are $(2,-1,-3,0)$ with holes $23,24$.
* **B.** Concede $14$ to red and withdraw $1,2$. Their scores now sum to zero, their edge is occupied and again all free crossings are paired. On the other vertices Bob starts, and the scores at $0,3,4,5$ are $(4,-1,-1,0)$ with holes $03,04$.

A nonpositive comparison on the remaining vertices suffices in either case. A withdrawn vertex is covered by its partner, and a red move in a split receives its mate. In B play on the remaining graph as if $14$ were already red. A red move there is a pass. On a pass take a spare actual free edge on the remaining board and keep it available in the simulation. Replace any requested simulated blue already taken with another spare. If the actual remaining board fills first, complete the simulation hypothetically. Every actual score there can only decrease. If Bob must move with just split pairs or the conceded edge left, take $14$ if it remains, otherwise open a split in blue. Its mate is reserved red. On a reserved mate open another split in blue if one remains. This keeps every split exact and taking $14$ blue helps both its endpoints.

If both residual plans failed, Alice could force a strict win as first player in A and as second player in B. Relabel B by $(0,3,4,5)\mapsto(4,2,3,5)$ and use the partner map outside these six vertices. Its holes now read $24,34$. Link the two plays in opposite colors, matching common free edges identically and $34$ in A to $23$ in B. The sum vector in order $2,3,4,5$ starts at $(1,-2,1,0)$ and is zero elsewhere. Its only change is either sign of the incidence of $34$ minus that of $23$, giving $(0,-2,2,0)$ or $(2,-2,0,0)$. Both contradict two strict wins, since all completed residual scores have the common parity of the full degrees. Hence at least one plan succeeds.

This proves a nonpositive comparison on the **full** leaf board with Bob to move after the payment of $04$. The last exchange may be applied there, with at least two moves left, even if it changes the proposed split policy at the very end. This excludes all zeros and covers the centers as in the other cases.

## Checking all moves

Use Python 3 with assertions enabled.

```sh
python3 -B doublefour_ext.py
python3 -B fourduo.py
```

The [extended checker](doublefour_ext.py) repeats the [representative enumeration](doublefour.md) with both orientations of the first payment and both legal endpoints on the second pair whenever available. This includes the payments made after delays. It uses the two earlier tables on [eight](links3.txt) and [ten](links5.txt) leaves and the [checks for the three new types and the final row](saturate.py). The [separate reader](fourduo.py) verifies the 35 other rows of the [new table](fourduo.txt). Counts are per previous history and choice of orientation.

| Leaves | Ordinary | Other with the same pairing | Eight-leaf table | Ten-leaf table | Type 0 | Type 1 | Type 2 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 16 | 18,905 | 3,545 | 4 | 8 | 24 | 10 | 30 |
| 17 | 41,276 | 6,346 | 4 | 8 | 24 | 10 | 30 |
