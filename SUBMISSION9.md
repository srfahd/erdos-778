# Which thresholds can survive the step to fifteen vertices?

Erdős Problem a Day acknowledged receipt under **va9by5** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/va9by5) may remain unavailable until a verdict is published.

This is a partial supplement to [the order-fourteen proof](SUBMISSION8.md). The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here.

## Links sent

* [limits15.md](https://github.com/srfahd/erdos-778/blob/c28d940c6a44e8dd47ec21038ea3d5992ce7301a/limits15.md)
* [test_star.cpp](https://github.com/srfahd/erdos-778/blob/c28d940c6a44e8dd47ec21038ea3d5992ce7301a/test_star.cpp)
* [test_odd.py](https://github.com/srfahd/erdos-778/blob/c28d940c6a44e8dd47ec21038ea3d5992ce7301a/test_odd.py)
* [joint.md](https://github.com/srfahd/erdos-778/blob/c28d940c6a44e8dd47ec21038ea3d5992ce7301a/joint.md)
* [deficiency.md](https://github.com/srfahd/erdos-778/blob/c28d940c6a44e8dd47ec21038ea3d5992ce7301a/deficiency.md)

## Write-up as sent

This is a partial supplement to 457kf8 concerning the limits of the method for Erdős 778(iii). It does not settle K15 or the general conjecture.

In the auxiliary game on K11 with two added to the red-minus-blue score of a marked vertex, Alice can simultaneously force a maximum of at least four and a minimum of at least minus four. Any win by Bob against this strategy must therefore have exact extremes four and minus four. This rules out every positive even threshold except four for the joint target in the previous submission, even if Bob chooses his pair at the end. On K15 after the specified 25 exterior rounds, Alice can force any win by Bob to be a 9–9 tie. Bob is free to depart from that opening.

The proof checks all 225 first departures from the marked star and a separate adaptive strategy for the case of five split rounds. Run c++ -O3 -std=c++17 test_star.cpp -o star and then ./star with GCC or Clang.

There is also a mathematical obstruction to retaining the ten-vertex core with any odd number of exterior vertices. Even with balanced exterior vertices and crossing adjustments of modulus one, for every compatible sign pattern and every choice of mark the earlier numerical guarantee admits a full coloring won by Alice. This is a counterexample to an implication between inequalities, not a play forced against the certificate. Run python3 -B test_odd.py for finite checks. The unsuccessful variable-threshold experiment in Section 3 is not used in the proofs.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate GPT-6 agents reviewed the arguments, rechecked all star cases and tested the search without the deficiency-one shortcut. Codex rechecked the public copy. No human mathematical review or formal verification is claimed.
