# Two limits on defenses in the marked game of order ten

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In $P_{10}$ Alice and Bob alternate claiming one edge of $K_{10}$, Alice starting in red. Use the signed score $D_i$ equal to red degree minus blue degree plus a bonus of two at vertex zero. Alice wins if $\max D_i+\min D_i>0$ at the end. Bob wins ties. A round consists of a red and a blue move. Final scores are odd and sum to four.

This is the exact remaining game after [one exterior opening on fourteen vertices](profiles.md#1-playing-the-exterior-first). A blue win in $P_{10}$ would also imply one on $K_{14}$ by the [adaptive transfer](adaptive.md). The two results below concern **all** defenses in $P_{10}$. The [joint target strategy](joint.md) gives Bob a win despite these restrictions.

## 1. Three high scores

**Theorem 1.** Alice can force at least one score above three or at least three scores at least three. In particular every [strategy keeping all scores at most three](cap.md) permits a play with at least three scores equal to three. In the stated exterior opening Alice can therefore force a red degree of at least nine or at least three red degrees of at least eight, regardless of Bob's continuation.

This does not force any particular loss profile. If Bob obtains a score of minus three, he wins against a maximum of three.

**Proof.** At the start of an Alice turn, writing $f_i$ for the free degree, she can ensure a final score at least $D_i+(f_i\bmod 2)$ at any chosen vertex. She takes an incident edge whenever possible. Each blue move can remove at most one such edge.

Consequently any current score above three suffices. Two vertices at three joined by a free edge also suffice. Alice takes that edge and Bob cannot touch both vertices, so at least one score stays above three for her next turn, or the game ends with that property.

Suppose two vertices are at three and a third is at two or more. It remains to consider the case with maximum three and no free edge between any two threes. Whenever Alice plays at a vertex at three, Bob must answer at that vertex or allow a score above three by the preceding argument. Such a vertex has even free degree since the final score is odd.

* With three vertices at three, Alice exhausts their stars one after another. The other two stars are unaffected during the first, and likewise for the second.
* With two at three and one at two, if the latter has a free edge to either of the former, Alice takes it. A compulsory answer at the endpoint that was at three leaves all three vertices at three. If a free edge still joins two of them, use the preceding two-vertex attack. Otherwise use the three-star argument. If the vertex at two has no free edge to either of the threes, she first exhausts the two stars at three. The third vertex is untouched, and its free degree is odd. Focusing on it gives at least three.

The remaining step is the [finite certificate](certificates/degree/P10.triple.gz). From the initial board it reaches one of these conditions against every blue defense. The [verifier](replay_triple.cpp) rejects an unresolved position after 22 rounds. It accepted 77,526 red choices, 1,692,276 blue replies, 303,157 leaves with a forced breach of three and 1,185,917 leaves using the three-vertex argument.

## 2. Choosing a threshold and a weighted average

A completed blue win can always be justified by one of the following statements about its final scores.

* Every score is at most one. Some score is then at most minus one since the sum is four.
* For an odd $h$ from 3 through 9 and nonnegative weights $p_0,\ldots,p_9$ of sum one, all scores are at most $h$ and $\sum_i p_iD_i\le-h$.

Indeed in the second case one may use the red maximum and put all weight on a minimizing vertex. Conversely at least one score is no larger than the weighted average, so each statement suffices for a blue win. A red maximum above nine would be a strict win for Alice since all scores are at least minus nine.

**Theorem 2.** Bob has no strategy that, by the end of round nine, can select one such statement and guarantee it against all subsequent play. The selection, including both $h$ and the weights when applicable, may depend on the entire history so far. Even allowing real thresholds in the second statement does not help. Round down to the largest odd integer at most the proposed threshold, weakening the weighted bound and preserving the upper bound on the odd final scores. A threshold below one is impossible by the sum of the scores. From one up to but excluding three use the first statement. Above nine the weighted average cannot be low enough.

**Proof.** We first give a necessary condition at an Alice turn for enforcing final upper bounds $b_i$ on the scores. Set $s_i=b_i-D_i$. Let $Z$ consist of vertices with $s_i=0$, and $N(i)$ be the free neighbors of $i$. Necessarily

```math
 s_i\ \ge\ |N(i)\cap Z|\qquad\text{for every }i.
```

Negative slack loses the bound by focusing on one star. If two vertices of $Z$ are joined by a free edge, Alice takes it and Bob cannot restore both bounds, again allowing a star attack. Thus we may suppose $Z$ independent in the free graph. For a vertex $i$ outside $Z$, Alice takes its free edges to $Z$ one at a time. Bob must reply at the tight neighbor just touched to avoid negative slack. He cannot touch $i$ with that reply and cannot affect any other tight neighbor by independence. Each such round therefore consumes one unit of slack at $i$. This proves necessity.

A second necessary condition is that the **current** weighted sum be at most $-h$. Alice can prevent a decrease by always taking a free edge $ij$ of greatest weight $p_i+p_j$. Each blue reply subtracts at most what the previous red move added. The last red move also has nonnegative weight.

At the end of round nine the [threshold verifier](replay_threshold.cpp) checks failure of the first condition for all bounds equal to one. For each larger $h$ passing the first condition with all bounds $h$, it checks that every current score is at least $-h$, with at most one equal to $-h$. The only possible weights then put all mass on a unique vertex $v$ at $-h$, if one exists. In those 1,442 cases the verifier checks failure of the first condition with $b_v=-h$ and all other $b_i=h$.

An earlier position after $r<9$ rounds is accepted if the necessary condition fails for all bounds equal to three and

```math
 \min_i D_i-(9-r)>-5.
```

Alice then follows the attack for the bound of three. Should she reach round nine in the middle of it, the same attack still forces a breach of three. No score can have fallen to minus five by then, since a round lowers any given score by at most one. Thus at round nine no larger odd threshold with a weighted average can be guaranteed either, by switching to the greatest-weight rule. This rules out a choice at round nine, which also rules out choosing earlier and carrying the guarantee forward.

From the initial board the [certificate](certificates/degree/P10.threshold.gz) reaches one of the failure tests against every blue defense. Replay accepted 166,204 red choices, 4,742,660 blue replies, 588,702 early leaves and 3,708,488 leaves at round nine. The result allows that Bob might keep several options available and select between them later.

## 3. Reproduction

Run `sh check_threshold.sh` with a C++17 compiler and gzip. Both verifiers start with ten vertices, all edges free and $D=(2,0,\ldots,0)$. At each new non-leaf the next byte specifies Alice's edge $ij$ by $10i+j$, with $0\le j<i<10$. The verifier checks legality and recurses on **every** blue reply in increasing code order. A state can be reused only after all its children pass. Equality of keys means equality of the complete free graph and all scores under one permutation. The number of rounds is determined by the free edge count. Thus induction on the remaining rounds certifies the claims independently of the search ordering. Illegal moves, missing bytes and trailing data are rejected.

To repeat the [triple](make_triple.cpp) and [threshold](make_threshold.cpp) searches with GCC or Clang, use

```sh
work=$(mktemp -d)
for test in triple threshold; do
    c++ -O3 -std=c++17 "make_$test.cpp" -o "$work/generate"
    c++ -O3 -std=c++17 "replay_$test.cpp" -o "$work/check"
    "$work/generate" "$work/data"
    "$work/check" "$work/data"
done
```
