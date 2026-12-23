# Separating Alice wins by at least four orders and settling the fifth spoke round

Erdős Problem a Day acknowledged receipt under [c7w2e4](https://erdosproblemaday.com/submission/c7w2e4) on 23 December 2026.

**Review of 23 December** · PARTIAL. The reviewer reproduced the computations but did not check the whole induction. The review credits Alejandro Perez-Valseca with an earlier Lean proof of the missing residue.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [gapall.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/gapall.md)
* [checkgap.sh](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/checkgap.sh)
* [degree.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/degree.md)
* [linked.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/linked.md)
* [linked.py](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/linked.py)
* [freshvy.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/freshvy.md)
* [oneopen.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/oneopen.md)
* [shiftgate.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/shiftgate.md)
* [shiftgate.py](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/shiftgate.py)
* [beforegate.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/beforegate.md)
* [threegate.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/threegate.md)
* [threegate.cpp](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/threegate.cpp)
* [lastgate.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/lastgate.md)
* [lastgate.cpp](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/lastgate.cpp)
* [lastgate.py](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/lastgate.py)
* [third07.md](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/third07.md)
* [third07.cpp](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/third07.cpp)
* [third07.txt](https://github.com/srfahd/erdos-778/blob/390c063d8bc1d932014dc1a7b676ba6dc81f2b27/third07.txt)

## Text sent

Erdős 778(iii), partial result. In the maximum-degree game Alice opens and the players alternately claim single edges of the complete graph. Bob wins ties. We prove that for every m ≥ 3, if Alice wins at m then Bob wins at m+3. This includes the previously missing m ≡ 3 mod 4, with no restriction on the interleaving of moves.

Malekshahian and Spiro, arXiv:2410.18304, Propositions 9 and 10, established the corresponding transfers by one and two. Hence from order three onward, at most one order in any four consecutive orders admits an Alice win. Our earlier degree.md gave the transfer by three outside the exceptional residue and a lower density bound of 3/4. The new result forbids even an isolated pair at distance three. It leaves the same lower density bound. The general question, including Conjecture 7 of Cambie and Provoost (arXiv:2505.03497), remains open here.

Start at gapall.md and run sh checkgap.sh from the repository root with Python 3.10+ and a C++17 compiler, assertions enabled. The proof uses the assumed first-player win with colors reversed inside a core of m vertices. In the remaining residue the core may finish with a single score −2 and all others zero, using red degree minus blue degree. Ordinary exterior pairs can then fall short by one degree.

The proof of linked.md classifies the finite simple graphs with a positive even number 2k of remaining moves and integral initial scores of sum −2 and matching degree parities on which Bob can force max + min ≤ −2 moving second but cannot also force a minimum at most −4 moving first. Exactly K_{2,k} occurs, up to zero isolates, with noncenters at zero and center scores (−2,0) for k even and (−1,−1) for k odd. The induction compares two games with a single exchanged edge. The finite base and the small induction steps use at most fourteen moves per minimax test.

This settles one opening type. In the other, Bob can change the special row by exchanging the names of two exterior vertices during the game. With one fresh row he may need to change strategy two core edges before the core fills. The last case (lastgate.md) uses a second induction which tests what a losing position could have been two moves earlier. Among 330 and 966 tests, ten and two inputs respectively require an additional step. All 352 relevant one-round extensions and all twelve earlier positions pass.

Separately, third07.md settles the fifth spoke round U_5 in one reduction towards order 21. Switching to 07 before the red choice avoids a difficult continuation after 03. The reader verifies 6,423 representatives covering 48,561 labeled histories. Run the separate commands there. This does not resolve order 21. No priority claim is intended.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments and conducted adversarial reviews. We compared the public archive with the repository and repeated checkgap.sh and the third07 reader there. No human or proof-assistant verification is claimed.
