# Erdős 778 · Biased clique game

## 2026-12-21

[Community data](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml) · [Problem](https://www.erdosproblems.com/778) · [Tracker](https://erdosproblemaday.com/problem/778)

We target the second of the three games, where Alice takes one red edge and Bob then takes two blue edges in each round. Bob needs a strictly larger final clique. The [July report](https://erdosproblemaday.com/report/778) gives 4 through 7. A [later report](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed) certifies 8 and 9, identifies 10 as the first open case and discusses the large-n result of [Didin and Pimenov](https://zenodo.org/records/21813052). [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) study the unbiased game and several biases. [Cambie and Provoost](https://arxiv.org/abs/2505.03497) prove a uniform win for Bob at bias 1 to 3, which permits one more edge per turn.

The pairing argument for bias three uses three blue edges when a red move first touches two new vertices. With two replies it is easy to mirror cross edges after pairing if internal pairs are already blue. The obstruction is paying for the internal edges while creating new pairs. Trying to forbid red triangles throughout also runs into a known barrier, discussed in the July report.

Current candidate: construct a blue clique first and only then stop the red clique of equal size by a potential bound. A four-clique suffices through 11. From 11 onward a book on common blue neighbors gives a five-clique and admits a separate shifted-weight argument. Check the bound through 19, the range of the opening, and the last incomplete round. This is a finite partial result.
