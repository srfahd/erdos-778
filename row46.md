# Two replies to 46 after 17/56

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 17/56 reduction](next215.md) on eleven vertices at stage two. Replace two of the replies to 46 as follows.
```text
17/56 25/36 46/23
17/56 57/36 46/13
```

**Both positions are wins for Bob.** Withdraw 4 and 6. Their internal edge was red. Their current scores are zero and minus two. Split the links from each of 1, 2, 7, 8, 9 and A to the pair. Keep the two remaining links 34 and 45 as single moves at 3 and 5 respectively. The final score sum on 4 and 6 is at most zero, even if both singles are red.

The nine survivors have 30 moves left, counting the two singles. Alice is next. Bob answers each opening of a split by its mate and otherwise uses the verified strategy on the nine. If a withdrawn vertex attains the maximum, its partner is a witness for Bob. Otherwise use the minimum on the nine.

## Verification

Run the [reader](row46.cpp) in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 row46.cpp -o "$work/check"
"$work/check"
```

The reader builds both positions, checks the withdrawal and invokes [the comparison on nine](nines49.md#verification) with a bounded open cache. Each cache entry uses the complete 91-bit open key and two status bits. Hash collisions may evict entries. Reuse requires equality of the complete key. Immediate stopping criteria and the two-pass recursion on all red moves are unchanged. The optional red commitment test can only reject a candidate.

One run gave 22,954,045 open misses, 60,705,305 calls and 2,669,264 fixed replies in total.
