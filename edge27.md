# The 47 and 48 branch after 27

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 continuation](other27.md). Bob wins after
```text
13/9A 27/14 47/24 48
```
allowing prior splits of rows 0 and 1 on 9 and A. This leaves the seven paths after 24/25.

## The policy

Take 17. Use the fifteen stages in the [reader](edge27.cpp). Stage histories begin with 48/17. The second string gives ordinary exits. Use the four-character rule in [the earlier proof](twored213.md) at the first six stages. These entries withdraw 9 and A, omitting earlier splits and avoiding all blue moves on links to either vertex. Skip unavailable red moves. The remaining stages use [six-character entries](fork213.md#how-to-read-the-tables) recording the withdrawal pair as well and including all splits in the history. The third string lists the remaining red moves. Any strong withdrawal uses [the threshold-four rule](late213.md#stronger-withdrawal) on 0 and 2.

Follow the path
```text
48/17 08/07 28/25 58/68
```
splitting row 0 if listed at the second stage. Then play 26/38 or 38/78. In the rest of the proof omit the four rounds in the display.

After 26/38 on 23 proceed as follows, exchanging 9 and A to represent the split orientations as indicated.
* If both rows have split toward the same red endpoint, name it 9, take 2A and strongly withdraw.
* Otherwise take 29. With just one row split name the red endpoint A. With two splits name the pattern 09/0A 1A/19.

After 38/78 on 26 use the following rules.
* With exactly one split name the red endpoint 9, take 2A and strongly withdraw.
* If both rows have split toward the same red endpoint, name it 9, take 23 and strongly withdraw.
* Otherwise take 29, naming any earlier splits 09/0A 1A/19.

After a blue 29 use the corresponding six-character stage. It records splits on 0 and 1 in order just before 23/29 or 26/29. On red 89 with neither or both rows split take 8A and use the new stage, except that after 26/38 with both rows split use a strong withdrawal instead. For this exception and all remaining moves outside the exits use the four-character entries in `finish` at the end of the reader. These specify red and blue followed by a strong withdrawal. The strings passed to `finish` omit the four rounds as above.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 edge27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification) for the ordinary and stronger withdrawals. One run gave 426 ordinary exits including 223 specifying the pair and 26 stronger withdrawals with 473,931 open entries, 1,006,071 calls and 201,125 fixed replies.
