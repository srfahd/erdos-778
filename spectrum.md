# Can Bob force symmetry in the final list of degrees?

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let $d_1\le\cdots\le d_n$ be the sorted final red-minus-blue degrees. Bob wins when $d_1+d_n\le0$. Here we ask him to win **and** to achieve one of two stronger properties. Neither prescribes the pairs before the board fills.

* **Symmetry.** Partition the list into pairs of sum zero and one singleton zero if necessary, except that exactly one pair must sum to two if $\binom n2$ is odd.
* **High scores.** Whenever $d_{n+1-i}>c$, require $d_i+d_{n+1-i}\le0$, with $c=1$ for even $n$ and $c=2$ for odd $n$. Thus all scores above $c$ are covered by distinct opposing scores of at least the same magnitude.

The extra win condition matters. On six vertices $(1,2,2,3,3,5)$ as a list of ordinary red degrees has the required symmetry but is a strict Alice win.

| Order | Bob can win with symmetry | Bob can win covering high scores |
|---|---|---|
| 4 | No | Yes |
| 5 | Yes | Yes |
| 6 | Yes | Yes |
| 7 | Yes | Yes |
| 8 | No | Yes |

[A parity strategy](odddegrees.md) excludes symmetry for every order congruent to four modulo eight, even if Bob is allowed to lose the comparison on the extremes. The tests of high scores do not imply an all-order strategy.

## Characterization by one complement

**Proposition.** Suppose $\binom n2$ is odd. A realizable list of red degrees in this game satisfies symmetry in the sense above if and only if there is a realization with a red edge $uv$ such that exchanging the colors of all other edges preserves the degree list. We can prescribe the label of the edge by relabeling the realization. This test concerns the symmetry of the list alone. The extra win condition can be checked directly from the list.

If an exchange preserves the list, each signed degree $d$ becomes $-d$, with two added at $u$ and at $v$. The sum of squares changes by $8-4(d_u+d_v)$ and must stay constant. Hence $d_u+d_v=2$ and the two scores are swapped. Removing them leaves a list invariant under negation, as required.

Conversely, fix a partition as in the definition and pick any realization. Use ordinary red degrees for the exceptional pair $u,v$, writing them as $p\le q$ with $p+q=n$. It suffices to realize $uv$ in red. Indeed the exchange then swaps their degrees and sends every other degree $a$ to $n-1-a$, preserving the list.

If $uv$ is blue let $A,B$ be the red neighborhoods of $u,v$ and $k=|A\cap B|$. Since their union misses $u,v$, we have $2\le k\le p$. Suppose every two distinct vertices $a\in A,b\in B$ are joined in red. Every common neighbor has red degree at least
```math
 |A\cup B|+1=n-k+1\ge q+1,
```
counting both $u$ and $v$. It cannot be the singleton. Each of the $k$ common neighbors must therefore have a distinct partner of red degree at most $p-2$. All vertices of $A\cup B$ have red degree at least $p$, and only $k-2$ vertices lie outside this union besides $u,v$. This is impossible. Choose a blue $ab$ across the two sets, with $a\ne b$. Replace red $ua,vb$ by $uv,ab$. This preserves every degree and finishes the proof.

## Verification

Run the following with a C++17 compiler in the repository directory. The programs use only the standard library and built-in integer operations.

```sh
tmp=$(mktemp -d)
for n in 4 5 6 7 8; do
    for option in '' -DTAIL; do
        c++ -O3 -std=c++17 -DORDER=$n $option spectrum.cpp -o "$tmp/first" && "$tmp/first"
    done
done
c++ -O3 -std=c++17 spectrum2.cpp -o "$tmp/second" && "$tmp/second"
python3 -B degreesix.py
```

Both programs evaluate the game by backward induction. Bob needs one successful child on his turn. Every child must succeed for Bob on Alice's turn. A state consists of the free graph and the current signed degrees. The number of free edges determines whose turn it is. Each key contains all these data after a permutation, so a match represents the same game. Arbitrary ties when ordering the vertices can only reduce the cache hit rate.

In the [first program](spectrum.cpp), each score plus $n$ fits in four bits. The entire key uses at most $4n+\binom n2\le60$ bits and is nonzero. A table collision replaces an entry and only the full key is used for equality. The default tests symmetry by trying each possible exceptional pair if necessary, sorting the remainder and matching opposite ends. With `-DTAIL` it tests high scores. For eight vertices the two runs have 1,043,853 and 5,623,463 cache misses respectively.

The [independent program](spectrum2.cpp) tests symmetry with a different edge order and no table replacement. It recomputes final degrees from red edges and tests the sorted opposite pairs directly. Indeed, if any partition realizes the prescribed sums, match each vertex to its partner, fixing a singleton. The resulting permutation of scores lies coordinatewise between $-d_i$ and $2-d_i$. Sorting in decreasing order preserves both bounds. Thus opposite sums are zero or two by parity. In odd order the median is even and twice the median is between zero and two, hence it is zero. The total score determines the number of exceptional pairs. Conversely the sorted test gives the required partition. This computation uses 451,922 distinct nonterminal states on eight vertices.

## Complementary boards on six vertices

On $K_6$ keep the first red edge and exchange the two colors on the other fourteen edges. Among the thirteen possible lists of final red degrees, the [labeled calculation](degreesix.py) finds four that both give Bob a win and occur unchanged as a list in at least one such exchange.

```math
 (1,1,3,3,4,4),\quad (1,2,2,3,4,4),\quad
 (1,2,3,3,3,4),\quad (2,2,3,3,3,3).
```

The calculation constructs the lists from all $\binom{14}{7}$ choices and solves the labeled game in 18,957 cached states. Bob can force a list in this family. Thus if we enlarge the outcomes of **any** Alice strategy after the opening by including all boards with the same final sorted degrees and the same red opening, the enlarged family contains two [complementary plays](complement.md) losing for Alice. The forced play itself need only realize the list. The witness for the exchange can be a different board.

This argument uses the full degree lists. Arbitrary permutations of exterior edges need not preserve them. It remains to find a way to control the high scores without demanding exact symmetry of the list.
