# Review request on the five-step exclusion for odd orders

**Sent on 23 December 2026 at 16:52 UTC.** Following the suggestion in [the review of 4xv7mx](https://erdosproblemaday.com/submission/4xv7mx), the author requested review of just [the five-step theorem](gapfive.md) by email using the address offered by the form. The message included the first four links below, the statement for every odd starting order at least three, the use of Perez-Valseca’s theorem, the six test counts and AI disclosure. Sending was confirmed. No verdict is implied. The other results in the earlier draft below were outside this request.

## Earlier form attempt

The submission form declined this partial result on 23 December 2026 because it had reached its daily intake cap. No submission reference was issued for that attempt. The proposed public attribution is Fahd AfwAllah. The contact address is omitted from this public record.

## Links from the earlier draft

* [gapfive.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/gapfive.md)
* [gapfive.py](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/gapfive.py)
* [Sharp.lean#L36-L40](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/Star/Sharp.lean#L36-L40)
* [README.md](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/README.md)
* [forcedpairs.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/forcedpairs.md)
* [pairkernel.py](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/pairkernel.py)
* [reserve.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/reserve.md)
* [exactpairs.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/exactpairs.md)
* [latepairs.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/latepairs.md)
* [columnmix.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columnmix.md)
* [columnbatch.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columnbatch.md)
* [columnbatch.py](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columnbatch.py)
* [columnexact.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columnexact.md)
* [columnheat.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columnheat.md)
* [columncheck.py](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/columncheck.py)
* [interlace.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/interlace.md)
* [reserveneg.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/reserveneg.md)
* [oneexcess.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/oneexcess.md)
* [descent.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/descent.md)
* [u4.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/u4.md)
* [checku4.sh](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/checku4.sh)
* [vqh3bh.md](https://github.com/srfahd/erdos-778/blob/473e0a312d9a1aecd42173f784b262619a614df1/vqh3bh.md)

## Original form text

Erdős 778(iii), partial results. The main claim for review is the five-step exclusion in gapfive.md, a short argument using a previous reader's theorem. For every odd m ≥ 3, if Alice wins the maximum-degree game at m, Bob wins at m+5. This leaves the general winner open and does not increase the known lower density bound by itself.

The earlier version (4xv7mx) covered m ≡ 1 mod 4. In the new residue apply Alejandro Perez-Valseca's star_strong_iff, in the linked Lean project for qy6jze. It gives a strict winning strategy that simultaneously forces 2D ≥ m+2, where D is the winner's maximum degree. When m is odd, 2D−(m−1) is even and therefore at least four. After reversing colors on the smaller board, that is precisely the height needed for the previous exterior strategy. All its splits use only odd parity. At m=3 use the known result at eight. The earlier separation result c7w2e4 was a second proof, as your review noted, and the repository now credits qy6jze explicitly. Run python3 -B gapfive.py, which now also checks 2,024, 8,280 and 23,408 histories at 7, 11 and 15. The proof does not depend on these tests.

A separate result in forcedpairs.md characterizes a restricted class of strategies for all initial color counts. After a blue move choose an even number k of exterior vertices. Each surviving core vertex has a row of links to them. Require every row to finish with nonpositive red-minus-blue score and require the sum of maximum and minimum on the exterior alone to be nonpositive. If sufficiently many rows are untouched, this is possible exactly when one fixed pairing of exterior vertices can be protected simultaneously with the remaining rows after removing all untouched rows. The explicit threshold is k(17D+10k+17w+4)+4, where D bounds the absolute initial exterior scores and w is the positive part of the excess of red edges in the core. The test for each proposed pairing reduces to at most 3w vertices and 2w²+w edges. For w=2 one round of lookahead after the preliminary tests suffices. Run python3 -B pairkernel.py. The main equivalence is analytic. It applies to the specified row and exterior guarantees only.

The related notes and column checks are supporting material. In particular interlace.md gives the exact eventual value for arbitrary real initial scores when red can interleave rows and blue must answer in the same row. The largest sum obtained by matching the ordered extremes is the minimax value. Separately, u4.md settles the fourth spoke round of one reduction towards order 21, leaving earlier interruptions open. To keep review manageable, these ancillary items do not need a separate verdict. The last link is the standalone presentation of the three bounds in vqh3bh with its code included, as suggested by the reviewer.

## AI disclosure

OpenAI Codex (GPT-6) and its agents developed and adversarially reviewed the new arguments and code. I used Perez-Valseca's Lean theorem as a cited result and checked its statement without rebuilding it. We reran the Python checks from the public archive and the fourth-round C++ checks with the same sources. No human or formal verification of our extensions is claimed.
