# Bob wins the maximum-degree game on fourteen vertices

Erdős Problem a Day acknowledged receipt under **457kf8** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/457kf8) may remain unavailable until a verdict is published.

This is a partial result following [the three-profile analysis](SUBMISSION7.md). The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here.

## Links sent

* [joint.md](https://github.com/srfahd/erdos-778/blob/126fc44f7c9325b45bcf58f30074c81989bf3631/joint.md)
* [deficiency.md](https://github.com/srfahd/erdos-778/blob/126fc44f7c9325b45bcf58f30074c81989bf3631/deficiency.md)
* [check_joint.sh](https://github.com/srfahd/erdos-778/blob/126fc44f7c9325b45bcf58f30074c81989bf3631/check_joint.sh)
* [replay_joint.cpp](https://github.com/srfahd/erdos-778/blob/126fc44f7c9325b45bcf58f30074c81989bf3631/replay_joint.cpp)
* [audit_joint.cpp](https://github.com/srfahd/erdos-778/blob/126fc44f7c9325b45bcf58f30074c81989bf3631/audit_joint.cpp)

## Write-up as sent

This is a computer-assisted partial result on Erdős 778(iii), following 5gn5he. Bob wins the maximum-degree game on K14 against every legal play by Alice, with ties going to Bob. Together with the earlier results in the repository this gives every order from 4 through 14. The classification for arbitrary order remains open here.

The opening reduces K14 to a ten-vertex game with two added to the red-minus-blue score at a distinguished vertex. Bob now selects two vertices during play. He holds the other scores to at most three and the sum of the two selected scores to at most minus four. The scores are odd, so at least one of the two is at most minus three. If the maximum is in the pair, its other member suffices for the comparison. This avoids all three losses possible against the earlier strategy.

Contracting the two vertices gives a game of integer blue degree demands. We prove a general reduction using the smallest set maximizing the internal edge count less total slack. At maximum deficiency one with nonnegative slacks, Bob wins precisely when that set induces a graph containing a cycle.

From the repository root run sh check_joint.sh and optionally sh check_joint.sh audit with GCC or Clang and gzip. Both readers check the same certificate containing 54,448,368 blue replies. The second uses a different representation and explicitly finds replies down to zero deficiency at the deficiency-one stops. The first linked note contains the full proof, a link to the certificate, regeneration instructions and additional tests.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searched for prior work and wrote the programs. Separate GPT-6 agents did adversarial reviews, independent enumerations and certificate checks. Codex rechecked the public copy. No human mathematical review or formal verification is claimed.
