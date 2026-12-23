# More replies after 27

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 reduction](red27.md) after
```text
13/9A 27/14
```
allowing prior splits on rows 0 and 1 at 9 and A.

**Reduction.** Up to interchanging two red moves Bob wins except for the following continuations.
```text
24/25   followed by 07, 08, 15, 26, 28, 57 or 58
47/24   followed by 48
```

On 24 take 25. On 47, 48 or 78 take 24. Use the fourteen stages of the [reader](other27.cpp), recording the history after the displayed opening and omitting prior splits. Use the second string first, giving red and blue followed by ordinary withdrawal of 9 and A. These answers avoid all earlier splits, as in [the earlier tables](twored213.md). A few blue answers use 4A, only when 49 is already blue, and before any earlier intervention on 4A. Skip any red move made unavailable. The third string lists the remaining red moves.

After 78/24 on 47 or 48 interchange the order of the last two red moves. This gives 47/24 or 48/24 followed by red 78, covered there. After 48/24 on 47 interchange the red moves to get the second exception above. On 34 after 48/24 take 15 and use the stage with no exceptions.

The remaining cases follow these paths.
```text
47/24 17/45 46/48 34/49 4A/59
48/24 18/45 46/47 34/49 4A/59
48/24 78/45 46/47 34/49 4A/59
```
Before taking 49 name the lower-scoring vertex of 9 and A as 9, breaking a tie arbitrarily and transporting earlier splits. Use the ordinary exits of the corresponding stage. On 4A take 59 as shown. A commitment to threshold four now suffices. The reader checks all six admissible combinations of prior splits per path, recording them before the path begins.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 other27.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursion](twored213.md#verification) for the ordinary withdrawals and [the threshold-four test](freshrow.md#verification) for the three paths. One run gave 526 ordinary withdrawals and 18 direct tests with 2,156,135 open entries, 4,954,612 calls and 594,283 fixed replies.
