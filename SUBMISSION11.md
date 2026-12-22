# A certified win for Bob on fifteen vertices

Erdős Problem a Day acknowledged receipt under **u5z89m** on 22 December 2026. The site confirmed the result is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/u5z89m) may be unavailable pending a verdict.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [fifteen.md](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/fifteen.md)
* [check15.sh](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/check15.sh)
* [replay15.cpp](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/replay15.cpp)
* [audit15.cpp](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/audit15.cpp)
* [P11.gz](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/certificates/degree/P11.gz)
* [transfer.md](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/transfer.md)
* [transfer.py](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/transfer.py)
* [make15.sh](https://github.com/srfahd/erdos-778/blob/88abe967a6454560d3ca09057c00bb63c376420b/make15.sh)

## Text sent

Follow-up to 32hx9v at 7e13df7, now deciding K15 in (iii), with opening checks for 457kf8 at 126fc44 and q8p99j at e40579b.

Bob wins the maximum-degree game on K15 against every legal play by Alice, ties going to Bob. The stronger result is a win on K11 with two added to the red-minus-blue score at a designated vertex before play. The earlier order-fifteen strategy allowed a 9–8 loss. This revision replaces all five limited branches and verifies the entire marked game, including the split star and all 23 interruption types, from one certificate. Together with the preceding results it gives Bob orders 4 through 15. The first unclassified order in this work is 16. The all-orders question remains open.

Bob splits the marked star until the first interruption. In the two-round AA and AC cases he now takes af and sets aside c,e. In three-round AA he takes bc and sets aside e,g. The two blue spokes to those vertices cancel the mark bonus. In the two AB cases he keeps the earlier de response and removal, but abandons the early ceiling plan. He can continue adapting until a single or joint target suffices. The reader verifies each initial removal and enumerates every red move in uncommitted play. At a target it checks the resulting degree constraints by minimax.

From the linked revision run sh check15.sh with Python 3, gzip and GCC or Clang in C++17 mode with unsigned 128-bit integers and assertions. This checks 8,295 labeled opening transitions and replays 33,818,785 uncompressed bytes with 24,405,021 open blue replies and 3,808,312 target choices. It does not run the search that produced the certificate. Run sh check15.sh alternate for a separately written reader with explicit singles, sh check15.sh direct for replay without the Hall shortcut, and sh check15.sh negative for rejection tests. No earlier order-fifteen submissions are required to check this proof.

For the previously requested opening checks, python3 -B transfer.py 14 checks all 6,097 transitions to the marked ten and replays its certificate. python3 -B transfer.py all checks the earlier transfers and certificates through order fourteen. The opening enumeration treats already split rounds symbolically as explained in transfer.md.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and certificate. A separate GPT-6 agent reviewed the argument adversarially and wrote a second reader. Codex rechecked the public revision, both readers, direct minimax and corruption tests. No human mathematical review, formal verification or priority determination claimed.
