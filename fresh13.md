# Two fresh leaves in the marked thirteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [marked thirteen](split17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), the center has a bonus of two. Suppose play begins with $k$ rounds of one red and one blue spoke and Alice then plays an edge joining two fresh leaves. If $k=3$ or $5$, Bob wins against all continuations.

## Removing four leaves

Call a leaf positive or negative according to the color of its spoke. Bob takes the edge between two positive leaves. Withdraw them as a pair, and withdraw two negative leaves as a second pair. The first pair has sum zero. The second has sum minus two, so Bob can concede its internal edge. Both pairs have already played their spokes and neither touches the extra red edge.

For each of the eight surviving leaves, split its two edges to each pair. Split the four edges between the two pairs in any two groups of size two. These 18 splits leave each pair sum unchanged and preserve every remaining score. Use the [spare move rule](adaptive.md#1-a-stronger-game) to interleave the splits and the concession with play in the remaining clique.

The result is the marked nine with $k-2$ split rounds and an extra red edge on two fresh leaves, with Alice next. Label the center 0, the positive leaves first, the negatives next and the fresh leaves last. Using the notation of the [nine-vertex checks](high17.md), the positions and verification counts are

| Rounds on thirteen | Choices for the red interruption | Root | Open replies | Targets | Fixed replies |
| ---: | ---: | --- | ---: | ---: | ---: |
| 3 | 15 | 134 | 26,692,706 | 3,205,162 | 1,607,476 |
| 5 | 1 | 378 | 2,160,236 | 569,093 | 423,631 |

## Verification

Run `sh check_fresh13.sh`. The [reader](replay_preload.cpp) verifies the [two compressed strategies](certificates/split17) directly, using [the order-fifteen rules](fifteen.md#4-checking-the-finite-proof) with the Hall shortcut disabled. Use `sh check_fresh13.sh build` to generate and test new strategies with the [search program](make_preload.cpp). These require C++17 with 128-bit integer support, assertions enabled, and gzip for the stored strategies.

The [one-round reduction](oneround.md) pursues a different strategy, answering the second red spoke without playing another spoke. Neither these two cases nor the [completed star](split17.md) decide the marked thirteen.
