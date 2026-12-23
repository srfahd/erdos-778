# Two types of interruption at the fifth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the thirteen-vertex setup](sixlow.md) at $U_5$ in the signed game for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $a$ has score four and there are five positive leaves of score one, five negative leaves of score minus one and two fresh leaves. Bob takes a fresh spoke. Now the center has score three, there are six negative leaves and one fresh leaf $z$ remains.

**Bob wins unless Alice now joins a positive leaf to a negative leaf.** More precisely this strategy and the earlier proofs cover 37 of the 67 legal red moves. The other 30 form one orbit. No loss is asserted in that orbit.

* If Alice takes $az$ use [the six-negative game](sixlow.md).
* On any edge within the six negatives and $z$, take $az$. Both endpoints of the red move now have score zero and both have already played their spoke. Withdraw them without another move, splitting their two edges to each survivor. The center is finished at two. The ten remaining leaves have five signs of each kind with Alice next, exactly [the full marked star on eleven](fifteen.md#2-responding-to-an-interruption).
* On any edge within the five positives and $z$, concede $az$ to red. This gives scores four at the center and one at $z$ before the red leaf edge is counted. On the leaves there are six signs of each kind and one extra red edge joining positives. **Bob plays next.** Use the result below. The [spare move rule](fifteen.md#1-the-comparison-and-the-opening) allows $az$ to be taken at any time.

The second and third cases have 21 and 15 moves respectively. This also covers either sign of the neighbor of $z$ when the red edge is at $z$.

## An extra red edge between positives

In the third case Bob can still secure a pair among the six initially negative leaves with final sum at most minus six and a ceiling of four elsewhere. In the reduced game on the twelve leaves he makes at most five preparatory blue moves, each followed by any red move. He may use an initially positive leaf in these moves only when its current score is at least three. Every preparatory move uses at least one of the negatives.

For the last blue move before withdrawing, join two of the original negatives. Split their remaining crossings exactly as in [the earlier withdrawal](sixlow.md#a-bounded-search-for-the-pair). The test requires pair sum at most minus six including any leftover crossing charged to red. At each survivor also charge one if it has exactly one free crossing. On the free graph of the ten survivors verify the ceiling four with Alice first. As all final scores are even, at least one member of the pair finishes at most minus four, covering every possible maximum outside it. A maximum in the pair is covered by its partner.

## Verification

The [reader](sixplus.cpp) starts with negatives 0 through 5, positives 6 through B and extra red edge 67. Each new position visited with Bob to move reads one line of [the strategy](sixplus.txt). The letters B and F prefix two vertex labels in hexadecimal. B prescribes a preparatory blue move and F the last blue move joining the pair. For B the reader checks every legal red response in increasing order of larger and then smaller endpoint. At depth $d$ before the blue move there must be $64-2d$ such responses. For F the [fixed reader](replay15.cpp) verifies the residual ceilings using [the order-fifteen rules](fifteen.md#3-what-constitutes-a-winning-continuation).

A repeated verified position consumes no line. Choose one ordering of the twelve vertices by current scores, initial classes and used edges. Pack a leading one, five bits per vertex for the class and current score, and the 66 free-edge bits. Thus 127 bits suffice. Check complete keys for equality and record success only after verifying all descendants or the fixed test. The number of free edges fixes the depth. The reader does not rely on the search in the generator.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 sixplus.cpp -o "$work/read"
"$work/read" < sixplus.txt
```

With the supplied file the reader checks 1,064 records and 3,002 red moves. There are 12 preparatory records using a positive leaf. The numbers of distinct withdrawal records at depths two through five are 89, 231, 472 and 221. The fixed verifier checks 54,562,971 replies with 7,689,111 cache misses.

To regenerate a strategy, compile with `-DGENERATE`. This switches the fixed tests to [the search by demands](split_win.cpp) and writes the chosen actions to standard output. The order of ties can change the file. Check any generated file by the first command with its input redirected to that file. Keep assertions enabled and use a C++17 compiler with unsigned 128-bit integers.

```sh
c++ -O3 -std=c++17 -DGENERATE sixplus.cpp -o "$work/generate"
"$work/generate" > "$work/strategy"
"$work/read" < "$work/strategy"
```
