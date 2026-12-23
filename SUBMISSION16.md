# Alternative openings for order seventeen and general restrictions on transfers

Erdős Problem a Day acknowledged receipt under [adx9bq](https://erdosproblemaday.com/submission/adx9bq) on 22 December 2026.

**Review of 23 December** · PARTIAL. The auxiliary checks passed. This reduction was superseded by the [full order-seventeen result](SUBMISSION17.md).

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [close17.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/close17.md)
* [q13.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/q13.md)
* [single17.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/single17.md)
* [cross17.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/cross17.md)
* [seventeen.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/seventeen.md)
* [withdraw17.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/withdraw17.md)
* [witnesses.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/witnesses.md)
* [four.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/four.md)
* [c89.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/c89.md)
* [d89.md](https://github.com/srfahd/erdos-778/blob/85cf716cc27ab324f92079dc2e6dde94b3d17faf/d89.md)

## Text sent

Follow-up to bqfyx6 on Erdős 778(iii). This is a partial result. The ordinary games on seventeen and at general order are still open here.

We prove two stronger auxiliary wins. In Q13 on thirteen vertices Alice takes one free red edge before play and then opens as usual. In M15 on fifteen vertices, start with any single blue edge and a signed bonus of two for Alice on any one vertex, then let Alice move next. Bob wins both games. A key step in Q13 is to wait before choosing the vertices to withdraw when Alice's two initial red edges are disjoint. In M15 Bob can change his reply while the location of an adjustment is undetermined.

The opening in close17.md reduces a win on K17 to a single sufficient position. In chronological order play 01/02 13/14 03/23 followed by red 15. Bob moves next, on any free edge. A red ij adds one to the scores of i and j, and a blue ij subtracts one from both. Bob needs max + min <= 0. No scores outside the listed edges and no pending reservations occur in this position. The strategy covers 120 of 134 second red moves. Its remaining 14 choices are equivalent to 13. After blue 14 all but one of the 132 third moves are covered. After red 03 and blue 23, only the twelve fourth moves equivalent to 15 remain. This is a sufficient condition for one opening, with no converse.

A different sufficient position in single17.md follows 01/02 13/12 03/23 and red 45. Here four vertices form a completed clique consisting of a red triangle and a blue star. The other thirteen have one red edge. For this configuration with an arbitrary core of order m >= 13, cross17.md proves that every strategy guaranteeing two blue crossing edges at each core vertex loses the full game, even with arbitrary interleaving. This argument uses Hall's theorem and does not rely on computation.

The alternative reduction in seventeen.md gives five smaller sufficient positions on eleven vertices and uses a win on nine even if Alice takes the first three edges consecutively. In the two positive-leaf interruptions, withdraw17.md rules out every immediate pair withdrawal with the specified guarantees. The new results also include a sharp family of legal positions for every n >= 9 in witnesses.md, where Bob wins but needs floor((n-1)/2) possible witnesses to the minimum if naming them immediately. The number he needs then falls by exactly one per round. These histories are not asserted to be forceable. A separate conditional obstruction to a four-vertex transfer appears in four.md.

For reproduction use Python 3, gzip and a C++17 compiler with 128-bit integers and assertions enabled. Run python3 -B on q13.py, close17.py, single17.py, cross17.py, witnesses.py, verify_witnesses.py and four.py. Run sh check17.sh for the underlying finite proofs and the five-position reduction. See withdraw17.md for the three additional red checks. The notes c89.md and d89.md supply supplementary results on C and D from the earlier triangle approach to order sixteen. They rule out specific replies under unrestricted subsequent play and have their own longer commands. Neither is needed for the new opening on seventeen.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searches and code. Separate GPT-6 agents reviewed the reasoning and verification procedures adversarially, enumerating the opening transitions independently. Some long computations were reviewed by code and completed verification logs. No human review, formal verification or priority determination claimed.
