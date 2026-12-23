# Repeated red contacts with leaf 7

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [third blue move](third03.md) in the marked game of [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Bob wins the first remaining case.** The prefix on the leaves is

~~~text
57/01 17/02 07/03
~~~

and Alice now plays another edge at 7. Charge the last spoke $a6$ to Alice. This gives a center of score four and six leaves of each sign before counting the leaf moves. As usual the [spare rule](adaptive.md#1-a-stronger-game) allows this concession and all the splits below. The simulation includes only leaf moves.

Each time Alice plays at 7, answer there choosing the first available other endpoint in the list

~~~text
3 2 4 6 8 9 A B
~~~

until her first move off 7. There are eight edges at 7 still available after the displayed prefix. These replies maintain its score at four. On the first departure the [checker](third7.cpp) finds one of two finishes.

* Take a blue edge at a leaf $v$ and set aside $v$ and a disjoint pair $x,y$. Require the pair sum at most zero and the score of $v$ at most minus four.
* Take $xy$ in blue and set aside the pair $x,y$ of sum at most minus six.

In both cases concede the internal edge of the pair if free. Split its two free edges to each common free neighbor, pair the unmatched crossings and concede any last one. Charge each unmatched crossing as red at its surviving end, including $v$ when applicable. In the first case then split the remaining incidences of $v$ in pairs, conceding a possible last one, and charge each of these edges as red at its other endpoint. The tests on the pair sum and on $v$ include these costs.

Require a ceiling of four on the remaining nine or ten vertices with Alice next. This suffices since all final scores are even. A maximum in the pair is covered by its sum and a maximum outside is covered by a score at most minus four.

## Verification

Run the checker with assertions enabled.

~~~sh
work=$(mktemp -d)
c++ -O3 -std=c++17 third7.cpp -o "$work/check"
"$work/check"
~~~

The reader enumerates the real moves at 7, including every initial choice there, and all 52 possible departures at each depth. It checks the prescribed splits by their charges, then calls the [direct fixed recursion](replay15.cpp) with slack equal to four minus charged score. It uses no search beyond the blue answer to a departure before switching to these fixed targets.

| Further rounds at 7 | Histories | Departures | Pair alone used |
| ---: | ---: | ---: | ---: |
| 1 | 8 | 416 | 5 |
| 2 | 48 | 2,496 | 0 |
| 3 | 192 | 9,984 | 240 |
| 4 | 384 | 19,968 | 0 |

Our run verified 33,919,881 replies with 1,550,119 cache misses.
