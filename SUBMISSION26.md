# Bounds during play and the gap of five

Erdős Problem a Day acknowledged receipt under [4xv7mx](https://erdosproblemaday.com/submission/4xv7mx) on 23 December 2026.

**Review of 23 December** · PARTIAL. The reviewer confirmed the lower bound $T^{1/4}/16$ at a prescribed time and reproduced three scripts. The upper, simultaneous and delay bounds and the five-vertex transfer remain outside this verdict.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [time.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/time.md)
* [movingpeaks.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/movingpeaks.md)
* [movingpeaks.py](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/movingpeaks.py)
* [clocklower.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/clocklower.md)
* [allclock.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/allclock.md)
* [allclock.py](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/allclock.py)
* [earlypeaks.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/earlypeaks.md)
* [crosspeaks.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/crosspeaks.md)
* [walkpeaks.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/walkpeaks.md)
* [quartic.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/quartic.md)
* [gapfive.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/gapfive.md)
* [gapfive.py](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/gapfive.py)
* [markedodd.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/markedodd.md)
* [degree.md](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/degree.md)

## Text sent

Erdős 778(iii), partial results. The guide is time.md. In the unbiased game Alice opens in red. Write b_i for the current blue degree minus red degree at i. On the full clique Bob wins exactly when max b_i ≥ max(−b_i).

1. Bounds during play, with no prescribed horizon. On any finite simple graph Alice can keep max b_i = O(t^(1/4) √log(4+t)) after every blue move t, independently of the graph size. In the opposite direction, on every clique Bob has one strategy giving max b_i ≥ t^(1/4)/1000 after every blue move t. For one prescribed feasible time t he can guarantee t^(1/4)/16.

The upper bound separates turns by the number of endpoints already promoted to a smaller set. It uses clipped quadratic and exponential potentials and an averaging argument allowing new vertices into that set. For the lower bound Bob uses the quartic potential of quartic.md on successively larger disjoint groups. Every attack on previous peaks also increases the sum of his scores in the new group. See Beck, Combinatorial Games, Section 16, doi:10.1017/CBO9780511735202.008, for the background on the degree game.

2. In K_n Alice can delay each of two kinds of declarations by Bob through his first floor(10^(−8) n²/(log n)²) blue moves for sufficiently large n. He may name any set of at most s=o(n/log n) vertices promising it will contain a final blue maximizer. Alternatively he may name any probability vector p on the vertices and real threshold h promising max(−b_i) ≤ h ≤ sum p_i b_i at completion. A promise has to hold against every continuation, and can be chosen adaptively. The statements also apply with colors reversed. The proof combines the first bound with a bound on total absolute excess and a continuation argument on three boards. This leaves unrestricted threshold strategies open.

3. Independently, if Alice has a strict winning strategy at m ≥ 5 with m ≡ 1 (mod 4), Bob wins at m+5. A strict victory in the core forces a signed excess of at least four there, allowing one vertex outside two exterior pairs to be treated separately. The proof keeps one extra move available while choosing the pairs. This adds a forbidden gap without changing the existing density bound. See gapfive.md. Background on transfers between orders is in Malekshahian and Spiro, arXiv:2410.18304, and the general conjecture is in Cambie and Provoost, arXiv:2505.03497, Conjecture 7.

All three arguments are analytic. The Python examples in time.md are supplementary. The comparison for all orders remains open here. No priority claim is intended.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, experiments and code. Separate agents reviewed the arguments adversarially. We checked the public archive, reran the three example scripts there and checked the corrected guide. No human or proof-assistant verification is claimed.
