# A response to 27 at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves consider
```text
13/9A 27/14
```
allowing prior splits of rows 0 and 1 at 9 and A.

**Reduction.** Bob wins unless the next red move is 24, 47, 48 or 78.

On 17 take 15. Interchange the order of the red moves 17 and 27 for comparison. This gives [the 27 continuation](late27.md), with both earlier splits permitted. On 18 take 15 as well. Exchange 7 and 8 and reorder the red moves. This gives [the 28 continuation](among17.md), completed by [the last two paths](last17.md).

On each of the other 38 moves outside the four exceptions take 24 and withdraw 9 and A by [the ordinary rule](twored213.md). Both prior splits are harmless since they remove double links and do not change the sum on 9 and A or any other score. Skip any red move made unavailable.

## Verification

Run the [reader](red27.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 red27.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursion](twored213.md#verification). One run gave 38 exits, 2,365,439 open entries, 5,999,960 calls and 593,399 fixed replies.
