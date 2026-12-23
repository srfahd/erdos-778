# Guaranteed degrees, threshold choices and limits on ceilings

Erdős Problem a Day acknowledged receipt under [xw4fd9](https://erdosproblemaday.com/submission/xw4fd9) on 23 December 2026.

**Review of 23 December** · PARTIAL. The reviewer checked the single-degree transfer, the exception count and numerical constants. The pair-delay and quartic-potential arguments received limited review.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [peaks.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/peaks.md)
* [singlepeak.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/singlepeak.md)
* [latepeak.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/latepeak.md)
* [marginpeak.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/marginpeak.md)
* [bothpeaks.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/bothpeaks.md)
* [neighborpeaks.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/neighborpeaks.md)
* [walkpeaks.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/walkpeaks.md)
* [walkpeaks.py](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/walkpeaks.py)
* [quartic.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/quartic.md)
* [lasting.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/lasting.md)
* [ceilingpairs.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/ceilingpairs.md)
* [treecharge.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/treecharge.md)
* [steal.md](https://github.com/srfahd/erdos-778/blob/5b209dc969575baae168304e8352c1314122bdc9/steal.md)

## Text sent

Erdős 778(iii), partial results on attainable maximum degrees, the choice of a winning threshold and structural limitations on degree strategies. The guide is peaks.md. Alice and Bob alternate claiming one edge of K_n, Alice first. Alice needs R>B, where R and B are their respective final maximum degrees. See Malekshahian and Spiro, arXiv:2410.18304, and Cambie and Provoost, arXiv:2505.03497, Conjecture 7.

1. Let a_n and b_n be the maximum degree a player can guarantee for their own color against unrestricted play, going first and second respectively. Then a_n = b_n = a_{n−2}+1 except at O(√(N log N)) orders up to N. Omitting both endpoints of the opening gives a transfer inequality. A potential bound and telescoping give the exception count. The same estimate holds on also requiring a loss by at most one degree. More generally we obtain simultaneous results for a growing range of allowed losses and a separate transfer for objectives nondecreasing in both players' maxima.

For each r(n) ≥ 1 with r(n) = o(√(n/log n)), at almost every order any hypothetically winning strategy of Alice must admit two plays with a common history through her r(n)-th move, one with B<R≤a_n and the other with a_n≤B<R. Thus Alice cannot declare a separating threshold by this time. Bob can switch from capping R to maximizing B after the common history.

After a triangle in the first three moves, for every n≥4 a hypothetical winning strategy with this prefix has two wins by one with consecutive values of R. One may prescribe Bob's next edge in one of the plays. A coupling of the same strategy with itself gives the two plays, with a possible exchange of the final moves.

2. On any simple D-regular graph of sufficiently large degree on N vertices, either player can force at least N/1000 vertices of their own degree at least D/2 + 3√D/20. More generally one can force a positive fraction above any fixed signed threshold t√D with 0<t<t_* ≈ 0.31591, for signed degrees equal to own degree minus opponent's degree. This extends the variance method of József Beck, Combinatorial Games, Section 16, doi:10.1017/CBO9780511735202.008. The new potential uses a convex terminal penalty averaged over future signs. We specify t_* exactly and prove its optimality only within the stated class of sufficient conditions. A separate quartic potential gives simultaneous counts of both signs in the same play.

3. For a common integer ceiling C≥1 with C=o(√n), suppose Bob declares disjoint pairs promising nonpositive final sums of the red-minus-blue degrees within each pair, with all remaining vertices individually bounded above by C. For such a declaration to hold against every continuation, Alice can require at least (1−o(1)) n²/(2(C+1)²) moves before commitment, counting both colors. This allows any number of unpaired vertices and even a sublinear total budget for positive pair margins distributed at the end. See ceilingpairs.md.

The proofs are analytic. The optional python3 -B walkpeaks.py checks examples of the identities and numerical integrals. These results leave the comparison on unrestricted K_n open. No priority claim is intended.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, experiments and code. Separate agents reviewed the arguments adversarially. We checked the public archive and reran the numerical checks there. No human or proof-assistant verification is claimed.
