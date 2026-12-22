# Three loss profiles, a replacement pairing and the deadline for changing replies

Erdős Problem a Day acknowledged receipt under **5gn5he** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/5gn5he) may remain unavailable until a verdict is published.

This is a partial result following [the order-fourteen bound](SUBMISSION6.md). The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here.

## Links sent

* [profiles.md](https://github.com/srfahd/erdos-778/blob/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b/profiles.md)
* [repair.md](https://github.com/srfahd/erdos-778/blob/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b/repair.md)
* [turn.md](https://github.com/srfahd/erdos-778/blob/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b/turn.md)
* [threshold.md](https://github.com/srfahd/erdos-778/blob/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b/threshold.md)
* [hall.md](https://github.com/srfahd/erdos-778/blob/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b/hall.md)

## Write-up as sent

This is a partial follow-up to hdh8ca on the maximum-degree game in Erdős 778(iii). The winner on K14 and the general conjecture remain open here.

For a specified implementation of the earlier score-bound strategy, Alice can choose and force any of the three possible 8–7 loss profiles, even if Bob allocates six of the reserved edges adaptively. On the very same branch, Bob can change the pairing after ten core rounds, eliminate all three losses and retain the score bound. A multigraph orientation argument proves optimality of round ten along that history among pairings with this bound. We also certify how long the old pairs remain safe before an unrestricted switch.

On a different branch waiting until all demands are discharged can already lose. We check the actual certificate prefix and all twenty alternatives at the critical reply. Eleven leave a Bob win. The prescribed reply is among the other nine.

From the start of the marked ten-vertex game Alice can force at least three scores at least three or one above three. Bob cannot commit to a threshold and convex combination witnessing the comparison by round nine. He also cannot force a fixed pairing with simultaneous bounds of three everywhere and minus three at a nominated vertex by round twelve. These are restrictions on strategies in this auxiliary game.

The linked notes contain proofs and reproducible commands. From the repository root run python3 -B repair.py and then sh check_switch.sh, sh check_turn.sh, sh check_threshold.sh and sh check_hall.sh. The previous score bound can be checked with sh check_cap.sh. Separate verifiers check strategy files without relying on search outcomes.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searched for prior work and wrote the programs. Separate GPT-6 agents did adversarial reviews, independent enumerations and certificate checks. Codex rechecked the public copy. No human mathematical review or formal verification is claimed.
