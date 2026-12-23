# A repeated leaf and two remaining lines at eighteen

Erdős Problem a Day acknowledged receipt under [9mmbud](https://erdosproblemaday.com/submission/9mmbud) on 23 December 2026.

**Review of 23 December** · PARTIAL. The one-repeat and order-eighteen table scripts passed. The interruption proofs were not fully reviewed. See the [later result](SUBMISSION21.md) for eighteen.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [README.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/README.md)
* [one_repeat.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/one_repeat.md)
* [odd_free.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/odd_free.md)
* [even_free.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/even_free.md)
* [hub.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/hub.md)
* [hubextra.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/hubextra.md)
* [corner18.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/corner18.md)
* [paths18.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/paths18.md)
* [fourlinks.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/fourlinks.md)
* [reply03.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/reply03.md)
* [reply13.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/reply13.md)
* [early18.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/early18.md)
* [reply48.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/reply48.md)
* [tight.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/tight.md)
* [weakmark.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/weakmark.md)
* [linkmark.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/linkmark.md)
* [replymark13.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/replymark13.md)
* [star12.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/star12.md)
* [switchC.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/switchC.md)
* [extra34.md](https://github.com/srfahd/erdos-778/blob/26c6a6126acb7cd43a7c8c93b5a145592af5a099/extra34.md)

## Text sent

Partial results on Erdős 778(iii), following qgwv5g. Alice and Bob alternate claiming edges of a complete graph and Bob wants his maximum degree to be at least Alice's. The general question and the case of eighteen remain open here.

1. Choose one endpoint x of Alice's first move. Call her edges off x while the star at x is unfinished interruptions. Bob can win in every order n >= 4 if at most one leaf repeats in the interruptions and that leaf occurs at most twice. There is no bound on the number of disjoint interruptions. All subsequent play is unrestricted. In odd orders the repeated leaf may occur arbitrarily many times. In even orders arbitrary repetition is allowed through 2 + floor((n-2)/4) interruptions.

The proofs from seven onward are mathematical. The earlier finite wins cover smaller orders. Bob can repair a captured delayed response by taking two crossed edges in place of the two images. In odd order there may also be two red edges fixed by the partial involution. In linked plays Bob forces the sign of one discrepancy by prescribing a particular opening when stealing a strategy. In even order it can be necessary to compare two different blue payments after the final three leaves. The linked scores then have two largest entries with sum at most two, excluding two strict red wins. See one_repeat.md, odd_free.md, even_free.md, shared.md, hub.md and hubextra.md.

2. A reduction for order eighteen to just two lines of an earlier table. Use the prefix 01/02 13/14 03/23 15/45 46/16 27/78, with each red move followed by its blue reply. Apply the withdrawals 0217 and 78 in reply46two.txt at this node. It would suffice to solve the two continuations on the surviving fourteen vertices with next red move 19 or 49 and Bob to play. Here 9 is fresh. Alternatively one win on W10, the maximum-degree game on ten with two adjacent red edges preplayed and Alice moving again, still suffices.

The earlier table used 24 W10 lines after 46/16 as well as two D10 lines. The three-link proof ending in corner18.md eliminates D10. The four-hole theorem in paths18.md removes all W10 uses outside the 46 branch. The four-link strategy with reply03.md and reply13.md settles every line under 17/57 28/12. Taking 2B directly after 17/57 18 in early18.md solves that entire branch. Answering 48 with 68 and 58 with 78 after 17/57 in reply48.md reduces the remaining cases of that branch to five types, three exact transpositions and a new table. This leaves 2 of the 24 W10 lines.

The new partial results also include an obstruction by successive attacks from tight vertices, sharp thresholds with a triangle missing on nine and a four-clique missing on ten, and 64 of 65 moves in a different approach via a marked triangle with two links. The C++17 and Python instructions are in the linked notes. The computer-assisted positive tests check every red move at each required state, caching complete keys.

3. In the older triangle approach to sixteen, independent of the complete proof for that order in bqfyx6, Bob's revised reply in C covers all but one of the 1,088 ordered pairs of subsequent red moves with unrestricted continuations after each covered history. Red certificates now exclude 22 of 35 blue replies in B and 25 of 33 in D after 03/89. These are partial classifications.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, checked the reductions and repeated computations. The red searches in extra34 have separate verification traversals, with the logs and code reviewed. No human review, formal verification or priority determination claimed.
