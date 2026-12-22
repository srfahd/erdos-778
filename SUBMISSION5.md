# Adaptive strategies for Erdős 778(iii)

Erdős Problem a Day acknowledged receipt under **q8p99j** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/q8p99j) may remain unavailable until a verdict is published.

The form category was partial result. The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here. The earlier [submission on density and fixed pairings](SUBMISSION4.md) is separate.

## Links sent

* [adaptive.md](https://github.com/srfahd/erdos-778/blob/e40579b28b769025e60abfec645e04a6e09b0bad/adaptive.md)
* [check_degree.sh](https://github.com/srfahd/erdos-778/blob/e40579b28b769025e60abfec645e04a6e09b0bad/check_degree.sh)
* [replay_degree.cpp](https://github.com/srfahd/erdos-778/blob/e40579b28b769025e60abfec645e04a6e09b0bad/replay_degree.cpp)
* [make_degree.cpp](https://github.com/srfahd/erdos-778/blob/e40579b28b769025e60abfec645e04a6e09b0bad/make_degree.cpp)
* [README.md](https://github.com/srfahd/erdos-778/blob/e40579b28b769025e60abfec645e04a6e09b0bad/README.md)

## Write-up as sent

This is a partial result on Erdős 778(iii), the maximum-degree game. It follows up ue68sd and is separate from the work on the two clique games. I propose a computer-assisted proof that Bob wins for every order from 4 through 13. The tracker reports previous checks through 8. The proposed extension is 9 through 13. I do not claim a classification for arbitrary order.

Alice starts, each player takes one edge, and Bob wins ties. On a completed board put D = red degree minus blue degree. Bob needs max D + min D at most zero. Define P_m by giving Alice a bonus of two in D at a specified vertex of K_m before the first move. A blue win in P_m gives ordinary blue wins at m, m+2 and m+4. The proof removes vertex pairs with nonpositive signed sum. One outstanding edge lets Bob choose the second pair in response to Alice. The strategy is adaptive both in the opening and on the remaining core.

The six strategy files cover K4, K6 and P5, P7, P8, P9. From the linked revision run sh check_degree.sh with a 64-bit C++17 compiler and gzip. The replay explores all red moves, checks each blue reply, compares whole positions under relabeling and closes branches by a proved single-vertex bound. It needs no minimax search. For P9 it stores 50,535,471 positions and checks 36,863,930 replies. A separate implementation reproduced those counts. The first five small files suffice through 12.

Section 6 proves a limitation on extending the method by an odd number r of exterior pairs, r at least three, with n at least 4r+1. A lemma on alternating choices from a multiset of vectors rules out even adaptive exterior replies under the stated independent bounds. In particular this rules out that specific reduction from 14 to 8. Order 14 itself remains open here. Please check the arguments, certificates and novelty.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents searched for related work, devised the proof and wrote the programs. Separate GPT-6 agents reviewed the arguments adversarially and checked the certificates, including an independent implementation. No human review, formal verification or priority determination claimed.
