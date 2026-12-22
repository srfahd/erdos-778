# How many immediate spoke replies can a core comparison support?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [independent comparison test](earlylimit.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The opening is red $xy$, blue $b$ on the $m=n-2$ leaves. Alice can play a sequence of early spokes, each answered immediately by a blue spoke. She can stop after any number of these rounds. The core is then completed by alternating colors, starting red after $b$. Allow **any** such completion for which the signed score vector $c$ on the core is nonzero and its decreasing rearrangement is lexicographically at most that of $-c$. Both players then see the completion and play the remaining spokes without restrictions.

**Theorem.** For $M=\binom m2$, the least early budget at which Alice can defeat this test is as follows. That is, for every rule for the immediate blue replies, some allowed core completion after her early sequence gives Alice a forced strict win in the remaining spokes.

| Leaves | Least budget |
| --- | ---: |
| 3 | No such budget |
| 4 | 4 |
| $m\ge5$, $M$ odd | 2 |
| $m\ge5$, $M$ even | 3 |

In the actual game Alice cannot select the blue core moves. This is a sharp limit on what follows from the core comparison alone. It leaves intact the [two-spoke strategy](early2.md), which can defer a response when $M$ is odd.

## 1. Choosing the first two rows

Let $b=01$. Alice attacks row 0 at $x$. If Bob completes that row, attack row 1 at $x$. If both are completed, use the [low scores and positive-row attacks](earlylimit.md#when-both-replies-complete-the-row). The low construction works from $m=5$ because the two specified leaves are exactly the ends of $b$. In even order $m=2k\ge6$ both lie in the first part of size $k$ and can be hit by the matching of $\lceil k/2\rceil$ edges. In odd order $m=2k+1\ge5$ both lie in the larger part of size $k+1$. The positive and zero counts in that table remain unchanged. The positive count is at least two in each case.

## 2. A missed reply

Suppose Bob opens a new row instead of completing the row $u$ just attacked. If $M$ is even Alice immediately completes $u$ in red. After Bob's next spoke she stops the early sequence. There are one or two other leaves whose rows contain only blue spokes so far. Call this set $S$. Alice needs a high core score $t$ at $u$ and at least $2-t$ on $S$, where $t=1$ for even $m$ and $t=2$ for odd $m$. The [original split argument](earlylimit.md#the-first-two-replies) still works with these weaker bounds. The row at $u$ finishes at $t+2$. Even two blue spokes at a leaf of $S$ leave it at least at $-t$, and Alice splits all untouched rows.

If $M$ is odd, **stop the early sequence as soon as Bob misses**. There is only one blue-only row $v$. Use $`S=\{v\}`$ and the same bounds. After the core fills, Alice starts on the spokes. She completes $u$ in red on this first move. Whenever Bob opens another fresh row she takes the mate. If he closes $v$, she then splits the untouched rows as the first player. Thus only $v$ receives two blue spokes. The same strict win follows with at most two early moves.

Here are suitable core completions. The starting bipartite graph and the number of deleted edges are those of [the original proof](earlylimit.md#compatible-core-colorings), with $k=\lfloor m/2\rfloor$. Put both ends of $b$ in the first part $A$ of size $k$, and every member of $S$ outside the ends of $b$ in $B$. Fill the parts arbitrarily. Start with all crossing edges red.

* For even $m\ge8$, delete a matching of $\lceil k/2\rceil$ crossings avoiding $u$ and $S$. There are at most two protected vertices in each part, and $k-2\ge\lceil k/2\rceil$. Each protected vertex has score one.
* For odd $m\ge5$, avoid only $u$ in $A$ and all members of $S$ in $B$. Both parts have at least $k-1\ge\lceil k/2\rceil$ available vertices. The score at $u$ is two. A member of $S$ in $A$ has score at least zero, and one in $B$ has score zero.
* For $m=6$, $M$ is odd. The [seven-edge construction](corefirst.md#a-compatible-core) puts score one on $u$ and the single member $v$ of $S$ and minus one elsewhere, avoiding $b$.

The original degree counts give the required nonzero comparison and the exact number of red core edges.

## 3. Sharpness

The [one-spoke strategy](early.md) wins for every allowed completion under one early move. With $M$ even, the [immediate second reply at the same center](early2.md#even-m) works for every allowed completion under two early moves. These are lower bounds for the test itself.

For three leaves the [two column splits and a single row](corefour.md) work with an arbitrary stopping point. Bob uses them early and continues them after the core, when Alice starts. For four leaves [the same note](corefour.md) gives an attack using four early moves.

For the converse on four leaves use the [finite check](earlysharp.py). With $b=01$ enumerate the seven possible favorable score vectors from the three-edge red graphs avoiding 01. At each stopping point Alice succeeds if **any** one of these vectors gives her a winning continuation by ordinary minimax on the remaining spokes, Bob starting since $M$ is even. If she has budget left she may instead choose an early red spoke whose every blue reply leads to success at the next state with budget reduced by one. The recursion decreases the number of available moves and covers every legal choice. It finds no success with at most three early moves. This also supplies a response rule that ignores interleaved core moves until the core is full, provided the core itself alternates independently.

Run `python3 -B earlysharp.py`. It also checks the thresholds on three and five leaves by the same recursion and 5,978 core constructions on five through 32 leaves.
