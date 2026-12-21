# Erdős 778 · Biased clique game

## 2026-12-21

[Community data](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml) · [Problem](https://www.erdosproblems.com/778) · [Tracker](https://erdosproblemaday.com/problem/778)

We target the second of the three games, where Alice takes one red edge and Bob then takes two blue edges in each round. Bob needs a strictly larger final clique. The [July report](https://erdosproblemaday.com/report/778) gives 4 through 7. A [later report](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed) certifies 8 and 9, identifies 10 as the first open case and discusses the large-n result of [Didin and Pimenov](https://zenodo.org/records/21813052). [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) study the unbiased game and several biases. [Cambie and Provoost](https://arxiv.org/abs/2505.03497) prove a uniform win for Bob at bias 1 to 3, which permits one more edge per turn.

The pairing argument for bias three uses three blue edges when a red move first touches two new vertices. With two replies it is easy to mirror cross edges after pairing if internal pairs are already blue. The obstruction is paying for the internal edges while creating new pairs. Trying to forbid red triangles throughout also runs into a known barrier, discussed in the July report.

Current candidate: construct a blue clique first and only then stop the red clique of equal size by a potential bound. A four-clique suffices through 11. From 11 onward a book on common blue neighbors gives a five-clique and admits a separate shifted-weight argument. Check the bound through 19, the range of the opening, and the last incomplete round. This is a finite partial result.

## Results of the checks

The proof now reaches 20. The four-clique opening and its two finite templates cover 8 through 11. The five-clique opening covers 11 through 20. In the case of six recruits one needs a rule preferring vertices outside the endpoints of Alice's second move. This ensures six vertices in the support of the nine-edge exception. The proof includes this rule.

Two final independent reviews checked the extended range, including the case of support six. They reproduced both support maxima with all labeled graphs, omitting the degree-order optimization used by the verifier. The support-six case gives the largest upper bound of 57,999, below the red threshold of 59,049. Earlier checks of the four-clique opening also agree with both maxima.

The search included the references above, the [forum](https://www.erdosproblems.com/forum/thread/778), the later report and searches for the title, bias and problem number. The bounds for 8 and 9 had already been obtained. No matching result for 10 through 20 was found in the references checked. This search does not certify priority.

## Publication

The [submission record](SUBMISSION.md) contains the text and links sent for review as a partial result. The site confirmed receipt with reference **q7wmmw** on 21 December 2026. Acknowledgment does not imply acceptance.

## Next step

At 21 vertices, already the configuration bound for five recruits, one red edge incident to 0 and none incident to 1 gives 66,592, exceeding the threshold of 59,049. This is a failure of the upper estimate. It is not a losing position. The formula can be checked with the functions in check.py using T(19,5,8,0) − 3 binom(17,3) + 2 binom(16,2) + T(14,4,6,1) + T(13,4,6,0). The next step is to preserve more of the forced red and blue incidences in the compression or find a six-clique opening with comparable control.

## Follow-up · 21 December 2026

We looked for a stronger opening, starting at 21. The candidate builds a blue six-clique. The key small boards are a complete graph on six vertices with one edge unavailable and a complete graph on seven vertices with a matching of three unavailable. Bob moves first on each board. A search with four blue turns succeeds on both, even when Alice plays on the board after each turn.

Ignoring all blue exclusions and keeping just the total number of red edges fails badly. Sixteen red moves could already contain a red six-clique. Shifting within two blocks of vertices gave a preliminary bound through 35. A cleaner estimate preserves the exact number of vertices incident to a red edge. Every connected component after the resulting restricted shifts has a universal vertex, which then permits every shift within it. This gives a candidate through 40. Next, check the reduction, the timing and the support enumeration independently.

In parallel we are investigating a sequence of nested blue stars with greedy replies to Alice outside the active vertex set, and the obstruction to matching newly touched vertices in the one-against-two game.
