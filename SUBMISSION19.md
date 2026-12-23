# Disjoint interruptions at all orders and sharp limits of a core comparison

Erdős Problem a Day acknowledged receipt under [qgwv5g](https://erdosproblemaday.com/submission/qgwv5g) on 22 December 2026.

**Review of 23 December** · PARTIAL. The invariant checks and the odd-order three-interruption search passed. The general involution argument was not audited.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [matching_star.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/matching_star.md)
* [matching_odd.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/matching_odd.md)
* [last_matching.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/last_matching.md)
* [last_matching.py](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/last_matching.py)
* [matching_star.py](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/matching_star.py)
* [matching_odd.py](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/matching_odd.py)
* [three_odd.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/three_odd.md)
* [three_odd.cpp](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/three_odd.cpp)
* [corefirst.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/corefirst.md)
* [early.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/early.md)
* [early2.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/early2.md)
* [earlylimit.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/earlylimit.md)
* [earlysharp.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/earlysharp.md)
* [earlypasses.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/earlypasses.md)
* [earlypasses_extension.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/earlypasses_extension.md)
* [outside18.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/outside18.md)
* [deadline18.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/deadline18.md)
* [slack4.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/slack4.md)
* [nineof12.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/nineof12.md)
* [embed12.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/embed12.md)
* [tenof12.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/tenof12.md)
* [pairbounds.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/pairbounds.md)
* [extra34.md](https://github.com/srfahd/erdos-778/blob/938701879444cdafbbc2d14cd42a6d11bcebae75/extra34.md)

## Text sent

Partial results on Erdős 778(iii), the maximum-degree game, following fnhuu5. The main new result is a strategy for all orders n >= 4 against a matching of interruptions, with no numerical bound. Call x an endpoint of Alice's opening red edge. While a spoke at x remains, a red edge avoiding x is an interruption. If these red edges are disjoint, Bob can win on every such even order. A more general local condition in matching_star.md also permits repeated endpoints in certain plays. Play after the star closes is unrestricted.

The proof in matching_star.md and matching_odd.md builds an involution of the leaves during play. Assignments of opposite spoke colors can remain unresolved within blocks of four vertices. A blue reply to an interruption may have to be delayed until an assignment is fixed. Every possible unpaid image meets a previous red interruption, so Alice cannot take it while the star remains open. There can be arbitrarily many such delayed replies at the terminal comparison. In odd order the ordinary ending depends on the winner of a smaller signed game, by determinacy. The essential last step is last_matching.md. It removes the restriction in matching_odd.md by switching the intended center score from zero to two when the last pair is in danger. Bob then starts on the invariant leaf board. If there are two fixed points, the defect vector has one entry of two, one of minus two and all others zero. Its two largest entries sum to only two. These arguments use no computer search.

For arbitrary interruptions, three_odd.md proves the three-interruption result for every odd n >= 7, complementing the even case submitted earlier. With a different opening Bob may prescribe any disjoint edge as his first reply. He then wins if Alice uses at most two further edges at the original two centers before the clique on all other vertices fills. This holds for every n >= 4. The proof in early2.md uses a delayed second response for odd clique size in edges. With at least five leaves, three early red moves are necessary and sufficient to defeat a test that allows any favorable completion of the clique after an initial block of such moves, even with unrestricted blue replies during the block. The test only uses the comparison of sorted signed scores and a nonzero condition, with the prescribed blue edges respected and the excess blue moves accounted for as in earlypasses.md. This does not give Alice control over the actual clique coloring.

At n = 18, outside18.md reduces two exceptional lines to blue degree demands on twelve vertices. We prove that any ten demands including the one at 1 are achievable together, and any nine without that restriction. The latter has a compressed certificate checked independently over 502,710,149 replies. For each size from six to eleven only two model subsets need be checked. For both exceptional positions, Bob can confine the unique red maximum in any strict red win to a prescribed pair in a specified set of twelve. For two fresh vertices this also forces the opposite extreme on the other vertex and a margin of exactly one. The stronger conclusion for every pair in a set of thirteen in pairbounds.md is conditional. The full twelve-demand task and unrestricted game at eighteen remain open here.

For reproduction, run Python 3 with assertions enabled on matching_star.py, matching_odd.py and last_matching.py for invariant checks. Compile three_odd.cpp with c++ -std=c++17 -O3 and run the executable for the finite check covering odd orders (3,380,403 stored positions). Run corefirst.py, corefour.py, early.py, early2.py, early2pairs.py, earlylimit.py, earlysharp.py and earlypasses_small.py. For the degree reductions run outside18.py, embed12.py, transfer18.py, pairbounds.py, sh check_nineof12.sh and the AB command in tenof12.md (236,949,513 replies). Additional restrictions on immediate reductions and the classification at slack four are in deadline18.md and slack4.md. Optional extra34.md verifies more red wins in a different attempted opening at sixteen. The unconditional blue victories through seventeen use a separate strategy.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, checked the reductions and repeated computations. The red searches in extra34 have separate verification traversals, with the logs and code reviewed. No human review, formal verification or priority determination claimed.
