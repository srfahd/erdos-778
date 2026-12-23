# Red on two initially negative vertices at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves Bob wins after 13/9A and a red move among 3 through 6. This allows a prior split of row 0 on 9 and A.

The vertices 4 through 6 are interchangeable, so take these representatives.

* On 34 take 14 and withdraw 3 and 4. Their scores are one and minus one. Their common edge is occupied and both have used only 0 and 1 among the survivors.
* On 45 take 16 and withdraw 4 and 5. Their scores are both zero. Their common edge is occupied and both have used only 0 among the survivors.

Split the two crossings to each common free neighbor. Both pairs finish with sum zero. Use the [ordinary withdrawal rule](twored213.md) on the nine survivors, representing any earlier split on row 0 by 09/0A after renaming 9 and A.

## Verification

Run the [reader](negative213.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 negative213.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursion](twored213.md#verification). One run gave four ordinary withdrawals with 1,006,415 open entries, 1,670,423 calls and 2,540,593 fixed replies.
