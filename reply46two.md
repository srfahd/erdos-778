# Two uses of D suffice in the 46 branch

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the uniform reduction](pad18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), with $n=m+8$ and $m\ge9$. Apply [the wedge lemma](wedge.md) to remove D from every auxiliary argument. Keep the two hypotheses on $m+2$ (P with the specified spoke reply and Z) and W on $m$. In particular at order eighteen only W10 among these three remains a hypothesis.

**Proposition.** The following two additional games suffice for Bob to win $K_n$. Take the common prefix

```text
01/02 13/14 03/23 15/45 46/16 17/57 18/12
```

and let Alice take either 89 or 9A, with 9 and A fresh and Bob now to play. No withdrawals have been made. Both games follow from D on $m$, though a different approach could avoid D. No loss at either position would settle the full game.

## Table

Use [the new table](reply46two.txt) in place of the earlier 46 table. Histories start immediately after 46/16. The [format and rules](reply46.md#the-strategy-table) are the same with the following changes.

1. At `17574889` and `17575889` follow the three printed withdrawals by the [additional withdrawal of 02](pad18.md#eliminating-m-for-every-order-in-the-theorem), including the split of 12 with 1A.
2. On lines with an `@` withdraw all the listed pairs simultaneously. Use one coordinate per pair and one per surviving vertex. Group the remaining exterior edges by the unordered pair of their endpoint coordinates. Split edges of equal type, leaving one representative per odd type. To reach W from a single unavailable edge on the clique one may add a free clique edge meeting it to these representatives. Split the list in pairs, conceding one edge if its length is odd.

For a coordinate let $w(e)$ be the number of endpoints of edge $e$ in that coordinate. Add $|w(e)-w(f)|$ to its upper bound for each split $e,f$ and add $w(e)$ for a concession. A proposed list is accepted only if every withdrawn sum is nonpositive under those bounds and the remaining task matches. Equal types have zero cost. The assignments are disjoint and can be [interleaved](win17.md#1-scores-and-interleaving).

The [checker](reply46two.py) verifies coverage and the score tests at each node, trying all pairings of the exceptional list until it finds a valid one. Each red choice has at least two fresh labels available in the seventeen-vertex version. When the game is enlarged, the old labels suffice for the representative row and all additional exterior edges to fresh vertices occur in equal-type pairs. This justifies the same table at every order by [the lifting argument](pad18.md#lifting-the-strategy).

## The two exceptions

The table checks 164 terminal lines at nine decision nodes. Of these 24 terminate in W, two in D and none in M. The D lines both follow `17571812` and give respectively 89/8A and 9A/08. They terminate in the signed position with one red edge and a mark of two disjoint from it. These are precisely the two additional games of the proposition before Bob answers. All other terminals and all earlier opening branches follow from the listed hypotheses.

Run `python3 -B reply46two.py` for the seventeen- and eighteen-vertex checks. The latter covers 1,099 legal red choices over the nine nodes. The two D lines represent nine and 36 choices respectively. For the other tables run `python3 -B pad18.py`. The counts apply at representative parent positions.
