# Changing the answer to 14 after 49

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [eleven-vertex game after 38](after49.md), play
```text
9A/56 57/36 46/35 38/49 14
```

**Bob wins with 13.** This avoids the [two losing continuations](fatal49.md) after 14/39. Together with [the win after the path through 4A](force6A.md), Bob now wins after 38/49 unless the next red move touches 3 or 5. This leaves five representatives.

## The policy

After 14/13 use these rules. On every red move outside the rules Bob has an immediate reply committing to threshold four, as in [the earlier proof](leaves256.md#verification).

* On 39 take 16 and apply the withdrawal below.
* On 23, 34, 37 or 3A take 69. On the next red move at 6 take 39. Every subsequent red move has an immediate reply.

## The withdrawal

After 14/13 39/16 vertices 0 and 6 have scores two and minus three. Their common free neighbors are 7, 8, 9 and A. Split the two links to each of these four neighbors. The only other free edge touching the pair is 26. The pair finishes with sum at most zero.

Use 26 as a one-ended move at 2 in the remaining game on nine vertices. There are 28 moves including this single, Alice next. Bob wins there by [the ordinary withdrawal check](late213.md#verification). Apply [interleaving](joint.md#3-operations-used-in-the-certificate) with the four split pairs.

## Verification

Run the [reader](change14.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 change14.cpp -o "$work/check"
"$work/check"
```

There are 25 stages and 837 immediate replies on eleven vertices. The reduced game uses [the open test](freshrow.md#verification) with thresholds two and four and a rejection check for possible red commitments, which can only discard a candidate strategy. One run gave 3,219,800 open entries, 8,226,603 calls and 788,387 fixed replies including the earlier stages.
