# Protecting ten vertices including vertex 1

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two models](embed12.md) of the twelve-vertex game for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** Choose any ten vertices **including vertex 1** before play. Bob can guarantee the ten requested blue degrees. This covers 55 target sets. A strategy may depend on the target set.

It suffices to omit A and B. All ten remaining vertices have two singles and the same six edges are missing as in the original problem. By splitting the two singles at each vertex, the problem becomes a game on 39 edges with demands two at 1 and three elsewhere. Bob plays second.

## Direct verification

The [driver](tenof12.cpp) generates the free graph and the number of singles from the pair to omit. Use the fixed part of [the order-fifteen checker](replay15.cpp) with the Hall shortcut disabled. Use assertions throughout.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra tenof12.cpp -o "$work/ten"
"$work/ten" AB
python3 -B embed12.py
```

Write $s=d-2r$ for slack at a vertex of remaining degree $d$ and residual demand $r$. A red move reduces the slack at each active endpoint by one and a blue move increases it by one. Pairs of identical singles can be split off without changing slack. The remaining single is then determined by the parity of the difference between slack and ordinary degree. A vertex whose slack covers its ordinary degree now needs no blue moves, so its edges become singles at their remaining endpoints.

At every new unsatisfied state with Alice to play the code loops over every red move. For each it must find a blue reply producing a verified state. It may discard replies or states as unsuccessful. This cannot create a false positive. A reply is always required on a red move from such a state, so even a failure due to lack of replies would be harmless. A successful leaf has no active vertices. The number of remaining moves decreases and a cache hit requires equality of a complete key. A leading bit, six bits per slack and one bit per possible edge use at most 106 bits of the 128-bit key. Sorting only permutes vertices. Clearing the cache at 16 million entries only forces recomputation.

The AB verification checks 236,949,513 responses. The separate [nine-row certificate](nineof12.md) applies even without vertex 1. The original task for eighteen requires all twelve bounds simultaneously.
