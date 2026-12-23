# Three contacts with a blue triangle on thirteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Continue from [the third-round reduction](threebase.md), with the same labels, at

```text
f/01 1x/02 0y
```

where $x,y$ belong to $`W=\{3,\ldots,\mathrm B\}`$. For $f=9\mathrm A$ assume one of them is 3. Here we prove that Bob succeeds in the cases below. When $f=39$ we set aside $x=y=9$ only.

Take **12**. If the next red misses 2 it also misses at least one of 0,1. When it misses 1 take **$2x$** and withdraw 1,2 at sum minus six. Indeed the pair was at minus five, both edges to 0 are blue, and the two edges to $x$ are occupied. Split every other crossing by survivor. When the red misses 0 instead take **$2y$** and withdraw 0,2 in the same way. Split the remaining spokes in twos, conceding a last one if needed. The center finishes at most four, since either five spokes remain at score three or four at score four. On the ten remaining leaves the holes are $f$, the contact left by 0 or 1, and possibly the last red. Use [the four-hole lemma](paths18.md#four-holes), conceding extra edges on fresh endpoints as needed. Three blues suffice for ceiling four, since all starting leaf scores including the spoke allowance are at most one.

Otherwise the last red goes from 2 to $W$. We have a blue triangle on 0,1,2, now all at minus two, each with a single red contact to $W$. Rename the three contacts as $0x,1y,2z$ with $x\le y\le z$. The [reader](trireader.cpp) orders the five fresh leaves by decreasing multiplicity among the three contacts, allowing ties. For $f=9\mathrm A$ do likewise for 9,A and require $x=3$. For $f=39$ do likewise for A,B and omit the triple 999. In particular a pair of equal contacts at a positive with a different third contact is included here. This leaves 12 and 28 representatives respectively. For instance, for 39 and three contacts at A the first blue after the triangle is 3A.

## Records and targets

In the [records](trireader.txt) a history starts with the five characters $fxyz$, followed by moves after the third contact, in order. Vertex names are lower case, including `c` for the center. A record `+uv` plays blue $uv$ and checks every legal next red recursively. To reuse an earlier proof the reader must have finished all of it. Its key stores, up to renaming leaves, every free edge and the leaf scores in the asserted range from $-8$ to 7, with one leading bit, $12\cdot5$ leaf bits including free spokes and 66 edge bits. At each such key the reader checks that the scores sum to four. Indeed they start at $-4+3+3=2$, and Alice has made one more move. Thus the center score follows from the leaf scores even after a further blue at the center.

For a finish Bob plays the indicated blue and [uses withdrawals](finishPP.md). A pair with sum at most zero covers any maximum there. Other vertices have ceiling four. Bob obtains a minimum at most minus four by fixing one score at most minus four or a pair sum at most minus six, since final scores are even.

For an ordinary withdrawal charge a free internal edge of a pair as red. Split both free crossings to any common neighbor. Split the unmatched crossings among themselves, conceding a last one if necessary. Thus they cost the pair their parity, and we charge one at each surviving end. For a single vertex use the same rule with all remaining edges there unmatched. Process successive withdrawals in the stated order, carrying the charges forward. Read letters in the patterns as variables except for the prefixes `p`, `m`, `z`.

* `--xyab` takes $xy$ and withdraws $x,y$ at minus six. In `pxtyab` take $xt$ instead, still withdrawing $x,y$ at minus six.
* `vuxyab` takes $vu$, withdraws $x,y$ at zero and fixes $v$ at minus four.
* In these patterns `ab` withdraws a further pair at zero. The suffix `--` omits this step. In `vuxy**`, after blue $vu$, keep the sum on $x,y$ live at ceiling zero. Concede a free internal edge. Split two free crossings to $v$ or concede a unique one, charging it both to the sum and to $v$. Then fix $v$ at minus four. At each remaining vertex split two free crossings to the pair, retaining a unique one as an edge to the vertex representing its sum.
* `mDxyij` plays $xy$ and uses two pair sums, $x,y$ at most minus six and $i,j$ at most zero. In `zDxtyij` take $xt$ instead. For $D=1,2,3$ respectively keep the first, the second or both sums live.

For these last records treat the two pairs simultaneously. Represent each live sum by a single vertex with the corresponding ceiling. Concede any free internal edge. Split free crossings **between** the pairs in twos, incurring zero in both sums. If one remains, retain it as an edge between the two representatives when both sums are live, and otherwise concede it, charging one to each sum. From either pair to each remaining ordinary vertex, split two free crossings. A unique free crossing is retained as an edge to the representative if the pair sum is live. For a discarded pair handle all such unique crossings by the ordinary rule. This gives a simple board of at most eleven vertices.

Alice plays first on each resulting board. The [fixed recursion](replay15.cpp) verifies the remaining ceilings. Splits, concessions and the verified strategy combine by [interleaving](adaptive.md#1-a-stronger-game).

## Reproduction

In addition to the cited dependencies, run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 trireader.cpp -o "$work/trireader"
"$work/trireader" < trireader.txt
```

Our run gave

```text
40 roots, 59949 visits, 1173 blue choices, 31237 finishes
12244 direct pairs, 17517 other pairs, 29094 nested, 65 one sum, 891 coupled
99503105 replies 10233050 misses
```

The two pair counters refer to `--xyab` and `pxtyab`. The nested count records the optional further withdrawals.
