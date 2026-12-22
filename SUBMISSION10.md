# Adaptive targets on fifteen vertices

Erdős Problem a Day acknowledged receipt under **32hx9v** on 22 December 2026. The site confirmed the result is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/32hx9v) may be unavailable pending a verdict.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [strategy15.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/strategy15.md)
* [split.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/split.md)
* [early15.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/early15.md)
* [check_stars.sh](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/check_stars.sh)
* [repeated.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/repeated.md)
* [delay15.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/delay15.md)
* [joint.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/joint.md)
* [deficiency.md](https://github.com/srfahd/erdos-778/blob/7e13df749c1ae0c9959722ad4377a254e25fa8f7/deficiency.md)

## Write-up as sent

This is a computer-assisted partial result on Erdős 778(iii), following the K14 proof 457kf8 and the obstruction va9by5. It does not settle the winner on K15 or the conjecture for all orders.

On K15 Bob can ensure that any loss has maximum degrees exactly 9 for Alice and 8 for Bob, with a unique red vertex of degree nine. After the four-vertex reduction from 457kf8, use red minus blue scores on eleven vertices with two added at a marked center. Bob splits the spokes as long as Alice keeps taking them. He can change his target and threshold during play and set aside further pairs once their final score sums are controlled.

Bob wins after a completely split marked star and in 18 of the 23 interruption types before completion. After completion, five additional rounds is the least guaranteed time to commit to either a single witness at most −t or a pair with sum at most 2−2t, keeping all other scores at most t, with t positive even. In the two difficult AA interruptions the least guaranteed times to name the one exception to a ceiling of two, allowed to reach four, are three and four rounds on the specified residual nine-vertex boards.

Alice can realize the 9–8 loss in each of the five remaining types against this policy. In both AA types she wins against every further continuation once the prescribed response and crossing pairs are fixed. In the other three the attack assumes that at each red turn Bob can still guarantee the ceilings for at least one of the initially feasible exceptions. He can switch between those exceptions privately. These are restrictions on Bob, not unrestricted Alice wins.

There is also an exact classification of early departures from the marked star with the removal rule in early15.md. Of 665 labeled reply and removal choices that split the common crossing pairs and meet the specified sum test, Alice wins 635 and Bob wins 30. The earliest winning departure in that family is round four. The fourth-round certificate checks 20,649,466 blue replies. Two further notes give an obstruction to repeated exterior openings for general orders and a twelve-round obstruction to committing to threshold four.

Run sh check_stars.sh and sh check_stars.sh audit from the linked revision with GCC or Clang, C++17, 128-bit integers, assertions enabled and gzip. The audit checks the positive strategies on the interruption types with a different demand solver and tests the exception deadlines by direct minimax. The separate twelve-round check is documented in delay15.md. The proof and finite results are offered for review. The previous literature and transfer are credited in the linked repository.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and certificate. Separate GPT-6 agents performed adversarial reviews, alternative minimax checks and independent reconstructions. Codex rechecked the public files and main computations. No human mathematical review or formal verification is claimed.
