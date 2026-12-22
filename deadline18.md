# Three blue replies are too early for a direct reduction to W on ten

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Consider either [remaining game](reply46two.md) on eighteen vertices in [Erdős 778(iii)](https://www.erdosproblems.com/778). The common history is

```text
01/02 13/14 03/23 15/45 46/16 17/57 18/12
```

followed by red 89 or 9A. A denotes vertex ten. Bob is next.

**Proposition.** Alice can prevent the following direct reduction to W on ten at every stage from here through Bob's third reply, inclusive. Bob's moves before the reduction are unrestricted. He chooses the stage, the ten core vertices, four disjoint pairs covering the other eight, and the missing edges of the core task.

* With Alice next the task is W with two adjacent preplayed red edges. With Bob next allow any three preplayed red edges containing two adjacent edges. The latter is a position after one further red move in W.
* Every occupied core edge is among the missing edges. Bob may reserve additional free core edges for the exterior to reach the specified missing set.
* The exterior consists of these reservations and every free edge meeting a withdrawn vertex. Its strategy must work independently with Alice opening there, including arbitrary adaptive blue replies. Including the history, each withdrawn pair must have final signed sum at most zero. Each core vertex must have score from history and exterior bounded above by its degree in the missing red graph.

This rules out a method of using W. It neither gives Alice a full win nor rules out a later choice, multiple stages of withdrawal, or replies depending jointly on the core and exterior.

## Alice's moves

When given the turn, Alice joins two untouched vertices. There is only one possible exception. In the 9A case, if Bob uses two untouched vertices on each of his first two replies, only one untouched vertex remains on Alice's second turn here. Join it to an endpoint of Bob's second reply. The fresh endpoint makes this legal. No third move by Alice is required.

## Verification

Record one coordinate per withdrawn pair and one per core vertex. The required upper bounds sum to four if Alice moves next and six if Bob moves next. The scores so far sum to zero or two respectively. The residual bound $h$ therefore has sum four in both cases. The exterior has even size, since the free core and full board both have odd size on Alice's turns and even size on Bob's turns.

As in the [four-unit theorem](slack4.md), a negative bound loses by greedily taking moves at that coordinate. A withdrawn pair with bound zero cannot have a free internal edge. Opening it would spend two units at that coordinate with at most one available in the reply. Hence each withdrawn pair has a touched vertex. Its cost is minus its current sum, and the total cost of the four pairs cannot exceed four.

The [enumerator](deadline18.cpp) goes through every blue move and every choice of such pairs up to permutations of untouched vertices. A blue move uses zero, one or two new labels and pairs are ordered by smaller endpoint. Among labels still untouched after the moves, a partner of a withdrawn vertex may always be the first unused label. This choice is made before enumerating the reserved edges. The script tests every choice of reservations in the core. It rejects a branch early if a vertex still needs more incidences than there are reservations left, or if their total required incidences exceed twice that number.

The code cancels equal exterior types in pairs. This is exact even for the adaptive test by the [cancellation proof](slack4.md#cancellation-and-parity). Before the opening only the four internal types were odd. Each played exterior edge toggles the parity of its type and each reserved core edge adds one occurrence. On the remaining types the verifier recursively tests every opening for some blue reply leaving a feasible child. This uses the recurrence directly, independently of the three-case classification.

| Stage | Last move | 89 positions | 9A positions |
| ---: | --- | ---: | ---: |
| 0 | Given red edge | 1 | 1 |
| 1 | First blue | 41 | 52 |
| 2 | First new red | 41 | 52 |
| 3 | Second blue | 2,699 | 4,083 |
| 4 | Second new red | 2,699 | 4,083 |
| 5 | Third blue | 257,792 | 447,698 |

These counts use only fresh-label symmetry. None admits the stated reduction.

```sh
work=$(mktemp -d)
c++ -O3 -Wall -Wextra -std=c++17 deadline18.cpp -o "$work/check"
"$work/check"
```

A numerical argument from 0 to 5 stops at the indicated stage. The default is 5.
