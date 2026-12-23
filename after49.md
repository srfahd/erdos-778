# A reply to 38 at the second stage

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the two fresh leaves reduction](leaves256.md) play
```text
9A/56 57/36 46/35 38/49
```
in the eleven-vertex game. In particular 49 is blue.

**Reduction.** Up to relabeling, Bob wins under this policy unless one of the following seven histories occurs after 49, ending with a red move.
```text
13   34   37   39   3A   14/39 13/59 15   4A/39 3A/59 5A
```
The second part of the proof gives a further reduction to eighteen specific continuations. A [separate check](fatal49.md) proves that Alice wins the long path starting with 14. Bob must change the policy on the way to it. The [long path starting with 4A](force6A.md) is a win for Bob. [Changing to 14/13](change14.md) handles 14 as well.

## The first choice

Whenever the instructions below do not specify a continuation or a remaining path, Bob has an immediate reply committing to threshold four, as in [the earlier proof](leaves256.md#verification).

* On any red edge missing all of 3, 4 and 5, take 34. This covers 23 choices.
* The remaining 17 choices have eight representatives under $(1\ 2)$ and $(3\ 5)(7\ 8)$. Both permutations preserve the scores and free edges **after** 49. Five representatives are the one-edge histories above.
* On 47 take 69. On the next red edge meeting 6 take 39, except on 67 take 59.
* On 14 or 4A take 39. On the next red edge meeting 3 take 59. This gives the two longer exceptions above.

Thus any play not yet covered either meets a low vertex 3 or 5 immediately after 49, or is one of the two indicated paths. This argument allows arbitrary red play.

## A further reduction

Handle the five single moves as follows. Keep the two longer exceptions unchanged. The table gives all the remaining paths after the displayed answer, up to exchanging 1 and 2 whenever the answer and first move avoid both. It records sufficient cases, with no claim that they are inequivalent.

| Red and blue | Remaining red choices |
| --- | --- |
| 13/59 | 15, 25, 45, 5A |
| 34/59 | 15, 45, 58, 5A |
| 37/59 | 45 |
| 39/45 | 15, 58, 59, 5A |
| 3A/59 | 15, 45, 5A |

Every red move missing 5 has an immediate reply. Of those meeting 5 use the following additional rules.

* After 37/59 take 45 on 15, 25, 58 or 5A. If the next red move meets 5 take 39.
* After 13/59 on 58 take 34. On a further red edge touching 4 or 5 take 39.
* After 3A/59 on 58 take 39. On a further red edge touching 6 or 9 take 34.

Again all unlisted moves outside the remaining paths have immediate replies. The table leaves sixteen cases besides the two longer histories.

## Verification

Run the [reader](after49.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 after49.cpp -o "$work/check"
"$work/check"
```
The reader checks the permutation images at the first choice. Each stage lists the legal red moves excluded from immediate commitment. For every other legal red move the reader tries blue replies until [the threshold-four test](freshrow.md#verification) passes. The first reduction uses 41 stages and 1,511 immediate replies. Including the further reduction gives 84 stages and 2,948 immediate replies, with 104,330 fixed replies in one run.
