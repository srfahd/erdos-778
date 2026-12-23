# Other links to 7 and 8 at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves Bob wins after 13/9A and a red move from 3 through 6 to 7 or 8. This allows a prior split of row 0 on 9 and A.

Exchange 7 and 8 if necessary to name the fresh endpoint 7. Permute 4 through 6 within their group. Use the two representatives
```text
37/17   47/15
```
and withdraw 9 and A. They have sum minus two and identical free links to all other vertices. A previous split on row 0 removes exactly one such pair of links with no change to the sum or to any remaining score.

## Verification

Run the [reader](outer213.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 outer213.cpp -o "$work/check"
"$work/check" 37
"$work/check" 47
```
Use [the earlier recursion](twored213.md#verification). One run gave the following counts.

| Red | Open entries | Calls | Fixed replies |
| --- | ---: | ---: | ---: |
| 37 | 2,086,307 | 4,699,230 | 411,558 |
| 47 | 3,948,738 | 10,207,403 | 646,110 |
