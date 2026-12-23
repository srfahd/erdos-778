# Linked reductions after 26 and 46

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) let $n=m+8$, with $m\ge 2$. Suppose Bob wins the marked game P and the one-red-edge game Q at order $m$ and Q at order $m+2$. These [hypotheses hold](lean27.md) for $m=11,12$, corresponding to $n=19,20$. Use the prefix

```text
01/02 13/14 03/23 15/45
```

with red before blue. No reservations have been made.

**Proposition.** Bob wins after 26/12. After 46/12 it suffices to handle red 67. Alternatively after 46/16, Bob wins every branch except possibly 17, and on 17/12 it suffices to handle red 48 and 78. The last labels are fresh in each of these three remaining moves. Each is a separate position before Bob replies, without withdrawals.

[The continuation 67/24](answer67.md) now completes the second strategy at order nineteen.

## Reading the tables

Use the five [tables](linked19.py) in the string ROWS. The names 26, alt and start correspond respectively to 26/12, 46/12 and 46/16. Below start on red 25 use 24 and continue at table 25. On 17 use 12 and continue at table 12. The other question marks are the three remaining positions in the statement.

Each row lists the red edge, blue reply, pairs to withdraw simultaneously and task. Permute all untouched labels, exchange 0 and 3, and in start and 12 also exchange 5 and 6. These operations preserve the current free graph and signed scores. In particular swapping 5 and 6 need only preserve the scores and availability of future moves.

For each withdrawal use one coordinate recording the sum of the two scores. Split all free exterior edges of the same unordered coordinate type in pairs, keeping one representative per odd multiplicity. A split means answering the first red move there by its mate. Use [interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) throughout.

* K and Q allow zero or two representatives. Split the two together when present. K is the ordinary game on $m+4$, available from [the transfer](adaptive.md#2-two-and-four-extra-vertices) using P at order $m$. Q is at order $m+2$.
* L and J have exactly one representative from a pair of sum minus one to a survivor. Retain it as a link. If conceded to Alice it would give P at order $m+2$ or Q at order $m+4$ respectively. Instead apply the [marked link](lean27.md#one-link) or [one-edge link](pendingq.md) respectively.
* B is [the four-link game](lean27.md#two-and-four-links) on $m+4$.

The signed upper bounds allow either orientation of every split. For example on 26/12 and 06/36 withdraw 02 and 14. The only remaining exterior type of odd multiplicity is represented by 34, from 3 to the pair 14. The pair sums are zero and minus one. The surviving occupied edge is 36 and scores are zero at 3 and one at 6. This is J with the link at 3.

Run `python3 -B linked19.py`. The checker reconstructs each red choice on both full orders, including the remaining orbits. At order nineteen the 26 table gives 29 instances of L, three of J and 129 of Q. In alt, twelve choices are left open. In start only twelve go to table 12, where 22 choices are left open. The analogous counts at order twenty are 31, three and 146 in the first table, thirteen open in alt and thirteen going to table 12, where 24 are left open. For all orders the same rows suffice since at each decision at least two fresh labels are available, and every new exterior crossing to an extra surviving vertex comes with its equal-type mate.
