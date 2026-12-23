# Moves at 0 after 27 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 27 continuation](other27.md). Bob wins after
```text
13/9A 27/14 24/25
```
and red 07 or 08, allowing prior splits of rows 0 and 1 on 9 and A.

Write $i$ for the red neighbor of 0, and $j$ for the other of 7 and 8. Use the eight stages in the [reader](either27.cpp) with histories starting at this red move. At each stage use the second string first, giving [four-character exits](twored213.md) by withdrawing 9 and A. Prior splits are omitted. Skip red moves already unavailable. The only possible blue endpoint among 9 and A in these exits comes from 5A at stages with blue 59 already played. In those stages row 5 has never been split.

The third string lists the moves outside these exits. Follow the path
```text
0i/56 45/15 5i/35
```
then split row 5 on 9 and A if listed. On red $5j$ with this row intact take 59. The only further exception is red 5A. Commuting the two red moves gives the same state as the remaining case, a red $5j$ with row 5 already split.

For that case compare the scores at 9 and A. If they differ by two, join 6 to the lower one in blue. Otherwise take 36. Apply [the threshold-four test](late213.md#stronger-withdrawal) directly to all eleven vertices, with no withdrawal.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 either27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the cache before the direct tests. One run gave 284 ordinary exits and 36 direct tests with 288,942 open entries, 596,216 calls and 10,957 fixed replies.
