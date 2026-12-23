# Completing the fresh-neighbor case

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Start after
```text
13/9A 17/14
```
allowing prior splits of rows 0 and 1 on 9 and A. Bob wins from this position. Indeed by [the first reduction](fresh17.md), [24](pair17.md), [27](late27.md), [47](late47.md) and [the moves using 8](among17.md), it suffices to cover the following two paths after this opening, each ending at the red move requiring a reply.
```text
28/15 48
48/15 78
```

Answer 56. The twelve stages of the [reader](last17.cpp) give their histories after the displayed opening. Use the ordinary exits in the second string first. The first ten stages have four-character entries specifying the red move and the blue answer followed by withdrawal of 9 and A. The answers avoid 9 and A. Omit earlier splits and skip red moves already unavailable. The final two stages specify the actual withdrawal pair as well and include all earlier splits, as in [the six-character rule](late213.md).

At each stage a single red move remains outside these exits, listed in the third string. Use the following continuation for those moves.
```text
28/15 48/56 45/25 57/07 78/67
48/15 78/56 45/25 57/07 28/67
```
The two histories give identical red and blue sets. Henceforth use the stages for the first history. Continue
```text
26/23 37/18 27/24 47
```

On 47 encode the prior splits of rows 0 and 1 as ternary digits, row 0 least significant. Zero means intact, one red to 9 and two red to A. At codes 1, 2, 3, 4, 6 and 8 use the answer in `table` at that code, reading two characters per code starting at zero, and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1.

At code 5 exchange 9 and A to get code 7. At codes 0 and 7 take 79. Use the last two stages, with any earlier splits recorded immediately before 47/79. On 29 take 16 and strongly withdraw 0 and 1.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last17.cpp -o "$work/check"
"$work/check"
```
Use the [verification rules](late213.md#verification) for the ordinary and stronger withdrawals. One run gave 388 ordinary withdrawals including 46 specifying the pair, and eight strong withdrawals with 28,627 open entries, 48,905 calls and 9,679 fixed replies.
