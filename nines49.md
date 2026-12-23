# Answering 5A after 59 on the 49 line

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 49](after49.md) in the eleven-vertex game. In each of the following two positions Bob wins with **4A**.
```text
9A/56 57/36 46/35 38/49 13/59 5A
9A/56 57/36 46/35 38/49 34/59 5A
```

Withdraw 9 and A. They have scores minus one and one, their common edge has been used and their free neighbors in both cases are 0, 1, 2, 3, 6, 7 and 8. Split the two links to each of these seven vertices by answering either with the other. The withdrawn pair finishes with sum zero. It remains to win on the other nine vertices, with 22 free edges and Alice next.

In particular, together with [the two double withdrawals](double49.md) this leaves only 15 up to exchanging 1 and 2 in the 34/59 row.

## Verification

Run the [reader](nines49.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 nines49.cpp -o "$work/check"
"$work/check"
```

Use [the ordinary withdrawal recursion](change14.md#verification) with one change. Continue searching even if an intermediate score exceeds four. The quick pass still tests previously proved positions and immediate stopping conditions. Otherwise Bob needs a verified reply for each red move. At exhaustion the upper scores used for the test of giving away all remaining moves are the actual final scores. A rejection check for red commitments can only discard a candidate strategy.

One run gave 539,705 open entries, 1,316,853 calls and 39,512 fixed replies for the two positions together.
