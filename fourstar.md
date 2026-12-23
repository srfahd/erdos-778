# A fourth interruption after a positive edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778) and the [positions and first reply](pendingstar.md) at a positive interruption in eleven.

**Theorem.** From either $R_2$ or $R_3$ Bob wins if at most four further red edges between leaves are played while a spoke remains free. Play after the last spoke is unrestricted.

Use the same spoke pairs and responses up to the first red leaf edge $f$. In the [cases of withdrawal](lowstar.md) Bob already wins. Otherwise Bob takes $89$ as before. In each possible assignment of the later spoke signs, the positive leaves can be named $0,1,2,3$ with $01$ the preplayed red edge. The negatives are $4$ through $9$, and $f$ is one of $02,04,23,24$. These names need only be chosen after all signs become known.

## Delaying the replies

Denote the remaining red leaf moves before the spokes fill by $g,h,i$ in order, as far as present. If $f$ meets $01$ at $p$ and $g$ joins $p$ to 8 or 9, pay for $g$ at once by taking the other link from $p$ to 8 or 9. This **urgent** case is recognizable before the signs are known.

Delay all other replies, using the [same rule](pendingstar.md#delayed-play). On a red spoke in an intact pair take its mate. On a deferred reply or on a red mate left to Alice, open a fresh spoke pair in blue if possible, otherwise make a payment. At Alice turns the number of outstanding mates equals the number of delayed payments still due. As soon as any delayed payment must be made, all signs are known. With no payments left after such a move there are also no free spokes. Consequently if a later interruption can still happen, there must be at least one payment left after the current turn.

## What the first three levels allow

Call the positions at level $j$ the games at Alice turns after $j$ full rounds in the verified [K401 transcript](split17.md), up to permutations preserving scores and free edges. The preplayed red $01$ does not count as one of the rounds. At levels one through three the strategy succeeds with no further restrictions on the leaf game. The center finishes at two and is covered.

Suppose four reds $`S=\{01,f,g,h\}`$ and two blues $`B=\{89,t\}`$ are known. Call a free edge $u$ suitable if $`S,B\cup\{u\}`$ reaches level three. Call $t$ robust if a suitable edge exists and one of the following holds.

* There are at least two suitable edges.
* There is just one, $u$. If Alice takes $u$, Bob can instead take some free $v$ and set aside one $x\in S$ so that
  $`(S\setminus\{x\})\cup\{u\},\qquad B\cup\{v\}`$
  reaches level three. The edge $x$ must remain free in this position.

These conditions mean Bob can handle a possible fourth interruption $i$ even if it arrives before the third blue payment. Unless it takes the only suitable edge, pay with a suitable edge missing $i$. Otherwise use the second rule. In either case the position has the scores and free edges of a level three position with a single further legal red move made. Even $01$ may be that red move. The next blue payment is its answer from the verified strategy. This reasoning only reorders moves already known. If Bob pays with no $i$ present, he reaches level three directly. With three payments made and only $f,g,h$ seen, no spokes remain once a delayed payment is made.

The following finite properties are verified below.

1. With only $f$ present, $89$ reaches level one. With $f,g$ there is always a payment $t$ reaching level two, and the prescribed immediate one works in the urgent case.
2. With $f,g,h$ in the urgent case, its immediate $t$ is robust for every legal $h$.
3. Otherwise, barring the following exception, there are at least two free choices of robust $t$. They need not individually have worked at level two, since $h$ is already known when they are used.

In the nonurgent case if Bob must pay with only $f,g$ present, there is then no further interruption and property 1 suffices. If $h$ is already present, use property 3 and choose $t$ avoiding $i$ even if it too is already present. The robustness test then applies. All payments after a fourth interruption can be made without any further interruption by hypothesis.

## Exception

Here $f=02$ or $23$, and $g,h$ are $48,59$ in either order up to relabeling of the negatives preserving the set $`\{8,9\}`$. Two successive payments $68,78$ reach level three. If $i$ is already present before the first of these payments, avoid it by choosing this pair or the symmetric pair $69,79$, interchanging 8 with 9 and 4 with 5.

If $i$ occurs after $68$ and takes the intended payment $78$, take $69,79$ as the two remaining payments. For both $f$ the result with reds $01,f,48,59,78$ and blues $89,68,69,79$ admits the fixed threshold four and target pair $6,9$. The [fixed-target test](replay15.cpp) verifies this directly. In all other cases use the usual strategy from level three. The timing rule always leaves Alice to start the unrestricted continuation.

## Check

The [reader](fourstar.cpp) checks the first three levels as in [the earlier verification](pendingstar.md#verification), with the same test of isomorphism after a preliminary index lookup.

```sh
work=$(mktemp -d)
gzip -dc certificates/split17/K401.gz > "$work/data"
c++ -O3 -std=c++17 fourstar.cpp -o "$work/check"
"$work/check" "$work/data"
```

The check uses all 36,507 bytes, verifying 16,856 responses and 9,583 targets in the transcript. It retains five, 32 and 471 positions at the three levels. The numbers of ordered $(g,h)$ checked in each case are as follows.

| $f$ | Normal | Urgent | Exception |
| --- | ---: | ---: | ---: |
| 02 | 1616 | 80 | 24 |
| 04 | 1640 | 80 | 0 |
| 23 | 1698 | 0 | 24 |
| 24 | 1722 | 0 | 0 |
