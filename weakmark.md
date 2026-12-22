# A triangle with a mark and one reduced corner

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed conventions for [Erdős 778(iii)](https://www.erdosproblems.com/778). The [spare move rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices) permits a concession to Alice.

**Proposition.** Let Alice play next on twelve vertices with only the triangle 012 unavailable. Give vertices 0,1,3 initial scores two and all others zero. Bob can withdraw two vertices whose final sum is nonpositive and ensure final scores at most three at all ten others. Thus a preexisting withdrawn pair of sum at most minus four in the odd-score game suffices to cover the maximum.

## A small auxiliary game

On ten vertices with only the six edges within 0123 unavailable, Bob moving second can get two blue incidences at 2 and 3 and three everywhere else. This is test 444 below. Split the six edges at 0 in pairs, giving three blue there. The remaining graph on nine vertices lacks only a triangle. Two of its corners need two and one needs three. All other vertices need three. The [direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md) verifies these targets on the 33 moves. It relabels the two reduced corners as 0 and 1 and the other as 2. Run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 weakk9.cpp -o "$work/weakk9"
"$work/weakk9"
python3 -B weakmark.py
```

The [driver](weakk9.cpp) reported verified with 2,745,469 replies and 154,022 cache misses.

## Strategy on twelve

On any of the 52 red moves missing 3, take an edge from 3 to an unused ordinary vertex. Withdraw this pair with sum zero, splitting the two free crossings to every common neighbor. This leaves [four holes of maximum degree at most three](paths18.md#four-holes). All surviving scores are at most the hole degrees, so three blue incidences each suffice.

Use symmetry between 0 and 1 and among ordinary vertices 4 through 11. Answer 03 by 13, 23 by 03 and 34 by 35. After the last reply keep the symmetry between 0 and 1. In every case freely permute the still untouched ordinary vertices. For each of the 61 remaining red choices play the corresponding row of the [checked table](weakmark.py). The three groups have six, six and thirteen rows.

A row gives the first red move, second red move, second blue reply, pair to withdraw, test and images of test vertices in order. Extend the images arbitrarily on the other vertices of the ten. The tests are [12, 15, 24](first18.md), [407](corner18.md) and 444. Reserve the entire test game. Write P for the sum on the new withdrawn pair. Group the other free edges by unordered endpoint type using P and the ten surviving vertices. A two-character block concedes one edge of that type. A four-character block splits the first type with the second. For instance 1PPP splits a crossing at 1 with the internal edge of P, counting twice at P on the latter. Split the remaining edges in pairs of identical type.

The checker confirms that every red orbit has a row, each reserved test edge is free and the remaining multiplicities are nonnegative and even. For each coordinate and pair of split types, it adds the absolute difference of their incidence counts to the upper bound. For a concession it adds the whole incidence count. It then verifies the nonpositive bound at P and the bound three at every other vertex after applying the indicated test.
