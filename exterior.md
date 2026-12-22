# When adaptive exterior play reduces to fixed pairs

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), the signed score of a vertex is its red degree minus its blue degree. Bob wins exactly when the largest signed score plus the smallest is nonpositive. Our [earlier reduction](adaptive.md) used a game $P_m$ that adds two to the signed score of one designated vertex. We ask how far this reduction can be extended by allowing adaptive play on the exterior edges. We prove an equivalence for every even number of exterior vertices. The unrestricted game remains open.

## 1. An even multiset game

Alice and Bob take one vector at a time from a finite multiset $M$ of even cardinality, Alice first, until it is exhausted. All vectors are integral and have the same coordinate sum. Let $S$ be the sum of Alice's vectors minus the sum of Bob's. A type is a distinct vector, and it is odd if its multiplicity in $M$ is odd.

**Theorem.** Fix an integral vector $h$ with coordinate sum two. Bob can guarantee $S\le h$ coordinatewise exactly in the following cases.

* All types have even multiplicity and $h\ge0$.
* Exactly two types $a,b$ have odd multiplicity and $h\ge |a-b|$ coordinatewise.

In the second case the two types differ by moving one unit from one coordinate to another, and $h=|a-b|$. In both cases Bob can pair the moves in advance and answer on the mate.

**Proof.** Any winning bound must be nonnegative. For each coordinate separately, Alice can always take a vector maximizing that coordinate among those remaining. Her value then dominates Bob's in each round.

The proposed conditions suffice by pairing equal vectors, with one mixed pair when there are two odd types. For necessity use induction on the even number of vectors, starting with the empty multiset. If Alice takes $a$ and Bob replies with $b$, the new bound is $h-a+b$, still integral with sum two.

Suppose there are two odd types $a,b$. Let Alice take $a$ and denote Bob's reply by $f$. When $f=b$, nonnegativity gives $h\ge a-b$. Otherwise the remaining odd types are $b,f$, so induction gives

```math
 h\ge a-f+|f-b|\ge a-b.
```

Opening with $b$ instead gives the reverse difference as a lower bound. Thus $h\ge |a-b|$. Two distinct integral vectors of the same coordinate sum differ by at least two in the sum of absolute differences. This proves the claimed equality and form.

Six or more odd types are impossible, since at least four would remain after the first two moves. It remains to exclude exactly four odd types. For each such type $a$, choose a successful response $f(a)$ to an opening of this type. It must be another of the four types, since the remaining multiset can have at most two odd types. Denote the two left odd by $b,c$. The two-type conclusion gives

```math
 h=a-f(a)+|b-c|.
```

Here $|b-c|$ has two entries equal to one, all others zero. Follow $f$ until a directed cycle occurs. Summing the equations around the cycle cancels the differences, so $h$ is the average of the corresponding zero-one vectors. Since $h$ is integral, each of these vectors equals $h$. This forces $a=f(a)$ on the cycle, a contradiction.

## 2. Applying the theorem to a core

Consider $K_{m+2r}$. After an opening of whole rounds leave an untouched induced $K_m$ as core. Partition the $2r$ exterior vertices into $r$ pairs. Choose a fixed exceptional vertex $x$ of the core. The remaining exterior game consists of all free edges outside the core, including crossing edges, played separately with Alice first. Require the total signed score on each exterior pair to be nonpositive. Require the exterior contribution to each core score to be nonpositive, except that $x$ may get up to two. All bounds include the opening. They suffice if Bob can win $P_m$ in the core.

Give each exterior vertex pair one coordinate and each core vertex one coordinate. The vector of a move counts its endpoints at each coordinate. Every move has coordinate sum two. Subtract the opening contributions from the required upper bounds to get $h$. Its sum is still two since the opening had equal numbers of red and blue moves. The number of remaining exterior moves has the parity of $2rm+r(2r-1)$, hence of $r$.

