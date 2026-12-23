# More ways to handle the repeated leaf at even order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [single excluded interruption](hubedge.md) in the even-order star and disjoint matching game for [Erdős 778(iii)](https://www.erdosproblems.com/778). We give a separate continuation on reaching the flag. This allows some unsettled spoke signs at that time.

## Resolving signs after the flag

Call the repeated leaf $0$. The three leaves at the flag have red $01,02$ and blue $12$, counting any outstanding payments. Label them as in the earlier rule so the signs on $0,1,2$ will be $x,-x,1$. Under the old correspondence $0,1$ are partners and $2$ is the singleton. In the three-pool case, if the signs deciding which of the other leaves is $1$ are still undecided, no earlier exterior move needed these roles. Resolve that split first. If the roles were already determined, keep them. Every earlier ordinary red edge from $0$ has its corresponding target at $1$.

Except for the flag itself, keep the old targets. Reserve one additional blue payment for the flag, leaving its identity open. No interruption can meet $1$ or $2$ again. On the other leaves every ordinary pair already has a touched member, meaning one used by a previous red interruption. Thus a new interruption either joins $0$ to an untouched leaf, or joins two untouched leaves in distinct pairs. Its ordinary image meets $1$ or two previously touched leaves. These targets are protected. The same holds for any previous unpaid image. Indeed an interruption on two new pool leaves received its image immediately, and an earlier interruption with an assigned endpoint either has an already touched partner at that endpoint or concerns the hub, whose partner $1$ is now touched. In any unresolved block the earlier priority and protection argument of [the even-order proof](even_free.md#before-the-last-three-leaves) applies.

Until all signs have been resolved, answer a red opening of an undecided split by its mate. On any other Bob turn open an undecided split blue and promise the mate red, recording new ordinary images as debts. Stop at the first Bob turn on which all signs are decided, including any red promises. This can be the turn of the flag itself. Count all debts including the single unassigned payment. On this Bob turn the number of free spokes is exactly the debt count, by [the same timing calculation](even_free.md#if-hb-becomes-red).

**Sufficient condition at this stopping time.** Use either of the following patterns on the ordinary pairs outside $0,1,2$.

* On some pair the negative leaf has been touched and its positive partner has not.
* On some pair one member has a red edge to the hub and the other a red edge to a different ordinary pair.

If either condition holds, Bob wins with no restriction on the remaining moves other than the original star and disjoint matching condition until the last spoke.

## The two payments

Label the chosen negative and positive leaves $3,4$ respectively. If the additional pair is needed write it $5,6$, with $5$ at the indicated red edge. Their signs can be either $y,-y$. The following table lists the local colors with all old payments counted. Edges not listed are free apart from other ordinary red-blue orbits outside the table, which may touch $0,1,5,6$ but cannot touch $2,3,4$. In particular the other endpoint of $35$ or $45$ may belong to a longer chain.

| Red | Blue | $g$ | $h$ | Permutation | Redirections |
| --- | --- | --- | --- | --- | --- |
| 01 02 03 | 12 14 | 13 | 13 | 10324 | 04 to 14 |
| 01 02 35 | 12 46 | 14 | 03 | 1042365 | 26 to 02, 04 to 46 |
| 01 02 03 45 | 12 14 36 | 04 | 13 | 1042365 | 25 to 45 |
| 01 02 04 35 | 12 13 46 | 14 | 03 | 1042365 | 26 to 46 |

Each of $g,h$ is a possible value of the single unassigned payment. Both are free and meet an already touched nonhub leaf, so either can be held as a debt. Choose a winning one as justified below. Start the remaining game on the leaves now, counting all debts blue and promised spokes red. The [virtual completion rule](even_free.md#if-hb-becomes-red) applies since the payments remain protected through the last red spoke. Thus no new interaction, even one at a previously untouched local leaf, has to respect the new permutation.

Compare the board with $g$ paid to the board with $h$ paid. Relabel the **second** board by the listed permutation, in image order, extended by the old partner map elsewhere. All outside occupied links are preserved as a set, and their score contributions cancel. Indeed the only possible contacts from the displayed pattern to other leaves are at endpoints on which the old map is unchanged. The same observation covers additional complete ordinary orbits between $0,1$ and $5,6$.

Prescribe a positive sign at the first redirection, so its source in the first play is red. Link every other common free edge identically. The [test](flagmore.py) checks that the listed discrepancies are exact and that for all possible signs the final linked sum has one two and all other entries zero. For the four rows the two can occur at $0$, $6$ or $0$, $1$, and $0$, respectively. By [the alternative payment argument](allfour.md#comparing-different-fourth-payments), at least one plan gives Bob a nonpositive maximum plus minimum on the leaves. The scores are odd, so this covers the center at one.

Run `python3 -B flagmore.py` to verify the four rows with both values of $x$ and $y$. This is a local extension. It does not assert that a suitable ordinary pair will always be present.
