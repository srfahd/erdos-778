# Changing the third move settles the fifth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game on thirteen](sixlow.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center of $U_5$ scores four. Five leaves score one, five score minus one and two score zero. Exactly the spokes to the ten nonzero leaves have been taken. Bob plays next.

**Bob wins $U_5$.** Take a fresh spoke. Of the 67 replies, [the earlier proof](sixplus.md) covers 37. In the other 30, Alice joins a negative leaf to a positive leaf. Number these two leaves 5 and 7 respectively, the other negatives 0 through 4, the remaining fresh leaf 6 and the other positives 8 through B. The last spoke is still free.

After red 57 use [the first two moves](mixedstart.md). For the histories reaching the [third move](third03.md), retain 03 except in the case labeled $x=3,y=4$ there. The exception involving repeated contacts at 7 is covered by [the separate star strategy](third7.md). In the case $x=3,y=4$ play

~~~text
57/01 13/02 04/07
~~~

in red/blue order. The change to **07** is made before Alice chooses her next move. This avoids the [unresolved continuation with 06 after 03](third0.md). We prove a win here for every continuation after 07.

The result applies to the [spoke line in the marked fifteen](sixlow.md), one of the games in the [reduction for twenty-one](pad18.md) with $m=13$. It covers reaching $U_5$ by that line. Earlier interruptions and other branches of the reduction remain separate.

## The moves

Whenever Alice departs from the following conditions, including any red move after the last instruction on her line, use a finish below. A contact at a specified leaf means any free edge at that leaf.

1. On $0x$ take **12**. On a further contact $2y$ use the next rule.
2. If at least one of 5 and 6 differs from both $x,y$, take the first such $w$ in that order. Play $0w$. On another contact at 0 take $2w$. This ends the instructions on this line.
3. Otherwise $x,y$ are 5 and 6 in some order. Take **23**. On $2z$ take **03**. On another contact at 0 proceed as follows.
   * If $z$ differs from 4 take **24**. On another contact at 2 take **14**.
   * If $z=4$ choose a leaf $w$ among 8 through B that has never been used. Play $0w$. On another contact at 0 take $2w$. On another contact at 2 take $1w$.

The point of 07 is that it reduces the initial positive endpoint of 57 to one while leaving 03 for later. For example after

~~~text
57/01 13/02 04/07 06/12 25/23 24/03 05
~~~

the four leaves 0 through 3 score minus two each and their six mutual edges have all been used. The continuation $08,28,18$ in blue reduces a new leaf 8 to minus two. If the respective red replies all meet 0, 2 and 1, the link 38 is still available. Even when these replies are 09, 29 and 19, raising 9 to four, both 39 and 89 remain free. After blue 38 they can be split without adding anything at 9. The checker verifies the full set of moves, including departures from the example.

## Finishes

All final scores are even. The center finishes at most four since it has just one spoke left after 57. Use the [interleaving rule](adaptive.md#1-a-stronger-game) for splits and concessions. Splitting two edges means ensuring at least one blue. A concession counts the edge as red. Charges at a surviving endpoint are upper bounds, so counting a possible blue there as red is safe.

With Bob to move, use one of the following finishes.

* Take $xy$ and withdraw $x,y$ at a final sum of at most minus six.
* Take an edge at a leaf $v$ and require $v$ to finish at most minus four. Also require a disjoint pair $x,y$ to finish with sum at most zero.

In either case one further disjoint pair may be withdrawn at sum at most zero. Require a ceiling of four on all remaining leaves. A maximum in any pair is covered by its partner. A maximum outside them is at most four and is covered by a score at most minus four, since even scores of sum at most minus six cannot both be at least minus two.

Here are the exact accounting rules. Only edges still free after Bob's move and any previous withdrawals enter each operation.

* **Withdraw a pair.** Concede its internal edge if free, costing two in the sum. Split the two crossings to each common free neighbor. Of the $h$ crossings without a mate, split off arbitrary pairs and concede the last one if necessary. This costs $h$ modulo two in the pair sum. Charge each of the $h$ crossings as red at its other endpoint.
* **Set aside the low leaf.** After treating $x,y$, split the remaining incidences at $v$ in pairs, conceding an odd leftover. Charge every one as red at its other endpoint.
* **Withdraw the additional pair** if requested, using the first rule with the charges already accumulated.

There is one alternative, used only in the second finish without an additional pair. Keep the sum on $x,y$ as one coordinate of the fixed game with ceiling zero. Still concede the internal edge and split crossings to common neighbors. Concede any unmatched crossing to $v$, costing one at each of the sum and $v$. Each other unmatched crossing remains playable, contributing to the sum and to its other endpoint. Set aside $v$ as above. Treating the two leaves as one coordinate is valid because only their sum enters this target.

Throughout, a free last spoke counts at its leaf end just like a crossing to the center, whose own ceiling needs no protection. When still present in the fixed game it is a single move affecting only the coordinate of its leaf, possibly the pair sum.

## Verification

Run the [reader](third07.cpp) with the [list of finishes](third07.txt), assertions enabled and a C++17 compiler supporting unsigned 128-bit integers.

~~~sh
work=$(mktemp -d)
c++ -O3 -std=c++17 third07.cpp -o "$work/read"
"$work/read" < third07.txt
~~~

The reader labels 8 through B in order of first use. These leaves are interchangeable until first used. For two new endpoints use either order. The letter C in the file denotes the center, and lowercase a and b denote leaves ten and eleven. Each line contains the moves after blue 07 through the red move at which a finish is required, then three fields of two characters each without intervening spaces.

* The first field gives the blue move with $v$ first, or `--` to take the pair in blue.
* The second field gives $x,y$.
* The third gives the further pair, `--` for none, or `**` to keep the sum as a coordinate.

The reader checks every legal red move up to the stated renamings and uses each record once. It checks all blue moves and withdrawals. With Alice next the [fixed reader](replay15.cpp) verifies simultaneous ceilings at up to ten coordinates, using the [fixed storage rule](first18.md#verification). Slack is ceiling less charged score. The program checks that the single move determined by parity is exactly the last spoke on every board where it remains.

The 6,423 records are distributed as follows. Depth counts additional blue moves after 07 before the finish. The last column can overlap the blue pair column.

| Depth | Records | Blue pair | Sum as coordinate | Further pair |
| --- | ---: | ---: | ---: | ---: |
| 0 | 28 | 0 | 0 | 28 |
| 1 | 104 | 0 | 2 | 101 |
| 2 | 735 | 0 | 2 | 732 |
| 3 | 2,226 | 1,310 | 61 | 1,561 |
| 4 | 552 | 0 | 2 | 535 |
| 5 | 1,624 | 916 | 126 | 437 |
| 6 | 1,154 | 788 | 82 | 25 |

Our run verified 61,726,691 replies in the fixed games, with 6,819,338 cache misses.
