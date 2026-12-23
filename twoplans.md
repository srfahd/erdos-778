# A limit on linking two early withdrawals

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [red minus blue scores](degree.md) and $F$ for maximum plus minimum in the game of [Erdős 778(iii)](https://www.erdosproblems.com/778). Comparing two different continuations can work after playing through the spokes, as in [type 2 with string 221](allfour.md#type-2-with-string-221). Here is an obstruction to doing it directly after the first move or another short prefix.

**Proposition.** Fix an even number $k\ge0$ of vertices to withdraw and a bound $H$ on the number of preliminary moves. For all sufficiently large $n$, at any Bob turn of the ordinary game on $K_n$ within this bound, the following two-plan comparison is impossible.

* For each plan optionally play one blue move now, within the bound $H$. At least one plan leaves Bob to start the core without this move. Choose any $k$ exterior vertices. These choices may differ between plans. The core consists of the other vertices and all free edges between them. The two cores must have the same number of free edges.
* In each plan play a separate game on the remaining exterior edges, meaning the edges with at least one exterior endpoint, with Alice first. Require a strategy guaranteeing $F\le0$ on the $k$ exterior vertices including their previous scores. At $k=0$ there is no such requirement.
* For every two possible exterior outcomes under these strategies, take the resulting starting scores of the cores, including all earlier moves. Allow a relabeling of one core and a bijection of their free moves, both chosen after seeing the outcomes. For each match $e\mapsto f$ add either sign of the incidence of $e$ minus that of $f$ to the sum of the two starting vectors in common labels. At most one sign may be prescribed, in either direction. Require the two largest entries of the resulting vector to sum to at most two for every choice of the other signs.

The last test is the [linked comparison](two_even.md#a-comparison-up-to-one-edge) used to contradict two strict red wins. The obstruction even allows a prescribed sign when the actual turn order might not allow one. Independent splits and conceding individual exterior moves to red are special cases of separate exterior play. The proposition gives no obstruction to strategies using the evolving play inside the core, or requiring only that core scores cover positive exterior scores.

## Very few positive rows

Call the $k$ crossings at a core vertex its row. In either plan, every exterior outcome has at most $5H+5$ rows with positive final contribution.

Indeed fix an outcome in the first plan. In the other, Alice can arrange that every initially untouched row splits equally. Pair all the exterior moves, keeping each untouched row paired within itself and leaving at most one unpaired move elsewhere. If there is one, take it first. Take the mate whenever Bob opens a pair, making any free choice on other turns. Each pair gets at least one red, and the total count forces exactly one. At most $H$ rows had already been touched and at most $2H$ vertices meet a previously played core edge. Thus the starting vector of that other core vanishes outside at most $3H$ coordinates.

Now use any proposed comparison of those outcomes. Average over the free signs independently and uniformly. In the average vector every pair of distinct entries must still sum to at most two. The prescribed sign, if any, affects at most four entries. Outside those entries, the support of the other core vector and the at most $2H$ endpoints of earlier core moves in the first plan, a positive row contributes at least two by evenness of $k$. There can be at most one such row. Interchanging plans proves the claim for both.

## The sum at commitment

For a plan write $b=1$ if it made the preliminary blue move and $b=0$ otherwise. Just before separate play the total score is $S=2-2b$, since Alice had played one more edge before that choice. Let $\epsilon$ be the parity of the number of exterior edges then free.

For each plan Alice can produce an exterior outcome for which the sum $C$ of the core starting scores satisfies
```math
 C\ge S+2\epsilon.
```
For $k=0$ this is immediate. Otherwise Alice first takes edges internal to the exterior until none remain, counting each blue reply. This uses at most $\binom{k}{2}$ rounds. On her next turn write $D$ for the exterior score sum. At most $H+\binom{k}{2}$ rows have been touched and all exterior absolute scores are at most $H+2\binom{k}{2}$. These bounds are independent of $n$.

If $D>0$, the [complete-row corollary](heatrows.md#arbitrary-replies-and-incomplete-rows) with row allowance $5H+5$ contradicts either the exterior requirement or the row bound. There are sufficiently many fresh rows by the hypothesis on $n$. Therefore $D\le0$. Finish the exterior arbitrarily. All remaining exterior moves are crossings, with Alice next, so their signed contribution to the core is exactly $\epsilon$. Consequently $C=S-D+\epsilon\ge S+\epsilon$. Since $C$ is even, comprising the signed sum of complete even rows and twice the signed count of previous core edges, the asserted bound follows.

## Contradiction

Choose these outcomes in the two plans. If neither made the preliminary blue move, the two sums together are at least four. If just one did, the two exterior move counts differ in parity since the core move counts agree. Again the two sums together are at least four.

Every signed incidence difference has total zero. Every final linked entry is even since the scores in both completed games have the parity of $n-1$. Thus if the top two sum to at most two, the second is nonpositive, and so is every smaller entry. The total is then at most two, a contradiction.
