# Exactly seven candidates while the last spoke is free

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [mixed interruption](sevenbound.md) in the marked game for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $a$ has score three with its last spoke $az$ still free. Among the twelve leaves there are six negatives, five positives and the fresh leaf $z$, with initial scores $-1,1,0$ respectively. One red leaf edge joins a negative to a positive. Include its contribution. Bob moves next.

Choose a set of seven leaves before play resumes. Consider the requirement that **at least one of the seven finish at most minus four**. There is exactly one choice for which Bob can force this. It consists of the six negatives and $z$. With this choice the successful first moves are **all 21 edges inside the set** and no others. In particular no smaller prescribed set suffices, since it is contained in a different set of seven.

This is a statement about one minimum. It leaves open how to combine that guarantee with an upper bound on the other scores.

## Playing for the minimum

Label the untouched negatives 0 through 4, the negative endpoint 5 and $z$ by 6. Their current scores are $-1,-1,-1,-1,-1,0,0$. Play on the clique of these seven and the spoke $az$ alone. Allow Alice additionally to increase just one of the seven scores by one at will on a turn, or to pass. This covers every actual move, since any other edge meets the seven at most once.

For any first blue edge inside the clique, Bob can reach a score at most minus three just after an Alice reply within seven blue-red rounds. Six rounds suffice with first edge 01. Use the four representatives 01, 05, 06 and 56 under permutations of 0 through 4. The recursion below checks these statements.

In real play the number of unplayed incidences at this leaf has the parity of its score, since final scores are even. If odd, take any one now in blue. If even, the current score is already at most minus four. Split the remaining incidences in pairs. Whenever Bob has a free move he can take an edge elsewhere, or open a pair himself if needed. This keeps at least one blue in each pair. The conclusion follows regardless of the center score.

## Ruling out other sets and openings

As in [the test with the last spoke conceded](sevenbound.md), Alice can protect a prescribed floor of minus two if she passes the fixed test with colors exchanged. The initial slack is two plus the current score. Split crossings to the complement in pairs at each vertex, keeping one single for odd multiplicity. Include the last spoke as one such crossing when applicable.

This works with Alice playing second for all 791 other sets. For the distinguished set, consider each of the 45 first blue moves not inside it, including $az$. First record its effect in the actual game and only then split the remaining crossings. Alice gets a projected opening of her choice. The same test works after a suitable opening in every case. The [spare move rule](adaptive.md#1-a-stronger-game) applies since her floor requirement is monotone in red.

## Verification

Run the [checker](minseven.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 minseven.cpp -o "$work/check"
"$work/check"
```

The two floor tests use [the direct fixed recursion](replay15.cpp) and check 975,754 blue choices in total. The function `force` starts again from the original position and checks every reply for each proposed blue action, stopping when one action succeeds. It distinguishes the center from the seven leaves. Each cache key includes the remaining round count, all seven scores, the free spoke bits and the free graph. The cache is reset for each of the four prescribed openings. We obtained 2,838,765 calls and 174,467 stored positions over the four tests.
