# Bob wins case 334

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the third star stage](lowstar.md) $R_3$ with center 0, positive leaves 1, 2 and 3, negative leaves 4 through 8 and fresh leaves 9 and A. There is already a red edge 12. Suppose Alice now plays 34, joining the third positive to a negative. **Bob wins after blue 9A against all continuations.**

The [fresh pair strategy](freshrow.md) gives the result against 42 of the 44 next moves. The two remaining moves are 13 and 23. Swapping 1 and 2 preserves the position, so it suffices to cover the prefix

```text
34/9A 13/15
```

All subsequent play is unrestricted. Here is the first part of the strategy.

* For 40 of the 42 next red edges Bob replies and withdraws two vertices immediately. On 23 take 35, and on 35 take 36.
* After 23/35 Bob can reply with a withdrawal on all next moves except 25. On 25 take 26.
* After 35/36 he can do the same except on 16 and 23. On these take 17 and 37 respectively.

The [complete table](tree334.txt) continues in the same way. On a given red edge Bob makes a blue move, then either withdraws two vertices or keeps playing on all eleven. Exactly one branch ends its prescribed choices with a direct calculation on eleven. Its prefix after the initial 34/9A is

```text
13/15 23/35 25/26 56/27 17/36 16/18 28/57 78/59 5A/58
```

## Choosing the pair during play

Consider the position after the current blue move. To withdraw $u,v$, reserve a split for each surviving vertex with two available edges to them. Whenever just one of these edges is available, retain it as a single move on the survivor. Write $s$ for the number of such singles. Concede the internal edge $uv$ to Alice if still free. Require
```math
 d_u+d_v+s+2\mathbf1_{uv\text{ free}}\le0.
```
This bounds the final sum on the two removed vertices, even if every single is red. All earlier incidences, of either color, are already in the current scores.

It therefore suffices to keep the sum of the maximum and minimum nonpositive on the nine survivors. The [interleaving rule](adaptive.md#1-a-stronger-game) permits the splits and the concession. The singles may occur independently at several surviving vertices. The [recursion used for the fresh pair](freshrow.md#verification) detects the presence of each from parity. The [reader](tree334.cpp) checks this parity separately against the original eleven-vertex board. On the direct branch the same recursion starts with all eleven vertices and no singles.

## Table and verification

Each line starts with the suffix of the history beginning at the blue move 15. Every ordinary line then has one six-character item per legal red choice. Its first two characters give that red edge and the next two give Bob's reply. The last two name the pair to withdraw, or are `--` for a continuation on eleven. The corresponding child lines are in depth-first order. The sole line ending in `direct` begins a full-board verification.

The reader checks the prefix of each line against moves already played. It checks legality, no repeated red choice, and equality of the listed red choices with the free edges. In the remaining games the reader checks every legal red move and a blue reply until a sufficient objective is verified as in the earlier proof. The keys for nine and eleven vertices cannot coincide, since they pack a leading one and exactly six bits per score and one bit per possible edge. The fixed-margin cache is separate.

Run the following with assertions enabled in the repository root. The first command sequence checks the 42 covered replies, and the second the outstanding branch up to symmetry.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 freshrow.cpp -o "$work/first"
"$work/first"
c++ -O3 -std=c++17 tree334.cpp -o "$work/check"
"$work/check"
```

The second check verified 56 tables, 1,684 withdrawals and one direct continuation. One run recorded 11,616,714 open cache entries including repeated calculations after clearing the cache, 105,908,848 calls and 323,389 fixed replies. The counts include trials during the selection of blue moves. The result is specific to the stated class of the first leaf edge in $R_3$.
