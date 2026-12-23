# Other links to 9 and A at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves Bob wins after 13/9A and a red move from 3 through 8 to 9 or A. This allows a prior split of row 0 on 9 and A.

Exchange 9 and A if necessary to name the red endpoint 9. Also permute 4 through 6 and 7 through 8 within their respective groups. Use the three representatives
```text
39/14   49/15   79/14
```
and withdraw 9 and A. They have sum minus one and there is a single unmatched link to the vertex where Alice opened the row. Count that link as a single move at the survivor. Split all other remaining double links. Even if the unmatched link goes red, 9 and A have final sum at most zero. A previous split on row 0 removes exactly one such pair of links with no change to the sum or to any remaining score.

## Verification

Run the [reader](links213.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 links213.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursion](twored213.md#verification). One run gave three ordinary withdrawals with 1,794,953 open entries, 3,240,142 calls and 1,528,999 fixed replies.
