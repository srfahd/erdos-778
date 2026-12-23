# Quadratic delay for adaptive commitments to small groups

Erdős Problem a Day acknowledged receipt under [vqh3bh](https://erdosproblemaday.com/submission/vqh3bh) on 23 December 2026.

**Review of 23 December** · VERIFIED for the three delay bounds as submitted, excluding the finite branches and side notes.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

The [standalone exposition](vqh3bh.md) was added following the review and includes the proof and complete crossing program.

## Links sent

* [groups.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/groups.md)
* [checkgroups.sh](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/checkgroups.sh)
* [mixedseven.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/mixedseven.md)
* [topcolumns.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/topcolumns.md)
* [rectangles.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/rectangles.md)
* [fourblocks.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/fourblocks.md)
* [fourblocks.cpp](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/fourblocks.cpp)
* [fourthree.cpp](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/fourthree.cpp)
* [smallset.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/smallset.md)
* [treecharge.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/treecharge.md)
* [treegroups.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/treegroups.md)
* [twoloops.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/twoloops.md)
* [spectrum.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/spectrum.md)
* [odddegrees.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/odddegrees.md)
* [baltime.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/baltime.md)
* [extra34.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/extra34.md)
* [allB.py](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/allB.py)
* [upto21.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/upto21.md)
* [onesingle.md](https://github.com/srfahd/erdos-778/blob/a2ab4a63fcdf0c46c706e31d2d7b4bbaaf4440bf/onesingle.md)

## Text sent

Erdős 778(iii), partial result. How long can Alice prevent Bob from committing to a decomposition into small groups?

On the complete graph Alice takes the first edge in red and Bob replies in blue. They alternate single edges to exhaustion. Write d for the red degrees less the blue degrees. Bob needs max d + min d ≤ 0. A commitment fixes disjoint groups of vertices, leaving at most k vertices out. Bob must guarantee a nonpositive final sum on every specified group, against all continuations. He can choose the groups using the history and continue to vary his replies.

For k=o(n), Alice can prevent a commitment compatible with winning the original game for at least (1−o(1)) n²/(196k+672) moves when Bob may mix any sizes from one through seven. For groups of four alone the corresponding lower bound is (1−o(1)) n²/(64(k+3)). Thus for any fixed k even an adaptive choice requires a quadratic number of moves in the worst case. This is a restriction on a class of strategies. It does not decide the unrestricted game.

For pairs alone the stronger bound is (1−o(1)) n²/(8k) for 4≤k=o(n), 2n²/(4+k)² up to the same factor for 1≤k≤3, and n²/8 up to the same factor for k=0. Here the group promises alone suffice, even without requiring a Bob win. This strengthens the superlinear lower bound from my earlier submission 9mr3hg.

The proofs use a bounded-degree red opening on a small set. For pairs a forbidden induced tree gives a charge of two per pair outside that set. Groups of four are quite different, since every crossing and internal block could be split evenly from the very start. We use a local attack on crossings of two untouched groups, with a five-profile reduction checked by backward induction on sixteen moves. We then protect the two lowest vertices in each group while limiting the score loss elsewhere by a potential. A parity argument leaves at most one untouched odd group and reduces the mixture to the case of fours.

The main entry is groups.md. Run sh checkgroups.sh in the repository with Python 3.10+, assertions enabled and a C++17 compiler. The crossing test has 54 cases and 10,914,847 nonterminal states summed over these cases. The supporting tests for the opening, the two-list strategy and the induced tree illustrate mathematical proofs. The linked notes also cover the opposite-score requirement, terminal symmetry and the balanced-block restriction.

Two separate finite developments are included for reference. In the older triangle analysis on sixteen, position B is now fully classified as an Alice win, independently of the already submitted Bob win on the whole board. The 35 possible first replies reduce to 27 representatives with 67,822,238,332 blue choices in the verifying traversals, counting repeated visits. The grouped script checks the opening orbits only. The much longer commands are in extra34.md. For orders twenty and twenty-one, upto21.md and onesingle.md give conditional reductions, with no assertion of a win on either order.

I offer these as research notes and code for review, without a claim of priority. Background on the unrestricted question includes Malekshahian and Spiro, arXiv:2410.18304, and Cambie and Provoost, arXiv:2505.03497, Conjecture 7.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, experiments and code. Separate agents performed adversarial reviews, checked the combinatorial reductions and reproduced finite checks. Long searches were audited without every reviewer rerunning them. No human or formal verification claimed.
