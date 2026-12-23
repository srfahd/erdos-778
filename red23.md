# The triangle at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves Bob wins after
```text
13/9A 23/14
```
allowing prior splits of rows 0, 1 and 2. A row is the pair of links to 9 and A.

The [reader](red23.cpp) gives each stage by its history after the displayed opening. Use the second string first. The first five stages use four-character entries specifying a red move and the blue answer, followed by ordinary withdrawal of 9 and A. Omit earlier splits and skip red moves already unavailable. These blue answers avoid all links to 9 and A. The other nineteen stages record all splits and specify the pair to withdraw as well. Use [the same withdrawal rules and verification](fork213.md#how-to-read-the-tables) for both types of entry.

The third string gives the remaining red moves. On 24 take 25. On 15 take 16, on 26 take 27, in either order. If 26/27 occurred first, split any listed opening of row 2. On 07 take 08. For 28 see below.

Once both 15/16 and 26/27 have occurred, transfer to [the 25 proof](fork213.md#playing-at-0-1-and-2) just after 23/24, preserving any earlier splits on 0, 1 and 2 and any earlier 07/08. To see the identification, omit the splits and compare
```text
13/9A 23/14 24/25 15/16 26/27
13/9A 14/15 25/16 26/27 23/24
```
The free edges agree, with score vector
```text
2 2 3 1 -1 -1 -1 -1 0 -1 -1
```
in both cases.

## Red 28 before 15

If row 2 already split, take 45. Use the direct threshold-four check on eleven vertices. This includes all 36 combinations of the two orientations of row 2, the three statuses of each of rows 0 and 1 and the presence or absence of 07/08.

Otherwise take 29. Use the six-character stages, recording the prior splits in order 07/08 if present, row 0 and row 1 just before 28/29. Split any listed opening of rows 0 and 1 and use the new stage. On a listed 2A take 45. Exchanging red 28 and red 2A gives exactly the preceding direct check with row 2 split by 2A/29. On the only other listed move, 58 after 24252627191A2829, take 2A and use the corresponding stage with no exceptions.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 red23.cpp -o "$work/check"
"$work/check"
```
One run gave 193 ordinary exits with 9 and A, 626 ordinary exits specifying their pair and 36 direct tests with 1,872,762 open entries, 4,282,433 calls and 456,718 fixed replies.
