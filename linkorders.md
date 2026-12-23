# A partition test on any set of links

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [ten-move comparison](tenmoves.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), with either opening, its order bounds and its hypotheses up to the stop in Section 1. Suppose a loose marked pair $A$ and one promised spoke $S$ remain. The partner map $p$ preserves the free graph among the leaves. Counting $S$ provisionally red, the current leaf vector satisfies $c+p(c)=2\mathbf1_A$.

Take any set $E$ of $k\ge2$ free links from $A$ to other leaves. The links need not fill a block, come in pairs or form a set preserved by $p$. Use the actual links $E$ in copy I and $p(E)$ in copy II. Relabel II by $p$ so that both sets now have the same names, called types.

For each copy write down a loopless directed graph on $E$. An arrow $e\to f$ says that while its spoke is free Alice cannot take $e$ and later $f$ in that copy. The two moves need not be consecutive. The restrictions are on the actual links, so the second graph records orders forbidden on $p(E)$ expressed in common labels. If a pair cannot both be red, include both arrows. The two graphs may omit restrictions. Nothing is required of other moves in this phase or of any move once the last spoke is taken.

**Theorem.** Consider all assignments of the types to I and II for which each part induces an acyclic directed graph in its own copy. Bob wins in either of these situations.

* There is no such assignment.
* Some type always belongs to the same part in every such assignment.

Empty parts are allowed. The test only needs that the indicated orders be impossible until the last spoke. It also works if additional restrictions relate moves in different sets.

## The local game

Use both copies of $E$ and $S$ for a total of $2k+2$ moves. As in [the original scheduling argument](tenmoves.md#3-scheduling-two-complete-plays), Blue starts and either color may use either copy on a turn. In the first case open any link in blue. In the second open the specified type **in the part where red would be forced to use it**.

Before either spoke, answer a red link with its other copy in blue if free. When Red takes the mate of the outstanding blue, open another untouched type in blue. Stop this rule when a spoke is taken or $k-1$ links have been taken in red, whichever happens first. Until then, at each red turn one type has a single blue, the others are split or untouched, and all red link types are distinct. A fresh type exists on every required renewal because fewer than $k-1$ types have yet received red.

If a spoke comes first, close the outstanding type in blue. The remaining links all belong to untouched types. On a red link take its other copy until the other spoke is red. If moves then remain, open a fresh type in blue. Copy red links and renew on a capture as before, ending on the last red link. Thus both spokes are red, one type is blue twice and all others split. This part uses no order restriction.

Otherwise $k-1$ different types have already been red, and precisely two links across the copies remain. There is a unique type $e$ with no red yet. At least one of its copies is free since no type has been taken twice in blue. **Every free copy of $e$ is forbidden in red.** Taking it would assign each type to the copy containing its red link. Red moves within each part must have occurred in reverse order along every arrow, which excludes a directed cycle. This would give an assignment of the stated kind avoiding the opening blue slot, impossible in either case.

If the other free link belongs to an already red type, take that other link in blue now, preventing a duplicate. If both free links are copies of $e$, take either one. In either case Red must take a spoke. Take the last link in blue, forcing the other spoke red. Again one type is blue twice and all others split.

## From the local game to the leaves

The exterior sets of free leaf edges are identical in common coordinates because the local sets agree after relabeling. Follow [the schedule for the two plays](tenmoves.md#3-scheduling-two-complete-plays). At blue turns in both copies, let the local game choose the copy to continue. Mirror exterior red edges in blue on the other board until a local red move occurs. The same completion rules apply. In particular if a copy fills just after blue, the exterior is empty and the local game expects Red on the other copy. Give it a fictitious red move, using its spoke if free. No further orders constrain virtual play there. The spare move argument gives an actual red set contained in the virtual one.

Hence for the type $e$ blue twice the linked final scores satisfy
```math
 u+v\le2\mathbf1_A-2\mathbf1_e.
```
Every type meets $A$ exactly once, so the bound has only one positive entry, a two. The [comparison and center arguments](tenmoves.md#4-comparing-scores) give the result, with the same move counts at the stop.

## A rule on three types

There is a second test which can work even if both parts are possible for every type. Choose three distinct types $0,1,2$ and use only these in the local game. It suffices that

* in I, types 1 and 2 cannot both be red in either order before the spoke, and
* in II, each of the three types forbids at least one successor among the other two before the spoke.

Open I0. Upon the first red link, if it comes before either spoke, at least one other link is now forbidden in its own copy. Indeed in I the first red link must be 1 or 2, and in II the second hypothesis applies. Answer by taking its other copy in blue, or if Red took II0 open an untouched type in I. This leaves a forbidden link in place. If the second red link precedes both spokes, its type is distinct and the forbidden link remains free. Blue takes the other free link, forcing a red spoke, and finishes as above. The early spoke rule is unchanged.

In particular, for identical undirected graphs on both copies a path of length two already suffices. Name its middle vertex 1.

## Examples

* If the restrictions are symmetric in each copy, the test is a 2-SAT problem. Each forbidden pair in I prevents assigning both types to I, and similarly for II. To test whether a type is forced one can try each of its two values. In particular, if the same odd cycle of forbidden pairs occurs in both graphs, no assignment exists.
* If the two graphs each contain the arrows from $i$ to $i+1,i+2,i+4$ modulo seven on seven types, every acyclic part contains at most three of those types. Otherwise choose a source among four of them. Its three out-neighbors form a directed triangle. Thus no assignment is possible, even though no pair needs to be forbidden in both orders.
* Another sufficient test uses just four distinct types $0,1,2,3$ of any shape. If the arrows in I include 02, 13, 23, 32 and those in II include 31, 20, 10, 01, apply the [four-order rule](fourarrows.md). Its proof uses only these order restrictions. As above, the double blue meets $A$ however the types are arranged.

## Check

Run `python3 -B linkorders.py`. The [test](linkorders.py) tries all ordered pairs of loopless directed graphs on three types and all ordered pairs of simple undirected graphs on four types. It builds the possible parts by testing move orders. It then plays the local policy with a fixed choice at ties against every permitted red move whenever the theorem applies.

| Types and graphs | No assignment | Forced type | Terminal histories |
| --- | ---: | ---: | ---: |
| Three, directed | 1 | 288 | 20,257 |
| Four, undirected | 547 | 2,626 | 1,648,513 |
| Five, the same pentagon | 1 | 0 | 4,339 |

The test also plays the three-type rule on every pair of directed graphs meeting its two hypotheses for the given labels. The general argument is independent of these checks.
