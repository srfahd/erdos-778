# A pair among six negative leaves

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison](fifteen.md#1-the-comparison-and-the-opening) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider the thirteen-vertex analogue of [the center of score four](high17.md). In $U_k$ the center has score four, $k$ leaves have score one, $k$ have score minus one and the other $12-2k$ are fresh. Only the spokes to nonfresh leaves are occupied. Bob plays next.

**Bob wins $U_6$.** In fact in at most five blue moves, all between the six initially negative leaves, he can select a pair to finish with sum at most $-6$ while every other score finishes at most four.

Here is one route to this case from the marked fifteen $P_{15}$. Let $a$ be marked with two extra points. In [the one-round strategy](oneround.md#p13), after $ab/ac$ and $ad/bd$ withdraw $b,d$ at sum zero. Both have already played their spoke at $a$, so every other common row can be split. A red $ae$ now reaches $U_1$ on thirteen. From there each blue spoke followed by a red spoke in the remaining clique increases $k$ by one. The result below covers the end of this run. Interruptions at earlier stages are separate.

## A bounded search for the pair

In $U_6$ the center is finished. The twelve leaves form a free clique. Write $d$ for current scores and label the initially negative leaves 0 through 5. All final scores are even. At a blue turn look for a free edge $xy$ within those six with $d_x+d_y\le-4$.

Suppose Bob takes this edge. At each surviving leaf $v$ with both $xv,yv$ free, split them. Collect the crossings with no mate and split these arbitrarily in pairs, conceding the last one if needed. Let $s$ count crossings with no mate. Then the final sum on the pair is at most
```math
  d_x+d_y-2+(s\bmod 2)\le -6 .
```
Indeed $d_x+d_y$ and $s$ have the same parity since the internal edge contributes twice and the final scores are even.

If exactly one crossing to $v$ is still free, charge one at $v$ even if that crossing will be blue. The ten survivors must stay at most four. The sufficient bound on further red minus blue incidences in their free graph is therefore
```math
  c_v=4-d_v-\mathbf1_{\{\text{exactly one free crossing to }v\}} .
```
Use a fixed ceiling test with Alice first. Interleave this game with the splits by [the spare-move rule](fifteen.md#1-the-comparison-and-the-opening). At least one of $x,y$ finishes at most minus four by parity. If the maximum is in the pair its partner covers it, and otherwise every score outside the pair, including the center, is at most four.

## Verification

The [reader](sixlow.cpp) tries the withdrawal at each blue turn. If necessary it searches for one more blue edge within the original six, testing **every** legal red choice on the twelve leaves. Only four such preparatory rounds are allowed. A failed trial certifies nothing. A successful one gives the required strategy by induction on the number of preparatory rounds left.

At withdrawal the [fixed reader](replay15.cpp) takes the exact free graph on the ten survivors and slacks $c_v$. Each slack has the parity of the corresponding free degree, as checked at entry. It uses [the fixed-ceiling recursion and Hall's criterion](fifteen.md#3-what-constitutes-a-winning-continuation). The hash table compares full keys, including all slacks and free edge bits.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 sixlow.cpp -o "$work/sixlow"
"$work/sixlow"
```

Keep assertions enabled. The order of ties in `std::sort` may affect the search counts. In our run the counts of final withdrawals in the successful strategy after two, three and four preparatory rounds were respectively 3,883, 12,414 and 30,562. No earlier withdrawals were needed. Including discarded attempts the reader made 323,521 visits and 351,688 tests. The fixed reader checked 45,667,855 responses with 6,105,048 cache misses.