* For even $r$, Section 1 applies directly. Bob can achieve the required bounds if and only if he can do so with fixed move pairs, all but at most one consisting of identical vectors.
* For odd $r$, the exterior moves have total signed coordinate sum two. Every upper bound must be met exactly, so the [odd exact target lemma](adaptive.md#6-a-limit-of-the-transfer) applies. Bob can succeed exactly when one type is odd and equals $h$. Pair equal vectors and leave one copy of this type for Alice. In the actual alternating game, if Alice picks the singleton and moves remain, Bob takes any other move and makes its mate the new singleton, as in the lemma. If Alice takes the last exterior edge, Bob uses the [interleaving rule](adaptive.md#1-a-stronger-game).

Thus replies adaptive to the history of the separate exterior game cannot improve on these pairing certificates for the specified bounds. No such restriction is imposed on the strategy inside the core. This argument also allows previously played edges inside the core if the *exterior* opening itself still has equal color counts. In that case the internal position must be analyzed separately.

## 3. Why a direct induction on the marked game fails

Write $P_N$ for the game on $K_N$ with two added to the signed score at a specified vertex $x$, Alice first. If one of $P_{n-4},P_{n-2},P_n$ is a blue win, the [opening in the earlier note](adaptive.md#2-two-and-four-extra-vertices) proves a blue win at ordinary order $n$. An attractive induction would be to reduce one marked game to another.

**Obstruction.** Fix $s\ge1$ and $N\ge4s+1$. Bob cannot force a reduction of $P_N$ to $P_{N-2s}$ of the following kind. After some whole rounds, he chooses an untouched core, $s$ exterior pairs and one fixed exceptional core vertex. The independent exterior game must satisfy the bounds in Section 2, counting the original bonus at $x$ in its group, whether $x$ is inside or outside the core. The new exceptional vertex need not be $x$.

If $s$ is odd, the final exterior coordinate sum including the initial bonus is four, whereas the allowances sum to two. Now take $s$ even. The remaining exterior moves are even in number, so each bound must be met exactly. After subtracting the opening and the original bonus, the required target has coordinate sum zero. It must itself be zero by the greedy coordinate argument of Section 1. Hence the opening contributions including the bonus are already equal to their allowances.

Moreover, in an even game with exact target zero, the second player must be able to answer each first move by an equal vector. Indeed the residual target still has sum zero and must again be zero. Induction therefore forces all remaining multiplicities to be even. In particular every exterior pair must have its internal edge already played, since that edge is alone of its type. This excludes commitment at the start.

Alice opens with any edge. Reserve one vertex touched by the first blue reply but untouched by red. Alice extends her red matching to $2s-1$ edges avoiding the reserved vertex. Among the unreserved vertices not yet touched by red there is at most one blue edge after round one. If there is one, match one endpoint to a third available vertex, otherwise match any two. This preserves the invariant even after Bob replies. At the last extension at least $4s+1-2(2s-2)-1=4$ vertices are available.

During this phase the exceptional core vertex must be $x$ itself, since no other vertex has signed score two. Therefore all opening contributions without the bonus must be zero in their respective coordinates. The reserved vertex cannot be in the core because it has negative score. It cannot be in an exterior pair either, since its internal edge would be blue and the pair would have at most one red incidence against at least two blue incidences.

After the matching Alice chooses three vertices untouched by red and takes free edges of their triangle until all three edges are played. A completed triangle together with the matching needs $2s+1$ vertices to cover all played edges, prohibiting commitment forever. At any intermediate commitment after Alice has played a triangle edge, exactly one endpoint of each matching edge and one triangle vertex must be exterior. Thus all red edges go to distinct core vertices. Only $x$ can be the exceptional core vertex, so all unmodified coordinates still have to be zero. Every red edge requires a separate blue edge to balance its core endpoint. There are also $s$ internal edges of exterior pairs, necessarily blue. This exceeds Bob's move count and proves the obstruction.

In particular this method cannot reduce $P_{10}$ to either $P_8$ or $P_6$. The statement concerns the transfer rule, irrespective of the winners of the games. A reduction that allows preplayed core edges or couples exterior responses to the internal scores is outside its scope.

Run `python3 -B exterior_examples.py` to test Section 1 on 109,104 small games and the [row strategy](rows.md) on exteriors of four, six and eight vertices. These tests are illustrative.
