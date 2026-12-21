# Submission record

Erdős Problem a Day acknowledged receipt of the [problem 778](https://erdosproblemaday.com/problem/778) submission on 21 December 2026 under reference **q7wmmw**. At the time of submission the item was in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/q7wmmw) may be unavailable until the site publishes a verdict.

The category was partial result. The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here.

## Links sent

* [proof.md](https://github.com/srfahd/erdos-778/blob/bede76368fe63b50d36eebfce323234d169856e1/proof.md)
* [check.py](https://github.com/srfahd/erdos-778/blob/bede76368fe63b50d36eebfce323234d169856e1/check.py)

## Write-up as sent

Partial result for the second game of problem 778, with Alice taking one red edge per turn and Bob two blue edges, and Bob required to finish with a strictly larger clique. The note gives a winning strategy for Bob for every n from 8 through 20. The additional range relative to your July and October reports is 10 through 20.

Bob constructs a blue K4 or K5, then uses a biased potential argument to prevent a matching red clique. The K4 opening reduces to two templates. For the K5 opening Bob recruits common blue neighbors until two triangles sharing an edge are free. The potential at the transition to defense is bounded by shifting red edges and vertex marks, plus a small separate analysis of the nine-edge case. The largest upper bound at this transition for the K5 opening is 57,999, below 3^10 = 59,049.

The Python verifier is a finite part of the proof. It uses only integer arithmetic. The argument does not resolve every n or either of the other games.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its research agents devised the strategies, searched for prior work and wrote the note and verifier. Separate GPT-6 agents reviewed the arguments adversarially and independently recomputed the bounds, including the nine-edge case. No human mathematical review or formal verification claimed.
