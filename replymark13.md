# Playing a marked edge to a corner with a link

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [marked triangle](linkmark.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), in its twelve-vertex labels. Initially only 012 is unavailable in the clique, the scores at 0,1,2,3 are 2,1,1,2 and the score at X is minus four with two links 1X,2X.

**Proposition.** Bob wins after 13 or 23. Thus only 03 remains among the 65 first moves.

## After 13

Interchange 1 and 2 as necessary and answer 13 by 03. On the 63 remaining moves distinguish three cases.

1. If Alice takes a link, take the other. When she takes 1X this is [the reduced triangle](weakmark.md#strategy-on-twelve) after its opening 03/13, with 0 and 1 exchanged. When she takes 2X this is the same strategy after 23/03, with 1 and 2 exchanged. Indeed the link round can be put before the opening without changing any score or occupied edge.
2. On 14 with 4 any of the eight ordinary vertices, take 1X. Use group B of the [checked table](replymark13.py) on the 61 remaining moves including 2X. The eleven rows cover all choices by permuting the seven still unused vertices.
3. Group A covers the other 53 moves by five rows. Permute all eight ordinary vertices.

Read the table as in [the marked triangle](linkmark.md#after-3403), including its five-move auxiliary game for +16. Use [the tests D1, D2 and W9](reply03.md#tests-on-ten) and [0407](corner18.md). In the remaining test K9Y the nine printed labels give the full ordinary board, with two more moves at X. Every edge outside the test is accounted for by the splits and concessions, including every free edge at the omitted tenth vertex.

## Test K9Y

On nine vertices with triangle 012 unavailable and additional links 1X,2X, Alice plays first. Bob can get two blue incidences at 0, three at each of the other eight vertices and one at X. The [driver](k9links.cpp) uses the [direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md) on 35 moves.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 k9links.cpp -o "$work/k9links"
"$work/k9links"
python3 -B replymark13.py
```

With assertions enabled the driver reported verified with 13,500,820 replies and 734,596 cache misses. The checker verifies the score bound at X including this guaranteed blue incidence.
