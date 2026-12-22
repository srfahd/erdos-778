# A marked triangle with two pending links

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed conventions for [Erdős 778(iii)](https://www.erdosproblems.com/778). This position occurs directly in two outstanding lines below 17/57. First we describe a later occurrence in the older 18/12 approach. Consider the prefix

```text
01/02 13/14 03/23 15/45 46/16 17/57 18/12
```

On red 49, 59, 69 or 79, answer 28. Withdraw 28, 46 and 57. Write their sums as X, P and Q, interchanging P and Q so P contains the endpoint of the last red edge other than 9. They are minus four, zero and minus one. Split exterior moves of equal unordered endpoint type except for one representative each of X0, X3, P9 and PQ. Split the last two together. Thus P and Q stay nonpositive and 9 has score at most two.

Relabel the surviving corners 1,0,3 as 0,1,2, and 9 as 3. There are twelve vertices with only the triangle 012 unavailable. Their starting scores are bounded by 2,1,1,2 in order on 0123 and zero elsewhere. Two free links 1X,2X remain. We require that X stay at most minus four and all other scores stay at most three apart from a new pair whose final sum must be nonpositive. This suffices since the pair X has odd scores and so covers a maximum of three. Alice moves next on the 65 moves.

* If she takes either link, take its mate. This gives [the reduced triangle](weakmark.md), with one corner of score zero and the other two of score two.
* For any of the 52 clique moves missing 3, split the two links together and withdraw 3 and an untouched ordinary vertex by taking their edge. As in the reduced triangle the [four-hole lemma](paths18.md#four-holes) suffices.
* On a move joining 3 to an ordinary vertex, name it 4 and answer 03. This wins by the following table.

## The earlier 48 and 58 lines

Stop the displayed prefix immediately after 17/57. On either 48 or 58 answer **29**. Use P and Q as before, with P containing the endpoint of the last red move other than 8. This time withdraw 29 as X. The sums are again zero, minus one and minus four at P, Q and X. Keep one representative each of X0, X3, P8 and PQ, splitting the last two together and pairing all remaining exterior moves of equal type. The current score one at 8 is now bounded by two. With 8 replacing 9 in the relabeling above, the entire resulting position is identical. The [checker](linkmark.py) expands both histories on eighteen. This reduction applies before the extra move of [the original table](reply46two.txt).

## After 34/03

Use the [checked table](linkmark.py) with the same format as the [reduced triangle](weakmark.md). Group A has eight rows for all 61 clique moves up to interchanging 1,2 and permuting the seven ordinary vertices. On either link, name it 1X and take 2X. Group B has eleven rows for the 61 remaining clique moves, permuting the seven ordinary vertices. Here P denotes the sum of the new pair, separate from the earlier withdrawals. Test 507 uses the [forty-move game 0507](corner18.md).

A block +1y reserves five moves 0P, 1P, 1X, XP and 1y. Bob can obtain one blue at each of 1, P and X. If Alice starts with 1X, take XP and split 1P with 1y. Otherwise take 1X and split two remaining moves among 0P, 1P and XP. Concede the leftover move. All these moves are disjoint from the other splits and the test. The [spare move rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices) permits their interleaving.

Run `python3 -B linkmark.py`. This covers 62 of the 65 first moves. The remaining three are 03, 13 and 23 with the new labels. The [follow-up table](replymark13.md) covers 13 and 23. Thus only 03 remains among the 65 moves.
