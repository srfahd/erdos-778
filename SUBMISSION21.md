# Complete strategies on eighteen and nineteen vertices

Erdős Problem a Day acknowledged receipt under [yajjvd](https://erdosproblemaday.com/submission/yajjvd) on 23 December 2026.

**Review of 23 December** · PARTIAL. The checks reproduced with Clang and libc++. The reviewer identified eight programs that aborted with GCC 13 and libstdc++ and left coverage for further review.

**Portability update.** All eight failures reproduced here with GCC 13.4. The [tie-breaking rule](chain317.md#verification) now orders moves of equal priority by their endpoints. We kept the three-move search limit. Run `sh checkorder19.sh g++-13 clang++`. The [test](checkorder19.sh) requires each program to complete successfully and compares the full outputs. They matched byte for byte with GCC 13.4 using libstdc++ and Apple Clang 21 using libc++ on arm64 macOS. This fix has not received a new external verdict.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [win19.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/win19.md)
* [check19.sh](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/check19.sh)
* [reduce19.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/reduce19.md)
* [verifyfull19.py](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/verifyfull19.py)
* [stage215.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/stage215.md)
* [split19.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/split19.md)
* [red29.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/red29.md)
* [first78.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/first78.md)
* [audit78.py](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/audit78.py)
* [cross378.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/cross378.md)
* [answer67.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/answer67.md)
* [win18.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/win18.md)
* [branch27.md](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/branch27.md)
* [check18.sh](https://github.com/srfahd/erdos-778/blob/848b3c2b1492401a83931fb0ee1c6e3602e3a2c3/check18.sh)

## Text sent

Erdős 778(iii). Bob wins on K19 and K18. This is a partial result on the all-orders question. Together with the previous results it covers every order from four through nineteen. Alice plays first, one edge per move for each player. Bob can guarantee at least as large a maximum degree as Alice against arbitrary play.

The new proof on nineteen is in win19.md. With signed scores red minus blue, the test is that the maximum plus the minimum be nonpositive. Start 01/02 with red written before blue. The response tables on nineteen have been checked twice, once retaining every label and independently recomputing the allowed splits of crossings. After 01/02 13/14 03/23 15/45 use 12 on both 26 and 46. On 46/12 67, take 24. After 16/12 06/56 07/05, take 24 on either 78 or 89. These branches use pending links and small degree games with prescribed missing edges.

The key remaining auxiliary game has eleven vertices, with spokes 01 through 06 and edge 12 already occupied, scores (2,2,2,-1,-1,-1,-1,0,0,0,0) and Alice to move. Of 48 choices, 22 reduce to nine vertices, four go to the completed third stage, and the remaining 22 have representatives 9A, 17 and 13. Take 56 against either of the first two. On 13 take 9A, allowing Alice to open the two links of a row at 0 or 1 at any earlier time covered by the split policy. The final replies are 14 against both 29 and 78. The checks include all nine prior split patterns at these rows. The strategy can change both the withdrawn pair and the comparison threshold during play.

The separate proof on eighteen in win18.md completes the reduction in submission 9mmbud. The final change is to play 17 after 27 instead of entering the two unsolved lines. In the labels of branch27.md, after 01/02 13/14 03/23 15/45 46/16 27/17, withdraw 02 and 17, retaining four links from the latter pair. This leaves 93 red choices. On a clique move use 35 or 36. If Alice plays the link 47 answer 37. Treat 56, 57, 67 as a group. If she takes any one of these, take a free link and concede the remaining move of the group. Otherwise take 56 and split the links. The 183 terminal cases of this branch reduce to previously proved games on ten or twelve.

The strategy on eighteen lifts the early tables at seventeen by one vertex. It replaces both the 78 and 89 cases after 16/12 06/56 07/05. After 46/16 it retains 70 earlier terminal rows, with five separate continuations replacing whole subtrees before any of the superseded withdrawals. No outcome of W10 or D10 is needed.


Use Python 3.10 or later, gzip and a 64-bit C++17 compiler with unsigned 128-bit integers and assertions enabled. Run sh check19.sh tables and sh check18.sh tables for the quick reductions. For the full checks use sh check19.sh win and sh check18.sh win, or run the groups individually as documented. The proof uses no inference from the failure of a search. These are computer-assisted proofs. The general question for arbitrary order remains open.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, reconstructed the 27 branch on eighteen, checked the full chain on nineteen and independently recomputed the opening tables and late transfers. No human review, formal verification or priority determination claimed.
