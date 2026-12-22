# Withdrawing a fresh pair after the first move on twelve

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two exceptional lines](reply46two.md) in the approach to [Erdős 778(iii)](https://www.erdosproblems.com/778). Have Bob answer 89 or 9A with 2B and use [the exterior splits](outside18.md). In the resulting twelve-vertex graph the labels are again those of [the degree model](embed12.md). In particular the missing edges are 01, 03, 13, 14, 45, 16. The ordinary vertices are 2, 7, 8, 9, A, B **in these new labels**.

**Proposition.** Bob wins in the actual game if Alice plays the conceded edge 47 in the original labels before playing on the reduced graph, or if her first edge there is any of the following.

* Vertex 1 to an ordinary vertex, represented by 12.
* Edge 15.
* Any of vertices 4, 5 or 6 to an ordinary vertex, represented by 24, 25 and 26.
* Any two ordinary vertices, represented by 27.

These cases cover 40 of the 60 possible first moves on twelve. Any number of the prescribed exterior splits can be played before or between these moves.

## Proof

Choose two unused ordinary vertices and rename them A and B. Take AB in blue. On the ten remaining vertices enforce the signed upper bound of three. At A and B enforce a different condition. Every edge from one to a remaining vertex has its mate from the other, so Bob can split these ten pairs. Their contributions cancel both on the remaining vertices and in the sum of the two scores at A and B. That sum is at most minus two from AB. A red maximum on either is covered by the other's blue degree. The earlier removed pairs remain covered and one of their vertices has signed score at most minus three.

On the other ten vertices there are 39 edges before the possible first red move. Bob needs at least two of these in blue at 1 and at least three at each other vertex, since each crossing split supplies one blue incidence. If the concession occurred first, Alice starts on the 39 moves and the [AB verification](tenof12.md) suffices.

Otherwise one edge has already been taken in red and Alice must be allowed to play next on the other 38. This is the extra condition checked here. If the concession is played later, Bob takes a spare blue move, keeping it free in the simulation. The [spare rule](adaptive.md#1-a-stronger-game) also handles exhausted subgames, since all the required upper bounds on scores and sums are preserved by extra blue moves. The argument does not require the two mixed splits from the original reduction to have been played already.

This conclusion concerns victory in the original comparison. The signed sum at A and B need not bound either one individually. It does not show that the full twelve simultaneous degree demands can be met.

## Verification

Run the following on a 64-bit platform, with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DRED_FIRST18 -DFIXED_SLOTS tenof12.cpp -o "$work/first"
"$work/first" 12 15 24
"$work/first" 25 26
"$work/first" 27
```

In this mode the [driver](tenof12.cpp) always omits A and B and plays the specified red edge, reducing both slacks and removing the edge. The recursion is the [direct fixed-target proof](tenof12.md#direct-verification). A fixed array indexes positions by the top 25 bits of their hash, retaining the entire key and one result bit. The leading bit makes a new zero slot ineligible. A hash collision with a different key only causes recomputation. Each test must report `verified`.
