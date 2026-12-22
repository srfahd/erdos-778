# Reducing the 16/12 branch to two positive-leaf interruptions

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Continue the [opening through 15/45](after15.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** Suppose Bob wins the two games in [the high-center reduction](high17.md) at stages two and three. Then he wins from the following position, where Alice has just played 06.

```text
01/02 13/14 03/23 15/45 16/12 06
```

This implication does not require the three first-player games with three preplayed red edges in [the earlier five-game reduction](seventeen.md). It concerns the first of the two branches in [the preceding proposition](after15.md).

## Three more rounds

Take 56. Follow the [tables](after16.py), using the [withdrawal rules](after15.md#additional-withdrawal-rules) and the [same pair checker](after15.py). The tables list a red move, a blue reply and the successive pairs to withdraw. A row without withdrawals continues to the next table or the final four-cycle. Each table allows permutation of all fresh labels, including the hexadecimal label a for vertex ten.

* Among the 124 possible seventh red moves, 112 go directly to Q11, P11, Q13 or N13. The others are 35, 36 and the ten choices equivalent to 07. Answer each with 05.
* After 35/05 and 36/05 all 122 eighth red moves lead to Q11, P11 or Q13.
* After 07/05, 63 of the 122 eighth red choices go to P9, 36 to D9 and 14 to Q11. Only 78 with 8 fresh remains, representing nine moves. On 78 take 68.

Here N13 denotes the [two pending edges with adjustments of opposite signs](close17.md#withdrawal-rules). D9 is [the nine-vertex D game](preload.md), with one preplayed red edge disjoint from a mark of two. The other auxiliary wins are established in [the Q13 proof](q13.md) and its references.

## A four-cycle on thirteen vertices

After 78/68 the scores on 0 through 8 are
```text
2 2 -3 1 -2 -2 0 2 0
```
and all others are zero. Withdraw 23 with sum minus two. Both have played at 0 and 1. Then withdraw 15 with sum zero. Both have played at 0, 4 and 6. Neither withdrawal requires a concession.

Thirteen vertices remain. The only occupied edges are 07, 78, 86 and 60. The two vertices 0 and 7 have score two, 4 has score minus two and all others have zero. The pairs 08 and 67 each have sum two. Each vertex of either pair has played at both vertices of the other.

Alice's next edge must miss at least one pair, since all four edges between the pairs are occupied. Bob claims the internal edge of a missed pair and withdraws that pair with sum zero. Thus one vertex with score two remains, together with the vertex of score minus two. The surviving clique has just Alice's latest red edge preplayed, including its contribution to the scores. This gives one of the four H games in [the eleven-vertex reductions](preload.md#a-further-withdrawal-on-eleven). The checker withdraws 08 if Alice touched 6 or 7 and 67 otherwise. This gives two H01, eighteen H02, ten H12 and forty-four H23 cases.

H12 and H23 are established there. The outstanding moves in H01 and H02 both lead to the same star with center score four, one positive and one negative leaf and Bob to move. The [high-center reduction](high17.md) handles this star under precisely the two assumptions stated in the proposition.

Run `python3 -B after16.py` for the reductions. To display the individual withdrawal choices use `python3 -B -c 'from after16 import cases; cases(True)'`. The computations are transition checks, with the two high-center interruptions left as explicit hypotheses.
