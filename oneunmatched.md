# A single unmatched pair of triples

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the four-center theorem](fourinner.md), with four possible defect vertices. Rows are the vertices on the other side. Cancel opposite degree-three rows with identical neighborhoods in the **counts** as far as possible.

**Theorem.** If every degree-four row has initial score zero, at least two positive and two negative degree-three rows remain in these counts.

The numbers remaining with each sign are equal by the zero initial sum on rows. The [matched-triple theorem](matchedmix.md) excludes zero. Suppose one of each sign remains. Take the main board and the two strategies of that proof. Use $s=(n_0,n_1,n_2,n_3,t)$ to count the matched pairs and full rows, and let $i$ and $j$ be the missing columns of the extra positive and negative row respectively. Thus $i\ne j$ and $t$ may now be zero. All these rows are present in the game.

## Screening

Exactly as in the matched proof all center scores $c_k$ lie between minus four and two. The numbers of moves at each column before and after the stubs are added are respectively
```math
 b_k=2\sum_{h\ne k}n_h+t+2-[i=k]-[j=k],\qquad
 d_k=b_k+((c_k-b_k)\bmod 2).
```
For $d_k>0$ the same comparison gives $-d_k\le c_k\le d_k-2$. At $d_k=0$ we need $`c_k\in\{-2,0\}`$.

The [reader](oneunmatched.py) sorts the centers by score, choosing the first available representatives for $i$ then $j$ in tied blocks. Keep both unmatched rows and $u=t\bmod 2$ neutral rows. As before test Bob second for strictness and Bob first for failure to force strictness with minimum at most minus six. Of 230 cases 44 survive. Testing the necessity of the strict outcome with one additional matched pair rules out the excluded columns below in 60 further tests. The table gives restrictions on the missing columns of the **positive** rows including all matched pairs.

| $c$ | Allowed missing columns |
| --- | --- |
| $(-4,-2,2,2)$ or $(-3,-3,2,2)$ | 2, 3 |
| $(-4,-1,1,2)$ or $(-4,0,0,2)$ | 0, 3 |
| $(-4,0,1,1)$ | 0, 1, 2, 3 |

If two columns start at two, Bob first splits the moves at 0 and 1 within each positive or neutral row. Pair the remaining moves in those columns together arbitrarily, and pair the moves separately in each of columns 2 and 3. This is possible by parity. Every negative row finishes at most at two with no pairing requirement. Thus columns 0 and 1 have sum minus six and everything else is at most two, forcing a heavy win.

## The remaining boards

In the other 34 cases write $C=(c_1,c_2,c_3)$. Use the [same lower bound](matchedmix.md#a-necessary-lower-bound-from-bob-first) with the counts of positive rows $p_k=n_k+[i=k]$ in place of $n_k$. The derivation counts positive and full rows only.

Cap the matched counts at eight and $t$ at sixteen or seventeen according to parity. As before, capping preserves the degree and lower bounds. Enumerate these vectors in `minimal`, retaining only those satisfying these necessary conditions for which no single count can be reduced by one, or the neutral count by two, while preserving the conditions. Every admissible vector dominates one such vector by repeated reductions.

For each minimal vector try smaller boards by omitting matched pairs and even numbers of full rows as in [the matched-triple strategy](matchedmix.md#alices-strategy-on-the-smaller-boards). The two extra rows stay. In the first round only, allow Alice also to take column 0 in a negative row. Every blue reply elsewhere is handled by the same departure test, and after a reply at 0 the usual recursive strategy applies. Negative rows cannot finish at four even if Alice starts there, so they introduce no new targets in the three-column finish. Each smaller board on which Alice succeeds is reused for every vector dominating it within the same case.

| $C$ | Cases | Minimal vectors | Successful smaller boards used |
| --- | ---: | ---: | ---: |
| $(-1,1,2)$ | 12 | 268 | 38 |
| $(0,0,2)$ | 8 | 178 | 75 |
| $(0,1,1)$ | 14 | 2,483 | 184 |

All cases therefore contradict the strict second-player guarantee. This proves the theorem.

## Running the checks

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 matchedmix.cpp -o "$work/check"
python3 oneunmatched.py "$work/check"
```
The output begins with `230 44 60 34`, gives the three rows above and ends with `8009 39050077` for the projected tests and C++ cache misses including recomputations.
