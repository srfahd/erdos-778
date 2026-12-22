# Arbitrary sets of nine protected vertices in a twelve-vertex game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the twelve-vertex task](outside18.md) common to two exceptional lines at order eighteen in [Erdős 778(iii)](https://www.erdosproblems.com/778). The labels are $0,\ldots,11$ with $p=4$, $q=5$, $t=6$. The six unavailable edges are 01, 03, 13, 14, 45, 16. Alice starts on the 60 remaining edges. The requested blue degrees are three at vertex 1 and four at each other vertex, counting only new edges.

**Proposition.** Choose **any nine** vertices before play. Bob can guarantee all nine of their requested degrees. The strategy is allowed to depend on the chosen set. The goal in [the reduction](outside18.md) requires all twelve simultaneously. Even a proof for every proper subset would not automatically suffice.

## Reduction and check

Ignore moves touching none of the nine and turn every edge with exactly one protected endpoint into a single incidence at that endpoint. At the outset there are at most three such singles at a vertex. Reserve pairs of identical singles as splits and subtract one from the requirement there per split. When a demand is satisfied, remove that vertex and repeat. This is the [degree-bound reduction](cap.md#a-score-bound-in-the-marked-game-of-order-ten). It suffices to beat every red move in the remaining game. Any pass can be implemented by the spare blue edge rule.

The [driver](nineof12.cpp) goes through every twelve-bit mask of population nine. In each game it uses the first nine locations of a ten-vertex array. The last location is inactive. The generator starts each row with three singles and removes missing edges. The checker independently loops over the available neighbors in the original twelve and counts only singles actually present. At each new unsatisfied position it enumerates all calls for a red move, including a possible single at any active vertex. Each reply is decoded by [the cap reader](replay_cap.cpp). The reader reuses a complete checked subtree only when the ordered graph, residual requirements and remaining singles agree. The number of active vertices is determined by the string length, which is the triangular number of the active count. The final stream must be exhausted exactly.

Run `sh check_nineof12.sh` with a C++17 compiler and gzip. With `generate` as its single argument the driver instead regenerates and checks a new stream. The reader does not depend on the search cache.

The [published stream](certificates/degree/nineof12.gz) covers 220 choices of the protected set. It contains 502,710,149 answers over 19,871,651 distinct unsatisfied states counted across all choices, reusing checked states even between different initial masks. The decompressed file has SHA-256 digest `f943f380bd503bc994861bc9a5ec348389161be2c40b04c25b50b88b65c043aa`.
