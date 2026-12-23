# Completing the positive interruption at the fourth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position with red 89](fourPP.md) on thirteen vertices for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $c$ scores three and has only $c5,c6,c7$ free. Before counting 89, the five leaves 0 through 4 score minus one and 8 through B score one. Leaves 5,6,7 are fresh. Every final score is even.

**Bob wins this interruption.** Together with the preceding proof this covers any red edge between two positive leaves immediately after Bob takes a fresh spoke in $U_4$. There are two cases left there.

## Both remaining negatives touched

On the first line take **12**. The prefix in red/blue order is
~~~text
89/01 13/02 04/12
~~~
Use the rules below as long as Alice keeps making the indicated contacts. At her first departure, including any red move after the last instruction, switch immediately to a finish.

1. On $2u$, if $u$ is outside 8,9, choose the first $w$ in 5,6 different from $u$. Play $0w$. On any contact at 0 play $2w$. End the line here.
2. On $2u$ with $u$ in 8,9, play $0u$. On $0t$ now choose the first $w$ in 5,6 different from $t$. Play $0w$. On any further contact at 0 play $2w$. End the line here.

For example, after 04/12 the score of 2 is minus three. If Alice plays 34 Bob can take 2A to get the score of 2 to minus four. On red 08 he takes 28 instead. Both replies use the sum on 0,1. In the first case Bob can withdraw 0,1 and in the second he can keep their sum in the remaining comparison.

## Repeated contact at a positive leaf

By interchanging 8 and 9 if necessary the second line is
~~~text
89/01 18/02 08/03
~~~
and the next red meets 8. While Alice keeps playing at 8, Bob responds at 8 using the first available other endpoint in
~~~text
3 2 4 5 6 7 A B
~~~
This keeps the score at 8 at four. It has eight free incidences initially. On the first subsequent red off 8, switch to a finish.

## Finishes

The targets and the treatment of the leaf pairs are as in [the third-move strategy](third07.md#finishes), with one change. **The center stays on the board with ceiling four.** All surviving spokes are ordinary edges to this vertex.

For clarity the choices are as follows. With Bob to play, either take $xy$ in blue and withdraw its endpoints at sum at most minus six, or take an edge at $v$ and require $v$ to finish at most minus four and a disjoint pair $x,y$ to finish with sum at most zero. In either case one more disjoint pair may be withdrawn at sum at most zero. All other scores must finish at most four. Each pair covers any maximum it contains. The low score covering a maximum outside the pairs is guaranteed in the first case too, since two even scores of sum at most minus six cannot both be at least minus two.

Withdraw the first pair before setting aside $v$ if present, then withdraw the optional further pair. At each step consider only edges still free among the current vertices.

* For a withdrawn pair, concede its internal edge if free, costing two in the sum. Split the two crossings to each common free neighbor. Of the $h$ crossings left without a mate, split as many as possible in pairs and concede the leftover if any. This costs $h\bmod2$ in the sum. Charge one to the surviving endpoint of each of the $h$ crossings.
* At $v$ split the remaining incidences in pairs and concede any last one, charging one at each other endpoint.

Alternatively, in the second case with no further pair, keep the sum on $x,y$ as one coordinate with ceiling zero. Still concede any free internal edge and split all common crossings. Concede any unmatched crossing to $v$ for a cost of one both in the sum and at $v$. All other unmatched crossings remain playable as edges from the sum coordinate. Set aside $v$ as before.

Play the fixed game with Alice next. Use [interleaving](adaptive.md#1-a-stronger-game) for the splits and concessions. At a surviving vertex treating a possibly blue edge as red only raises the required protection.

## Verification

Run the [reader](finishPP.cpp) on [the list of finishes](finishPP.txt) with assertions enabled and a C++17 compiler supporting unsigned 128-bit integers.

~~~sh
work=$(mktemp -d)
c++ -O3 -std=c++17 finishPP.cpp -o "$work/check"
"$work/check" < finishPP.txt
~~~

Each line names a history and a finish. The history starts with z for the first prefix and e for the second. It gives the subsequent moves through the red move requiring the finish, smaller endpoint first. The labels a,b denote ten and eleven. The finish uses [the three fields of the earlier list](third07.md#verification).

* The first two characters are the blue edge with $v$ first, or `--` for taking the pair.
* The next two are $x,y$.
* The last two name the further pair, or give `--` for none or `**` to keep the sum in the fixed game.

The reader checks every legal red move specified by the two cases. At a departure already verified up to permutation no new record is needed. Order the twelve leaves by a function of scores and incident edges, breaking ties by label. The key packs a leading one, five bits per leaf for its score and the availability of its spoke, and all 66 leaf-edge bits. Thus 127 bits suffice. At each departure the center score is six minus the number of free spokes, as the reader checks. Every stored key represents a verified win with Bob next.

On up to eleven live coordinates including any sum coordinate the [fixed reader](replay15.cpp) verifies simultaneous ceilings. Slack is ceiling less charged score. The free graph is simple and the reader checks that parity gives no extra single moves before the fixed recursion. Storage uses [complete keys](first18.md#verification).

| Departure | Histories | Records | Pair in blue | Sum retained | Further pair |
| --- | ---: | ---: | ---: | ---: | ---: |
| After 12 | 54 | 14 | 0 | 1 | 12 |
| After Bob's first move at 0 following 12 | 486 | 147 | 0 | 0 | 143 |
| After his second move at 0 following 12 | 756 | 159 | 0 | 0 | 159 |
| After $2w$ on the shorter line | 2,891 | 660 | 401 | 3 | 631 |
| After $2w$ on the longer line | 3,990 | 338 | 212 | 2 | 308 |
| One round at 8 | 440 | 115 | 74 | 2 | 109 |
| Two rounds at 8 | 2,640 | 214 | 204 | 1 | 212 |
| Three rounds at 8 | 10,560 | 321 | 313 | 0 | 317 |
| Four rounds at 8 | 21,120 | 189 | 189 | 0 | 185 |

Across 42,937 histories there are 2,157 records. The last column can overlap the pair-in-blue count. The sum-retained column counts the nine records ending in `**`. Our run on the first prefix checked 126,320,299 fixed replies with 9,894,085 cache misses. The totals over both prefixes were 127,152,412 replies and 9,961,900 misses.
