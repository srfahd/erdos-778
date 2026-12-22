# Covering A04 by splitting six edges

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after the delayed splits](mixed18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The labels in this note are on the current twelve vertices, with $X$ the sum coordinate at the earlier pair. In particular 2 and 7 are ordinary vertices.

**Proposition.** The line 89 is covered for 62 of the 64 possible first moves. The two remaining cases are A05 and its image A35. The [line 9A](corner18.md) is already covered in full. Thus a win in the [42-move test A05](mixed18.md#count-and-remaining-games) together with W10 suffices for order eighteen.

Take 27 blue after A04 and split their crossings. By the [mixed reduction](mixed18.md#removing-two-vertices), it suffices to obtain three blue edges at each of the ten vertices and one at $X$. The only six holes are 01, 03, 13, 14, 45, 04. Vertex 4 has exactly six free edges to other vertices of the ten and none to $X$. Split these six into any three pairs. This provides three blue edges at 4. At their other ends we will meet the original demands entirely on the remaining graph.

The nine remaining clique vertices have only a triangle missing. Its corners are precisely the three vertices joined to $X$. The game thus has 36 moves, with Alice next. Bob can guarantee the nine demands of three and the demand of one at $X$, as checked below. Interleave this strategy with the three splits and the earlier exterior replies. The symmetry exchanging 0 and 3 gives A34 as well. If the concession 47 in the original labels was taken before the active game began, use [the separate argument](first18.md) for that case.

## Verification

Run the [driver](isolate18.cpp) with assertions enabled on a 64-bit platform. It renames the corners 0, 1, 2 and the sum coordinate 9. It constructs every free edge and uses [the direct recursion](tenof12.md#direct-verification) with [the fixed array](first18.md#verification).

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 isolate18.cpp -o "$work/isolate"
"$work/isolate"
```

The result must be `verified`. The run with the indicated array size checked 89,276,814 replies at 4,976,238 cache misses.
