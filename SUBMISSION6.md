# A score bound and limits on core strategies in Erdős 778(iii)

Erdős Problem a Day acknowledged receipt under **hdh8ca** on 22 December 2026. The submission is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/hdh8ca) may remain unavailable until a verdict is published.

This is a partial result following [the submission through order 13](SUBMISSION5.md). The submitting name was Fahd AfwAllah. Consent to publish was given. The contact email is omitted here.

## Links sent

* [cap.md](https://github.com/srfahd/erdos-778/blob/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4/cap.md)
* [rows.md](https://github.com/srfahd/erdos-778/blob/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4/rows.md)
* [exterior.md](https://github.com/srfahd/erdos-778/blob/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4/exterior.md)
* [check_cap.sh](https://github.com/srfahd/erdos-778/blob/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4/check_cap.sh)
* [README.md](https://github.com/srfahd/erdos-778/blob/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4/README.md)

## Write-up as sent

This is a partial follow-up to q8p99j on the maximum-degree game, Erdős 778(iii). The winner at order 14 and the all-orders question remain open here.

First, a computer-assisted strategy on K14 limits any loss by Bob to maximum degrees 8 versus 7, with just three candidate red degree distributions. For some k in {1,2,3}, there are k vertices of degree 8, 8−2k of degree 7 and 6+k of degree 6. The four-vertex opening from the earlier note leaves a ten-vertex game with a possible bonus of two in red-minus-blue score at one vertex. The new strategy certificate guarantees three blue incidences at each vertex and four at the marked one in this smaller game. From the linked revision run sh check_cap.sh with a C++17 compiler and gzip. It checks 135,882,656 legal blue replies independently of the search. The three numerical examples do not establish reachability against those replies.

Second, an early choice of the core can be fatal even without fixed exterior pairs. With 2r exterior vertices, r at least 2, and m at least 2r+2 core vertices, Alice beats every Bob strategy guaranteeing at least r blue crossing edges at each core vertex except one fixed exception, if the partition and exception are chosen before play or after one whole round with both edges inside the exterior. Alice uses a round robin and a Hall assignment. This is a strategy restriction, not an unrestricted Alice win.

Third, an even multiset game lemma characterizes when a coordinatewise bound of total two is achievable. It shows when adaptive exterior responses can be replaced by fixed pairs. We also rule out a direct induction from the marked game P_N to P_(N−2s) for N at least 4s+1 under the specified untouched-core and independent exterior conditions. Please check these partial claims and their novelty.

## AI disclosure as sent

OpenAI Codex (GPT-6) and its agents searched for related work, devised the arguments, wrote the programs and ran the checks. Separate GPT-6 agents reviewed the proofs adversarially and checked the certificate, scope and examples. No human review, formal verification or priority determination claimed.
