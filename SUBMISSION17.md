# Order seventeen and a bound on protected rows

Erdős Problem a Day acknowledged receipt under [sdsahj](https://erdosproblemaday.com/submission/sdsahj) on 22 December 2026.

**Review of 23 December** · PARTIAL. All steps of the order-seventeen check ran successfully. The reviewer requested an independent implementation of the coverage tests for the tables.

**Follow-up.** [The independent table audit](audit17.md) now checks the original five input files and the current versions. It also rejects eight separate corruptions. The published review predates this new implementation.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [win17.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/win17.md)
* [check17.sh](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/check17.sh)
* [q13.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/q13.md)
* [close17.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/close17.md)
* [after15.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/after15.md)
* [reply46.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/reply46.md)
* [after16.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/after16.md)
* [final17.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/final17.md)
* [fraction.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/fraction.md)
* [nine17.md](https://github.com/srfahd/erdos-778/blob/4032ef1811ea4f68dd0541d81cddd1ce73a117d6/nine17.md)

## Text sent

Follow-up to adx9bq and bqfyx6 on Erdős 778(iii). We prove an unconditional win for Bob in the maximum-degree game on K17. This extends the range covered in this project to 4 through 17. It is a partial result on the question for arbitrary orders.

Start with red 01, blue 02. Use the strategy in win17.md. On the critical line 01/02 13/14 03/23 followed by 15, which was left as a sufficient condition in adx9bq, Bob plays 45. Two changes to the earlier tables finish the proof. Answer 46 with 16, using a table with 15 decision nodes and 227 terminal lines. In a separate branch after 16/12 06/56 07/05, answer 78 with 19.

The second change uses a split that includes a free edge of the surviving clique. Withdraw 02, 19, 34 and 56 together. Split 27 with 7t for a fresh t, and 34 with 35. Split all other free edges incident with withdrawn vertices by equal incidence on the four pairs and the nine individual survivors. Each of the four removed sums of red minus blue degrees stays nonpositive on completion. What remains is dominated by the nine-vertex game with red 78 and 7t preplayed, Alice next. Bob wins that game by the W certificate. This avoids all outstanding high-center and three-red-edge cases from the conditional strategy.

Run sh check17.sh win from the root with Python 3.10 or later, gzip and GCC or Clang with C++17, 128-bit integers and assertions enabled. The win argument is essential. The command checks all opening tables, the final 43 splits, and the five stored finite proofs P11, W, M, D, J. The tables in after15.md and after16.md also describe older lines. Use the two replacements specified in win17.md.

Separately, fraction.md strengthens the obstruction in cross17.md for the alternative opening 01/02 13/12 03/23 followed by red 45, with the remaining clique allowed arbitrary size m >= 13. A winning Bob strategy in that position can guarantee two blue crossing edges at only O(sqrt(m log m)) specified core vertices. For m = 13, even protecting nine specified vertices suffices for Alice to force a strict win, as in nine17.md. Neither restriction is an assumption of the K17 proof.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and searches. Separate GPT-6 agents reviewed the arguments adversarially, reconstructed the incidence bounds and checked the finite certificates with alternate verification procedures. No human review, formal verification or priority determination claimed.
