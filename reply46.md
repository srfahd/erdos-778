# Bob wins after 46 in the order-seventeen opening

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [opening with blue 14](close17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The notation $ab/cd$ gives a red move followed by a blue answer. All scores are red degree minus blue degree. Bob needs a nonpositive sum of the maximum and minimum final scores.

**Proposition.** After `01/02 13/14 03/23 15/45 46` Bob wins by playing 16. The same holds for every relabeling of this sequence. This is a result on one type of fifth move.

The crucial line is `46/16 17/57 18/12`. Bob spends a turn on 57 before taking 12. He uses the option to change which vertices to withdraw after Alice's next move. For instance after `17/57 12/18` he withdraws 02, 46 and 57. This leaves eleven vertices with the two edges 13 and 18 occupied, scores two at 1, one at 3 and minus one at 8, and all other scores zero. This is a known continuation of the marked eleven after one split round. By contrast, after `17/57 28/12` he withdraws only 46 and 57 at this point, waiting for Alice's next move on the thirteen survivors.

## The strategy table

The [complete table](reply46.txt) starts just after the blue move 16. The labels are the base-seventeen digits 0 through 9 and A through G. Each line starts with a history in blocks of four digits, red then blue. Later blocks are on the survivors of the earlier withdrawals. A line ending with `>` continues at the lines whose histories extend it by one block. The entries in between specify the pairs to withdraw immediately after the final block. A line ending in an equals sign followed by a game label uses the known strategy for that game, with Alice next. At any stage vertices of score zero with no occupied edge in the surviving board can be renamed arbitrarily. This transports the entire strategy below the move.

The withdrawal rules refine the [earlier rules](close17.md#withdrawal-rules). Each surviving score is an upper bound. Decreasing scores preserves the test. Use the [interleaving rule](adaptive.md#1-a-stronger-game) to answer in each split or to pass on a conceded edge. A withdrawn pair must have a nonpositive upper bound on its final sum.

* A token begins with the two vertices to withdraw. For each survivor with both edges to the pair free, split them. This contributes zero to that survivor and to the removed sum. Call a survivor with exactly one such free edge an exception.
* A token with two more digits specifies the endpoints of a pending split. When new, these must be two exceptions. Split their two free edges, preserving the removed sum. Keep this split pending until a later token in the same line withdraws at least one endpoint. If both go together the split contributes zero to their sum too. If just one goes, charge one to its sum and one to the surviving endpoint as separate upper bounds. If neither goes the token repeats the same two digits at the end. There is no pending split left at the end of a line.
* For every remaining exception charge one to the surviving endpoint and one to the sum of the removed pair. If their internal edge is already played, concede all these exceptions. If the internal edge is free and there is no remaining exception, concede the internal edge and add two to the removed sum. If both an internal edge and a remaining exception are free, split the internal edge with one exceptional edge and concede the rest. The split contributes either one or minus one to the removed sum, so the charge of one for that exception already covers it.

After any number of withdrawals fixed in one line every earlier split has either zero contribution to later sums and survivors or is covered by the explicit upper bounds. A new withdrawal involves only free edges not yet assigned to a split or a concession.

## Terminal games and verification

* On thirteen vertices use the ordinary game or [Q13](q13.md) with one red edge.
* On eleven vertices use [P11](fifteen.md), the marked game with two added at a chosen center, or its continuation after one red and one blue spoke, called QX here. The other cases are [Q11](preload.md), with one red edge, and [the two positive leaves with center zero](q13.md#1-two-positive-leaves-and-a-center-of-score-zero), called Z here.
* On nine vertices use [W, M, D, P9 and the one-round continuation of P9](preload.md), the last called P1. Q9 is one preplayed red edge, covered by conceding a second red edge.

Run `python3 -B reply46.py` for the [table reader](reply46.py). It checks 241 lines at 15 nodes, covering 1,391 legal red moves before counting symmetries of earlier moves. All 227 terminal lines match the stated games. The reader uses only the printed table, scores and sets of occupied edges. It does not need the program that found the table. The other cases of the opening and finite proofs can be checked with `python3 -B close17.py`, `python3 -B q13.py`, `sh check15.sh` and `sh check_preload.sh stored`.
