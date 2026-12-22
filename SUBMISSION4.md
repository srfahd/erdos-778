# Partial results for Erdős 778(i) and (iii)

Erdős Problem a Day acknowledged receipt under **ue68sd** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/ue68sd) may remain unavailable until a verdict is published.

The form category was partial result. The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here. The [submission for part (ii)](SUBMISSION3.md) is separate.

## Links sent

* [degree.md](https://github.com/srfahd/erdos-778/blob/8ac2617069a4521ec25b9758167e47300a26943b/degree.md)
* [pairing.md](https://github.com/srfahd/erdos-778/blob/8ac2617069a4521ec25b9758167e47300a26943b/pairing.md)
* [degreepair.md](https://github.com/srfahd/erdos-778/blob/8ac2617069a4521ec25b9758167e47300a26943b/degreepair.md)
* [README.md](https://github.com/srfahd/erdos-778/blob/8ac2617069a4521ec25b9758167e47300a26943b/README.md)

## Write-up as sent

This is a partial submission on Erdős 778(i) and (iii), the two games with one edge per turn for both players. It is separate from wnfcdu on (ii). Alice starts and Bob wins ties. Neither unrestricted one-edge-each question is settled here.

The main result concerns (iii), the maximum-degree game. Bob wins on a set of orders of lower density at least 3/4. Malekshahian and Spiro (arXiv:2410.18304, Propositions 9 and 10) proved the transfers by one and two and the lower bound 2/3. I propose a transfer by three whenever the starting order m is at least four and is not 3 modulo four. Bob uses a strict first-player strategy on a core of m vertices. He pairs the edges outside it so two of the three extra vertices compensate for each other, and the third is controlled by the blue maximum in the core. The exceptional residue permits a gap of three between consecutive Alice wins, but any two such gaps must be separated by a gap of at least five. This yields the density bound for the unrestricted game.

Two further results concern fixed pairing strategies only. For each pairing the defeating play may depend on the pairing.

In (i), the clique game, the best additive bound Bob can guarantee by fixed pairing on the difference of the red and blue clique numbers is exactly one for n at least 2^16. Even a short adaptive opening followed by fixed replies cannot guarantee a tie for n at least 2^32, with up to n/2^20 exceptional edges. The proof extends triangles into larger sets containing no pair, recovers a vertex map from a hypothetical preservation of cliques, and uses a random orientation to finish.

In (iii), among n at least two, a winning fixed pairing for Bob exists exactly at five. For n at least 2^15, a fixed pairing also fails after an opening with all exceptions supported on at most n/16 vertices.

The three proofs are in the first three links. The Python checks in the linked revision (degree.py, pairing.py, degreepair.py) cover finite cases and estimates. The proofs give the infinite ranges. The earlier part (ii) work in the repository is independent of this submission. Please review these claims and their novelty.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents searched for prior work, devised the arguments, wrote the notes and ran the code. Separate GPT-6 agents reviewed the proofs adversarially and independently checked the cases and numerical bounds. No human mathematical review or formal verification claimed.
