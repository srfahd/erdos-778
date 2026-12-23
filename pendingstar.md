# Three more leaf moves after a positive interruption

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). At either [positive interruption](high17.md) with $k=2,3$ on eleven, play a fresh blue spoke as in [the nine-vertex reductions](lowstar.md). The resulting position $R_k$ has center score two, $k$ positive leaves and $k+2$ negative leaves. Each positive or negative leaf has its spoke occupied. Count one or minus one respectively at the leaf. The only other occupied edge is a red edge $01$ joining two positives, bringing them to two each. All $8-2k$ other leaves are fresh. Alice moves next.

**Theorem.** Bob wins if at most three more red moves between leaves occur while any spoke remains free. After the last spoke all play is unrestricted. In particular for the [one-round reduction](oneround.md) this strategy can only fail on plays where Alice interrupts at least four further times after an interruption between positive leaves.

## A property of the ten-leaf proof

[K401](split17.md) has four positive and six negative leaves and one additional red edge $01$ joining positives. Bob's thresholds cover an isolated center of score two. Call a position reached in its verified strategy after one or two further rounds a position of level one or two, allowing arbitrary relabeling preserving signed scores and free edges.

Let $f$ be red between leaves after $01$, with at least one endpoint positive. Respond with any edge $89$ between two negatives missing $f$. This reaches level one. For each of the 42 choices of one more red edge $g$, call a blue edge suitable if it then reaches level two.

* If $f$ meets $01$ at $p$ and $g$ joins $p$ to 8 or 9, the edge from $p$ to the other of 8 and 9 is suitable.
* Otherwise there are at least two suitable edges.

This is a finite property of the existing transcript. Label the positives $0,1,2,3$ and the negatives $4,5,6,7,8,9$. After naming the blue edge $89$, the representatives of $f$ are $02,04,23,24$. The numbers of moves $g$ by number of suitable replies are as follows.

| $f$ | 1 | 2 | 3 | 4 | 6 | 8 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 02 | 2 | 4 | 8 | 12 | 4 | 12 |
| 04 | 2 | 9 | 8 | 12 | 8 | 3 |
| 23 | 0 | 0 | 8 | 8 | 0 | 26 |
| 24 | 0 | 8 | 10 | 12 | 9 | 3 |

## Delayed play

Before $f$ answer every red spoke by a fresh blue one. This can move $R_2$ to $R_3$ and $R_3$ to K401. If $f$ joins a negative leaf to another negative or a fresh leaf, use [the withdrawal to nine](lowstar.md) instead and win without restrictions.

In every other case we can ensure that $f$ has a positive endpoint after all spokes have been played. Indeed either it already has one or it joins two fresh leaves. In that case put their two spokes in a pair. Pair any remaining free spokes arbitrarily. If $f$ already has a positive endpoint simply pair all free spokes arbitrarily. We will split each pair. The center therefore finishes at two and there will be four positive and six negative leaves.

Respond to $f$ with any two already negative leaves off it, called 8 and 9. There are enough since at least four negative leaves are known. This is the level one response whatever the pending signs. On the second leaf move $g$ use the first rule above if applicable. This depends only on the physical endpoints of $f,g,01,89$. Otherwise leave the reply to $g$ pending. Always leave the reply to a third leaf move pending. The replies to be made later need not be named yet.

On a red spoke in an intact pair take its mate. When deferring a reply, or when Alice takes a red mate left to her, open another intact spoke pair if possible. Take one spoke blue and leave the mate red. At each Alice turn the number of such outstanding mates equals the number of pending replies. Both numbers start at zero. Thus when no intact pair remains, all signs are known. Any time Bob would have to open a pair with none available, pay the earliest pending reply instead. At that point there is one more pending reply than outstanding mate, so payment is possible and restores equality. If any reply was delayed the last spoke is red and Bob pays the last reply then. If none was delayed the last spoke is blue. In either case Alice starts the unrestricted continuation.

If $g$ needs payment, choose a suitable edge after seeing all signs. Only the third red move could have taken such an edge, so at least one of the two is available. If this payment occurs before any third move, all spokes must already have been played, by the count. Now a third move, if present, is a legal red move from the resulting level two position. Pay its reply by that strategy. The two leaf moves and replies are thus in the correct turn order after commuting the delayed reply past the distinct third move. No further interruption can occur while paying for the third. The theorem follows.

## Verification

Run the [reader](pendingstar.cpp) in the repository root with assertions enabled and 128-bit integer support.

```sh
work=$(mktemp -d)
gzip -dc certificates/split17/K401.gz > "$work/data"
c++ -O3 -std=c++17 pendingstar.cpp -o "$work/check"
"$work/check" "$work/data"
```

The check unrolls the first two levels, using the [same reader](replay15.cpp) on all continuations. It verifies all 36,507 bytes and 16,856 replies, with 9,583 targets. It retains five and 32 positions at the first two levels. For each candidate reply the program tests isomorphism by matching all ten vertices with identical scores, free degrees and all adjacencies. The four output rows give the table above. The nine-vertex alternative has its [separate check](lowstar.md#verification).
