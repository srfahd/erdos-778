# General strategies and a lower bound for pair commitments

Erdős Problem a Day acknowledged receipt under [9mr3hg](https://erdosproblemaday.com/submission/9mr3hg) on 23 December 2026.

**Review of 23 December** · PARTIAL. The short checks passed. The general arguments were not audited. [A later bound](SUBMISSION23.md) improves the delay result. See the [priority note](SUBMISSION28.md) about the independent Lean proof of separation by three.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [general.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/general.md)
* [checkgeneral.sh](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/checkgeneral.sh)
* [allfour.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/allfour.md)
* [doublefour_ext.py](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/doublefour_ext.py)
* [fourduo.py](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/fourduo.py)
* [tenmoves.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/tenmoves.md)
* [lastmany.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/lastmany.md)
* [forest.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/forest.md)
* [degreeduel.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/degreeduel.md)
* [earlygap.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/earlygap.md)
* [lastv.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/lastv.md)
* [lastvx.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/lastvx.md)
* [thirdcore.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/thirdcore.md)
* [incidence.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/incidence.md)
* [adaptivecover.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/adaptivecover.md)
* [vectorpairs.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/vectorpairs.md)
* [matchedleaves.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/matchedleaves.md)
* [pairsize.md](https://github.com/srfahd/erdos-778/blob/2450911284938013c9aa743c397c6550044e8f13/pairsize.md)

## Text sent

Erdős 778(iii), partial results for arbitrary orders. Alice plays her first red edge xy. Call a red edge avoiding x and y an interruption if any further edge at x or y is still free. After both centers fill there is no restriction.

Bob wins for every order from four under any one of the following four separate hypotheses. These are separate strategies.

1. There are at most four interruptions.
2. The interruptions form any disjoint union of stars. Neither their centers nor their sizes need to be specified beforehand.
3. The graph of interruptions has maximum degree at most two.
4. Pair up the other vertices in advance with at most one singleton. Between each two pairs the red interruptions form a matching. Both edges of a perfect matching are allowed. Interruptions within pairs or at the possible singleton are unrestricted.

The finite wins at small orders supply the base cases. For the fourth theorem the general argument starts at eight. There is also a one-center version at odd orders from nine. The argument in tenmoves.md delays the cost of red edges joining partners. At the final outstanding spoke it uses two plays of a hypothetical winning strategy. A blue move can be made in either copy when both expect blue. With the four links between two pairs and one spoke in each copy, Blue forces three link types to split, one to be blue twice and both spokes to be red. After cancellation the sum of the signed score vectors has at most one positive entry, at most two. The sum of both comparisons is at most the sum of the two largest entries of that vector. Two strict wins would require at least four.

The four-interruption proof in allfour.md handles a triangle with a pendant edge by choosing the far endpoint of one blue move late and comparing two distinct continuations. It includes a finite table and a separate argument for the last row.

There is also a conditional transfer in the remaining residue. If Alice can win at order m at least seven congruent to three modulo four, Bob wins at order m+3 under the following restriction. After the prescribed two rounds Alice makes at most (m-3)/2 further moves in ordinary rows before the core fills. See earlygap.md for the two more precise events required for defeat, and incidence.md for the residual question. The unconditional lower density remains three quarters.

Finally adaptivecover.md shows a limitation on early withdrawal of pairs. For k=o(sqrt(n/log n)), any winning Bob policy guaranteeing nonpositive final signed sums on disjoint pairs covering all but at most k vertices must allow at least (1/2-o(1)) times n^(3/2) moves in the worst case before commitment. The pairs can be chosen adaptively and the remaining vertices have no individual target.

Start at general.md and run sh checkgeneral.sh with Python 3.10 or later and assertions enabled for the grouped short checks. The index distinguishes illustrative checks from finite proof steps and links the separate instructions for the small orders. This is a set of partial results. The unrestricted all-orders question is still open.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, checked the exceptional continuations and repeated finite tests. The grouped checks were also rerun from the public archive. No human review, formal verification or priority determination claimed.
