# Follow-up submission for Erdős 778

Erdős Problem a Day acknowledged receipt under **d2tkbx** on 21 December 2026 and placed the submission in its queue. The [prospective publication page](https://erdosproblemaday.com/submission/d2tkbx) may remain unavailable until the site publishes a verdict.

The category was partial result. The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here. The earlier reference was [q7wmmw](SUBMISSION.md).

## Links sent

* [README.md](https://github.com/srfahd/erdos-778/blob/c69f076a7ae9f2f44dd683384288f1a161c6b6c2/README.md)
* [extension.md](https://github.com/srfahd/erdos-778/blob/c69f076a7ae9f2f44dd683384288f1a161c6b6c2/extension.md)
* [stars.md](https://github.com/srfahd/erdos-778/blob/c69f076a7ae9f2f44dd683384288f1a161c6b6c2/stars.md)
* [refine.md](https://github.com/srfahd/erdos-778/blob/c69f076a7ae9f2f44dd683384288f1a161c6b6c2/refine.md)

## Write-up as sent

Follow-up to submission q7wmmw, for the second game of Erdős 778 only. Alice takes one red edge and Bob takes two blue edges per round. Bob must finish with a strictly larger clique. I submit a partial result for review.

The new ranges are 21 through 41, 57 through 71 and all n at least 87. Together with the previous note on 8 through 20 and the known small cases, the remaining orders outside these proofs are 42 through 56 and 72 through 86. I am not claiming a solution for all n.

The six-clique opening uses a four-turn local strategy and shifting that preserves the components of the red graph. At 41 a separate response covers seven exceptional rows of the bound. The stars note gives a hand proof for n at least 136. Bob attacks on shrinking vertex sets and defends greedily on the other rounds. A retirement order controls how many red edges of each potential clique were played during the attack. This gives an explicit threshold by a different argument from the previous asymptotic result of Didin and Pimenov.

The refinement lowers the threshold to 87 and adds 57 through 71. It combines an attack recursion with a reserve that tracks edges from the first retired vertex of a set until the second retirement. The linked README gives the proof dependencies, integer verifiers and commands. The scripts use only Python's standard library.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searched for prior work and wrote and ran the verifiers. Separate GPT-6 agents reviewed the arguments adversarially and independently recomputed the component bounds, local games, attack thresholds and reserve inequalities. No human mathematical review or formal verification claimed.
