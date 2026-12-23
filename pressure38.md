# Postponing all play on eight vertices after 38

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position left by the two fresh leaves](leaves256.md). The center is 0, the positive leaves are 1 and 2, the negative leaves are 3 through 6 and the other four leaves have free spokes. There is a red edge 12. Play
```text
9A/56 57/36 46/35 38
```
and let Bob move next. Vertices 3, 5 and 6 now score minus two each and each has six free edges, with no free edges between these three vertices.

**Proposition.** Suppose Bob always plays at one of these three vertices while any such move is available. Alice wins even if she must answer each such move at the same vertex. Play is unrestricted after those vertices are exhausted.

In particular, a winning policy from this position would have to enter the other eight vertices before exhausting the three low vertices on some play. The proposition makes no claim that such a policy exists.

## The eight-vertex game

Each low vertex finishes at minus two after three rounds there. There are 23 moves left on the other eight vertices, namely all edges on $0,1,2,4,7,8,9,A$ except 01, 02, 04, 12 and 9A. Bob moves first. The reader [pressure38.cpp](pressure38.cpp) enumerates all $20^3$ assignments of three edges of each color at each low vertex. Sort the scores within each pair 12, 78 and 9A, since these swaps preserve the free board. This gives 240 distinct score vectors.

For each vector the reader seeks a strategy for Alice. On every blue move it tries all red replies for an immediate commitment. With Bob to play, try $t$ equal to four, six or eight. Require one vertex to finish at least at $t$ and all others at least at $2-t$. This suffices for a strictly positive sum of the extremes even including the three low scores. The margins for the [fixed reader](replay15.cpp) are the current score minus $t$ at the chosen vertex and the current score plus $t-2$ at the others. Here Bob reduces the margins and Alice increases them. All remaining degree parities are those of the scores, so no additional singles are present at commitment.

If needed, the reader tries up to ten candidate replies recursively for at most three further rounds before requiring a commitment. The cache keeps every remaining edge and every score under a common permutation. The number of remaining moves determines the depth. The reader certifies 218 vectors. A failure of this search has no implication for unrestricted play.

## Choosing the scores

Return to the eighteen moves at the low vertices. For every choice by Bob try responses at the same low vertex until one ensures a certified vector. Each such vertex has an even number of free moves at each blue turn. The order of play at the three vertices is arbitrary. The cache uses a ternary digit per move, distinguishing unplayed, blue and red. This proves that Alice can force one of the certified vectors.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 pressure38.cpp -o "$work/check"
"$work/check"
```
One run used 33,122 open entries on eight vertices, 543,230 entries for the eighteen moves and 69,742 fixed replies.
