# Both orders involving 68 after 15/16

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the seven prefixes](next215.md) at the second star stage. Bob wins after either of these lines.
```text
17/56 15/16 68/36 46/13
17/56 15/16 36/46 68/14
```

Exchange 3 and 4 in the second line, then commute the last two red moves. This gives the first position with exactly the same scores and free edges. Work from there.

## Policy

On every red move missing 3 there is a direct reply committing to [threshold four](early213.md). On 39 play 67. On 3A do the same, exchanging 9 and A first. After 39/67 a direct reply works against anything missing 6. The table gives all other responses. Histories start immediately after the displayed first line.

| History | Pairs withdrawn in order | Score sums in order | Unmatched links | Moves left |
| --- | --- | --- | --- | ---: |
| 23/26 | 23, 06 | 0, −1 | 08 | 20 |
| 34/25 | 25, 03 | −1, 0 | 26 | 18 |
| 35/26 | 35 | −2 | None | 26 |
| 37/08 | 06, 37 | −1, 0 | 26 | 20 |
| 38/08 | 38 | −1 | 18 | 26 |
| 39/67 26/25 | 25 | 0 | None | 24 |
| 39/67 69/19 | 39 | −1 | 09 | 24 |
| 39/67 6A/19 | 39 | −2 | 09, 69 | 24 |

Each withdrawn pair has its internal edge occupied. At every remaining common free neighbor split the two links by answering either with the other. Keep each unmatched link as a single at the surviving vertex. Every withdrawn pair has nonpositive final sum even if all its unmatched links are red. Splits cancel at their common vertex, including any subsequently withdrawn vertex. Alice moves next on the seven or nine survivors. Bob answers her moves there by the verified strategy. A maximum on the survivors is covered by their minimum, while one in a withdrawn pair is covered by its partner.

## Verification

Run the [reader](row68.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 row68.cpp -o "$work/check"
"$work/check"
```

The reader checks all 33 and 35 direct responses, respectively, and matches the remaining lists to the table and symmetry. It constructs each withdrawal with the original labels and uses [the open recursion](two215.md#verification) on the survivors. The leading bit in the full key separates the two board sizes. One run gave 68 direct responses and eight withdrawals, with 1,084,585 open entries, 2,814,228 calls and 617,228 fixed replies in total.
