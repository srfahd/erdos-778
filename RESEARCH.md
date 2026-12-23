# Erdős 778 · Research log

**Current status.** The [proof index](README.md) covers the second question for every integer greater than three. For (iii), Bob wins for [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md), [16](win16.md), [17](win17.md), [18](win18.md), [19](win19.md), [20](win20.md) and on a [set of lower density at least three quarters](degree.md). The first unclassified order here is 21. The new strategy for order sixteen avoids the triangle entirely. The earlier [triangle reduction](sixteen.md) has three [first-move types](triangle.md). Bob wins 23, while 03 and 34 remain open here. [Position A](responses.md) and [position B](extra34.md#alice-wins-b) under the 34/56 policy are wins for Alice. [Bob wins E](responses.md#the-last-branch-after-37) with variable thresholds. The [opening checker](transfer.md) connects labeled openings to the earlier certificates and the new [standalone proof reader](replay15.cpp). The general questions (i) and (iii) remain open here. The entries below are chronological.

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

## Obstacle after the first submission

At 21 vertices, already the configuration bound for five recruits, one red edge incident to 0 and none incident to 1 gives 66,592, exceeding the threshold of 59,049. This is a failure of the upper estimate. It is not a losing position. The formula can be checked with the functions in check.py using T(19,5,8,0) − 3 binom(17,3) + 2 binom(16,2) + T(14,4,6,1) + T(13,4,6,0). The next step is to preserve more of the forced red and blue incidences in the compression or find a six-clique opening with comparable control.

## Follow-up · 21 December 2026

We looked for a stronger opening, starting at 21. The candidate builds a blue six-clique. The key small boards are a complete graph on six vertices with one edge unavailable and a complete graph on seven vertices with a matching of three unavailable. Bob moves first on each board. A search with four blue turns succeeds on both, even when Alice plays on the board after each turn.

Ignoring all blue exclusions and keeping just the total number of red edges fails badly. Sixteen red moves could already contain a red six-clique. Shifting within two blocks of vertices gave a preliminary bound through 35. A cleaner estimate preserves the exact number of vertices incident to a red edge. Every connected component after the resulting restricted shifts has a universal vertex, which then permits every shift within it. This gives a candidate through 40. Next, check the reduction, the timing and the support enumeration independently.

In parallel we are investigating a sequence of nested blue stars with greedy replies to Alice outside the active vertex set, and the obstruction to matching newly touched vertices in the one-against-two game.

## Results of the follow-up

* In [the extension](extension.md), shifts only at distance one or two preserve every component and its edge count. This gives five certified bounds up to 40. At 41 a component with thirteen red edges on six vertices occurs in every exceptional row. Closing its two missing edges cuts the exceptional bound to 14,229,888, below 14,348,907.
* [The star argument](stars.md) gives an explicit uniform range. An earlier version discarded unused choices at the end of each star and reached 453. Carrying these choices over and ending with two small hand strategies gives 136. The case of a perfect matching with two carried choices needs a parity check.
* [The refinement](refine.md) proves the additional ranges with a recursion for attack and a second reserve for defense. The reserve must keep tracking the edges from the first retired vertex even if the primary weight has vanished. This makes the polynomial at the second retirement affine in each edge factor. Exact maximization at the endpoints gives the certificate.
* A possible shortcut was to take the edge between the two remaining red neighbors whenever a vertex retires with two such neighbors. This would limit the unpaid red edges sharply. It also consumes blue choices that the matching strategy needs. In particular Alice can leave many matched vertices at a phase boundary. A direct count that treats the initial matching as a credit has the wrong sign.

The literature search included the sources at the start of this file, the [original large-order preprint](https://zenodo.org/records/21813052), its [formalization](https://zenodo.org/records/21940324), the forum, and searches for the problem number, game, authors and bias. The asymptotic conclusion is known. The finite reductions here use a different attack. No source found in these searches gives the same coverage. This is not a priority certification.

### Adversarial checks

Independent AI reviewers checked the component argument and recomputed the bounds using threshold-graph construction sequences, also checking the small games with all replies and passes. A separate review of 41 reproduced the seven exceptions and four possible marked sums. Reviews of the stars checked the two terminal strategies and the parity case. An initial hand strategy for seven vertices had the wrong deficits on the base connections. The second blue turn in the corrected strategy takes 36 and 46. Other reviewers checked the second-retirement reserve, repeated its sums in rational arithmetic and reproduced the three attack starts without using the hand threshold as a shortcut. There is no claim of external acceptance, human refereeing or machine-checked formal proof.

## Follow-up publication

The site acknowledged the [partial follow-up](SUBMISSION2.md) under reference **d2tkbx** on 21 December 2026. The notes and code sent for review are pinned to [c69f076](https://github.com/srfahd/erdos-778/tree/c69f076a7ae9f2f44dd683384288f1a161c6b6c2). The submission is in the queue. No verdict has been received in this session.

## Remaining obstacles after the second submission

Run [boundaries.py](boundaries.py). The simple six-clique inequality at 42 with eight recruits gives 16,458,323 against 14,348,907. At 72 the scaled reserve inequality with target nine is 1,225,838,325,712 against 1,129,718,145,924. The attack recursion itself gives no certificate for a nine-clique on 56 or a ten-clique on 86. These are limitations of the bounds only.

For 42–56 the next experiment is to recruit until a subset carries a matching permitting the five-clique attack of refine.py with two blue choices. This would give seven with the anchors. Each failed test forces internal red edges. The main obstacle is controlling their concentration during the longer opening. For 72–86 the next step is to bound the maximum load at the second retirement more sharply, or improve the size of the surviving board by allowing a controlled red path instead of only a matching.

## Closing the finite gaps · 22 December 2026

Working on 42–56 and 72–86. A two-center version of a star lets Bob buy two clique vertices at once. Three small terminal subgames for a blue five-clique are enough for the new attack recursion to reach 47 and 72. The local search first conflated distinct families of targets in a heuristic cache. Those paths were discarded. New certificates store the actual blue choices. A separate deterministic checker uses exact equality of the whole family after relabeling, and needs none of the search heuristics. The three checks cover 367,652 distinct blue decisions. Next steps are to review the global red accounting, and cover 42–46 by an opening for seven vertices.

### Results and rejected approaches

* [Two centers](centers.md) cover 47–56 and 72–86. The terminal board can have more red edges than the original degeneracy argument permits. Charging the same bound at every retirement would be unjustified. Instead, leave the terminal board intact. A final red clique of the target size would have to meet an earlier retirement, and the terminal vertices cost at most two extra powers of three. The resulting inequalities are strict.
* [The seven-clique opening](seven.md) covers 42–56, independently of the two-center recursion. Counting only the allowed number of turns gives up to 27 red edges, enough for a red seven-clique. The useful quantity is the time to finish minus the number of local replies. With nine vertices this is at most five. A failed earlier test then limits how much a dangerous seven-set can overlap the small board.
* Ordinary shifting can create a red seven-clique. The potential calculation singles out five dense component types **before** shifting. Simply dropping the treatment of the nine-vertex component with 23 edges failed even on the board padded only to 46. The final calculation on 56 keeps the exceptions and gives at most 10,043,050,695 against 10,460,353,203.
* For 4–7, [small.py](small.py) gives a self-contained reproduction of the known triangle wins. The full proof therefore needs no external strategy file or external large-order theorem.

### Reproducible experiments

Run `python3 -B verify_all.py` for the checks used by the proof. A separate [Python replay](replay.py) uses sets of edges and explicitly examines every edge of the surviving union and a pass. It can be run with `python3 -B replay.py`.

To reproduce the **discovery** step, [search.cpp](search.cpp) tries promising blue pairs using row weights and a cache of fingerprints. A collision, a cutoff or the limit on the number of pairs tried could affect that search. Neither the checker nor the proof relies on its correctness. These commands produced byte-identical copies of the certificates.

```sh
set -e
work=$(mktemp -d)
c++ -std=c++17 -O3 -Wall -Wextra -pedantic search.cpp -o "$work/search"
for n in 9 10 11
do
    "$work/search" "$n" > "$work/k$n.txt"
    cmp "$work/k$n.txt" "certificates/k$n.txt"
done
```

### Review of the combined proof

Separate AI reviewers checked the local games, the two-center recursion, the opening and the potential. Independent replays in Python and C++ reproduced the decision counts and the three pairs of bounds (9,5), (8,5) and (8,6). The main checker now requires all three bounds. The Python replay checked 5,820,856 local replies, including those leaving immediate wins. The C++ checker rejected test files with a duplicated blue choice, premature end of file or an extra character. Another calculation used a split-graph generating polynomial and different complement enumeration to reproduce the support bounds, anchor terms and all eight maxima. The largest occurs at 16 recruits, three red edges at the anchors, 24 on nonanchors and all three anchor edges incident to 0.

A reviewer of the earlier ranges rechecked the local games, shifted components, exceptional rows at 41, attack thresholds and reserve inequalities. A further reviewer examined the combined proof and independently recomputed the small games and certificates. The text now specifies that the support estimate uses the previous failed test, explains the contribution of the first three red moves, and uses two vertices with the isolates to improve the concentration bound. No substantive objection remained in these reviews.

The search for prior results was repeated using the problem number, game, bias and authors. The [tracker](https://erdosproblemaday.com/problem/778) and [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) were checked again. No prior full proof of the second question was found. Priority and external acceptance remain unconfirmed.

### Submission for all orders · 22 December 2026

All 27 tracked files in the [public archive](https://github.com/srfahd/erdos-778/tree/278f1725f9f77ba8e4ad1acf9042ff675a6461a3) matched the working copy. A fresh run from that archive passed the finite checks. The site acknowledged the [combined submission](SUBMISSION3.md) with reference **wnfcdu** and placed it in the queue. The claim concerns every order of game (ii). The two one-edge-each games remain outside its scope.

Next step when a verdict arrives is to record it here, reproduce any objection against the submitted revision, and answer it with a checkable correction if needed. No external verdict has been received at submission time.

## One edge per turn · 22 December 2026

### Questions and prior work

The [original statement](https://www.erdosproblems.com/778) and the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) agree. Starting with Alice, each player takes one unclaimed edge per turn. Ties go to Bob in both questions.

* In (i) Alice needs a strictly larger clique. Does Bob win for all $n\ge3$?
* In (iii) Alice needs strictly larger maximum degree. Which orders does she win?

[Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) proved lower densities at least $3/4$ for the clique game and $2/3$ for the degree game. We checked their transfer arguments in Sections 2–3. [Cambie and Provoost](https://arxiv.org/abs/2505.03497) strengthened the range of the clique transfer by three, and conjectured in particular that Alice wins the degree game only at 2 and 3. The [tracker](https://erdosproblemaday.com/problem/778) reports both games through eight vertices. A search by author, problem number, maximum degree, game, density and pairing strategies found no earlier proof of the specific results below. The search cannot certify novelty.

### Degree game

[degree.md](degree.md) proves a lower density of at least $3/4$ for Bob wins. The new ingredient is a transfer by three except when the starting order is 3 modulo four. A strict winning strategy in the smaller game can be used by Bob in a core. A pairing outside the core keeps the additional red degree under control. Two gaps of length three must be separated by a gap of length at least five. Consequently the exception does not lower the resulting density estimate. [degree.py](degree.py) checks the finite openings and the exterior inequalities through core order 12.

The difficult residue has a genuine obstruction to the numerical estimate. Write $m=2k+1$ with $k$ odd. A strict blue win with only one blue degree $k+1$ and all others $k$ is compatible with the total number of edges. For example, on the cyclic group of order $m$ take the edges at distances 1 through $(k-1)/2$ in blue. The unused edges of distance $k$ form a cycle, since $k$ and $2k+1$ are coprime. Take alternating edges of this odd cycle starting and ending at the same vertex $x$, so that $x$ is covered twice and all others once. This gives exactly the stated degrees.

In case II of the transfer, let $x$ be one of the two vertices already joined to $v$ in red. Split the pairs from $p,q$ to the core and to $v$ evenly between the two centers, so each gains $k+1$ red edges. Give $v$ the singleton and one red edge per remaining pair. Then its red degree is $k+3$, and the largest blue degree is only $k+2$. This is a terminal coloring consistent with the local inequalities. Whether Alice can force that coloring against a suitable core strategy is a different question.

[degreepair.md](degreepair.md) determines the fixed pairing case completely. For $n\ge2$ only $K_5$ admits such a winning strategy for Bob. For large orders even an initial adaptive opening confined to a sufficiently small set of vertices does not suffice. [degreepair.py](degreepair.py) verifies the finite profiles and enumerates through $K_6$ with a fixed singleton when needed.

An attempted induction removed two vertices at a time and paired their incident edges to each remaining vertex. A red edge inside a removed pair leaves an excess of two in its signed degree sum. A blue edge can absorb this excess, but may leave a vertex in the core with two red incident edges and no compensating blue one. This breaks a direct induction from a tie. A concrete next step is to classify the smaller game with this extra degree at one marked vertex and a compensating blue first move.

Another idea was to run two strict first-player strategies against each other. When their prescribed moves are different, each strategy gets the other's move as the reply. We hoped a unique common winning move would have to be isolated in the graph of unclaimed edges. A six-vertex position refutes that condition alone. Let the red edges be 14, 01, 45, 25, 02, 05, leave 23, 34, 35 free and color all others blue. The red minus blue degrees in label order are $(1,-1,0,-2,0,2)$. Whichever color moves first can force strict victory by taking 35. The other two moves then split, giving maximum and minimum signed degrees $(3,-1)$ for red first or $(1,-3)$ for blue first. If the first mover chooses 23 or 34 instead, the opponent takes 35 and forces equal maxima. An argument based on the simulation would need a further invariant excluding this type of position.

### Clique game

[pairing.md](pairing.md) rules out any fixed pairing strategy for Bob on sufficiently large boards, even allowing an initial segment of adaptive replies. The proof first extends triangles into larger sets containing no pair. If every such clique had a clique as its forced image, the map on edges would have to come from an involution on many vertices, forcing a fixed edge. The final random orientation proves existence for each proposed pairing. It does not supply a strategy against unrestricted play.

A direct attempt at a transfer by four encounters a separate problem. Suppose Alice plays four disjoint edges and Bob wants four extra vertices whose removal leaves no red edge in the core. He must choose one endpoint per red edge. If he has made a blue first move in the core, at most three internal edges of those four vertices are blue. [pairing.py](pairing.py) checks all 42 such patterns. In each, with Alice next to move on those four vertices, Bob cannot guarantee the red edges on them form a matching. This rules out the immediate version of the construction. It leaves open more flexible uses of the same four vertices.

We also tried switching the identity of a vertex in the smaller game. With blue path $a,b,c,d$ on the four extra vertices and an earlier red edge $dD$ into the core, Alice can take $ad$. After Bob takes $ac$ she can take $bd$. Bob would like to swap $d$ into the core in place of $D$ and join $D$ to two vertices of the triangle $abc$. Alice can delay $bd$ until the simulated game has used $D$. Moving a previously used vertex can destroy the guarantee of the simulated strategy. A next step is to find a way of preserving blue cliques through that substitution or to replace the red matching condition by bounds on common neighborhoods.

A further rotation helps on one branch. Starting with red edges $aA,bB,cC,dD$ and blue path $a,b,c,d$ plus a disjoint blue opener, answer $ad,Dc,Cb$ by $aD,DC,aC$. The blue triangle on $a,C,D$ meets all these red edges except $bB$. On the vertices outside that triangle the blue path $b,c,d$ and the disjoint opener can represent several possible first responses to $bB$. They do not realize a disjoint opening followed by a response joining the opener to a fresh vertex. The construction also needs to account for deviations before this branch is reached.

### Review

Independent AI reviewers checked the transfer, the exceptional parity and the density count. They also reviewed the two fixed pairing results, including the overlap equality case at nine, the probabilistic estimates, and the reductions after an adaptive opening. A second review reproduced the numerical thresholds and all three Python checks. These are partial results, with no external verdict claimed.

### Publication of the one-edge-each results

Erdős Problem a Day acknowledged the [partial submission](SUBMISSION4.md) on (i) and (iii) with reference **ue68sd** on 22 December 2026. All 34 files in the [public archive](https://github.com/srfahd/erdos-778/tree/8ac2617069a4521ec25b9758167e47300a26943b) matched the working copy. All three checks ran again from that archive. The submission is in the queue. Record the verdict when available. The next mathematical steps are the marked-vertex game for (iii) and a transfer that copes with early use of the replacement vertex for (i).

## 2026-12-22 · Adaptive play in 778(iii)

The [problem](https://www.erdosproblems.com/778) and the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) use a strict comparison for Alice. [Cambie and Provoost](https://arxiv.org/abs/2505.03497) conjecture the answer 2 and 3. The [tracker](https://erdosproblemaday.com/problem/778) reports JVMAI's certificates and a separate search through eight on 16 December. Searches by title, problem number, maximum degree, star game and order nine did not locate a published classification beyond this range. This is a report of what was found, with no claim of priority.

The [new note](adaptive.md) proves that Bob wins from 4 through 13. It gives one strategy on each of six small boards. A signed bonus of two for Alice at one vertex of a core of order $m$ makes it possible to play the same strategy on ordinary boards of orders $m,m+2,m+4$. The last step depends on the first move Alice makes outside some protected edge pairs. It is compatible with the earlier negative theorem on fixed pairings because Bob also plays adaptively on the core.

### Route to the transfer and rejected approaches

We began by trying to cap Alice's maximum degree at a fixed number. A threshold alone misses wins in which Bob also gets a high degree. In a separate search we removed a pair of vertices after the first round and kept a single outstanding move worth one at the marked vertex. A minimax search in this larger auxiliary game worked through core size eight. Keeping that move as a choice reduced the next two rounds to a list of six weighted games. The present opening replaces that list with a single bonus by pairing the outstanding move with a crossing edge. The bonus can also be used from the start by conceding the outstanding move. The supplied proof and certificates only need the resulting simpler game.

A naive induction through consecutive marked boards already fails at size six. The command `degree-example/make P6 degree-example/trial` after building the example in the note reports a red win. That observation concerns the auxiliary game only. The ordinary order six certificate gives Bob the win.

Another attempt was to repeat the transfer with three exterior pairs. Section 6 rules out even adaptive responses on an independent exterior under the same coordinate bounds, for every odd number $r\ge3$ of pairs and $n\ge4r+1$. The sum of the allowances is exactly the total that has to be distributed. A prescribed vector in an odd alternating game forces a parity condition that Alice can violate with a matching followed by a triangle. This includes the tempting direct reduction from 14 to 8. The argument does not rule out a changed core, moving the exceptional vertex during play, or using the actual core scores when choosing exterior replies.

### Reproduction and review

Run `sh check_degree.sh` to check all six compressed certificates. Two implementations agreed on every row. The independent reviewer used red and blue degrees and a packed key. The replay for the marked order-nine board stored 50,535,471 positions and checked 36,863,930 blue choices and 45,761,282 leaves, with additional cache hits. Section 4 records the other counts. The generator is dispensable for verification. Running `python3 -B adaptive_examples.py` checks all residual first moves through core order 32 and 3,108 vector multisets. These tests are separate from the proofs of the two general arguments.

An adversarial reviewer checked the simulations and the verifier, reran the small games with address and undefined-behavior sanitizers, and tested rejection of malformed files. We made the hash return type explicitly 64 bits, included the standard header defining EOF and documented the effect of move ordering on fresh certificates. Further reviewers examined the obstruction, including the availability of the matching moves and the triangle endgame.

The next concrete target is $P_{10}$. First branch on whether the opening red edge meets the marked vertex. Look for an adaptive reduction to **partly played** eight-vertex cores, keeping the already colored internal edges and scores in the state. If a red strategy is found in this stronger game, return to order 14 with the outstanding crossing edge still playable. A red win in a stronger game cannot refute the ordinary conjecture.

### Preliminary tests for order 14

Consider $P_{10}$ with bonus at $a$. Suppose the first four moves are $ab,ac,ad,ae$ in that order. One might set $c,e$ aside and concede their common edge as red. Their current sum is $-2$, so this is allowed if the remaining common incidences are paired as usual. The resulting eight-vertex problem has scores $2,1,1$ at $a,b,d$, with $ab,ad$ unavailable and Alice to move. The search reports a red win here. Thus this attempt to answer repeated attacks on the marked vertex looks unpromising. We also tried three other residual boards. All four outputs are experimental, without red certificates, and do not enter any theorem.

To reproduce, replace the `main` function in **a temporary copy** of `make_degree.cpp` with the following code and compile with `c++ -std=c++17 -O3`. Each input starts a new process. Pass one digit 1 through 4 as the only argument. Case 2 is the position just described after relabeling $d$ as vertex 2. The signed scores are set explicitly, so deletion of occupied edges must not add them a second time.

```cpp
int main(int argc, char** argv) {
  if (argc != 2) return 2;
  n = 8;
  G x;
  for (int i = 0; i < n; ++i) x.g[i] = 255u ^ (1u << i);
  auto remove = [&](int j) {
    x.g[0] ^= 1u << j;
    x.g[j] ^= 1u;
  };
  switch (argv[1][0]) {
    case '1': x.D[0] = x.D[1] = 1; remove(1); break;
    case '2': x.D[0] = 2; x.D[1] = x.D[2] = 1; remove(1); remove(2); break;
    case '3': x.D[0] = 3; x.D[1] = -1; remove(1); break;
    case '4': x.D[0] = 4; break;
    default: return 2;
  }
  cout << (x.solve() ? "red" : "blue") << endl;
}
```

The next step on the repeated attack is to keep both $c,e$ live and test a different second reply, including responses away from $a$.

### Publication of the adaptive results

The [submission record](SUBMISSION5.md) gives the message and sources sent for review as a partial result on (iii). The site acknowledged receipt on 22 December 2026 under **q8p99j**. There is no verdict yet. All 46 files from the [submitted revision](https://github.com/srfahd/erdos-778/tree/e40579b28b769025e60abfec645e04a6e09b0bad) matched a fresh public download. From that archive the example script passed and the six certificate replays took 124 seconds altogether on the test machine. The peak reported resident size was about 5.7 GB. The later exploratory tests for order 14 do not form part of that submission.

## 2026-12-22 · Three approaches beyond order 13

We revisited [778(iii)](https://www.erdosproblems.com/778), the [formal star game](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and the [tracker](https://erdosproblemaday.com/problem/778). The papers of [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497) remain the starting points. Searches for the degree game, the two authors' conjecture, the problem number and order 14 did not locate a resolution. The classical Maker–Breaker problem of maximizing one player's degree has a different objective. No novelty or priority determination is claimed.

### A moving core

Reassigning the partners of exterior vertices is not enough if one commits too soon to the vertices of the core. The [row theorem](rows.md) proves a loss against every Bob strategy with the indicated guarantees, even allowing partner changes, arbitrary play inside the core and unrestricted use of one exceptional vertex. The proof started with choosing low-degree vertices greedily in every crossing row. A round robin followed by two ordered rows gives a uniform result for exterior size $2r$ and core size $m\ge2r+2$. The final Hall assignment protects Alice's degrees inside the core as well as outside it. This applies when the choice is made up front or after one round with both played edges internal to the exterior. It does not apply to the later choices in the four-vertex transfer.

### Induction on marked games

One blue win in each triple $P_{n-4},P_{n-2},P_n$ would suffice for the ordinary game at every order $n\ge14$. A direct induction using an untouched smaller marked board and independent exterior bounds fails. [Section 3](exterior.md#3-why-a-direct-induction-on-the-marked-game-fails) proves this for removal of $2s$ vertices when $N\ge4s+1$. For odd $s$ the sum of the scores is already fatal. For even $s$ a matching followed by a triangle forces a contradiction. A related result in the same note shows why adaptive choices in the separate exterior game do not improve the fixed coordinate bounds. The key step averages integral vectors around a cycle of replies.

### Computation on ten and fourteen vertices

The full minimax search in $P_{10}$ did not finish. An alternative search on eight vertices with three separate bonus vertices and one pending move at each passed four billion recursive calls with repetitions before we stopped it. Neither incomplete run supplies evidence for the winner. Attempts to require a particular blue vertex to reach signed score $-3$ in addition to the red cap were too costly. Opening searches using partly played eight-vertex cores and independent bounds on the six other vertices also produced no winning certificate.

Dropping the designated blue target leads to a tractable lower-demand game. The [verified certificate](cap.md) ensures that Bob meets his ten individual degree demands. Applied to the ordinary game on 14 vertices, this gives a strategy under which every Alice win must be 8–7 and have one of three degree profiles. [Explicit terminal examples](cap_examples.py) show all three survive the numerical bounds alone. They do not establish that Alice can force them. No win at 14 is claimed.

### Reproduction and adversarial checks

```sh
sh check_cap.sh
python3 -B cap_examples.py
python3 -B exterior_examples.py
```

The generator and the replay program are separate. A clean rebuild reproduced the uncompressed strategy byte for byte on the test machine. Replay accepted 135,882,656 legal blue replies and rejected malformed data, including truncated input, an invalid rank and illegal moves. The examples test 109,104 multiset games and 2, 8 and 52 sorted final profiles for exterior sizes 4, 6 and 8 respectively.

Separate AI reviewers audited the four-vertex opening, the certificate format and pruning, the profile restrictions, the matching and triangle obstruction, the integral vector lemma and the row proof. We clarified the sufficient threshold for Alice's final degrees and the quantifiers on the chosen partition. We replaced a more complicated simulation for the marked induction with the direct argument and had the final range checked separately.

The next concrete computational step is to preserve actual blue degrees at vertices removed by the demand solver. In a branch where the bound of three is secured, first test whether Alice can still prevent every modified score from reaching $-3$. If so, check whether she can also reach $+3$ in that same continuation. Free decisions on moves that no longer serve a demand may change the answer. For the all-orders question the natural remaining candidate is a core with existing edges where Bob may respond across the boundary according to current scores.

### Publication of the order 14 bound and structural results

The site acknowledged the [partial follow-up](SUBMISSION6.md) under **hdh8ca** on 22 December 2026. The external verdict is pending. All 56 files in the [submitted revision](https://github.com/srfahd/erdos-778/tree/6b149c0913869d0b98bec7ea0c5f2a78a76d87b4) matched a fresh public download. On that copy both Python example programs passed and the cap replay finished in 68.64 seconds with a peak resident size of about 632 MB. The order 14 calculation is a sufficient strategy for a conditional score bound only.

## 2026-12-22 · The three profiles on fourteen vertices

Checked the [statement](https://www.erdosproblems.com/778), [tracker](https://erdosproblemaday.com/problem/778), [formalization](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and searches on the maximum-degree game, stars and order fourteen. The tracker still describes one-edge-each computations through eight. [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497) remain the starting references for (iii). No priority claim is made.

### Recovering the actual play

The external pairs can be exhausted first so that the ten-vertex comparison is exact. We retained the real scores and identities of the edges discarded by the cap reduction on its first descent. [All three profiles](profiles.md) can be forced under the stated replies, including when Bob chooses the mates at vertex six adaptively. Merely changing the allocation of these six singles cannot win. Replaying all legal continuations from selected roots distinguishes the six bijections from the other nine partitions. A trial rule choosing the smaller edge in a pair inside the complement of the three low-index edges failed. The verified priority for that pair is 86 before 65 before 96.

### A different pairing

The [repair](repair.md) counts the pairs that must have a common endpoint. It uses a last pair of disjoint edges to force one of two groups of vertices to have a sufficiently negative sum. Hall's marriage theorem supplies Alice's obstruction one round earlier. The exploratory code below enumerates assignments of mandatory pairs followed by arbitrary additional pairs. It tries the first nine and ten rounds of the recorded history respectively. All inputs are whole rounds of graph edges with the larger endpoint written first. The program accepts 9 through 22 rounds.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 search_repair.cpp -o "$work/search"
"$work/search" 107020302140315132824161429243815052
"$work/search" 1070203021403151328241614292438150525373
python3 -B repair.py
```

The first search exhausted 2,552,958 assignments and the second found a repair on attempt 122,349. In general an assignment distinguishes reserved pairs from extra pairs. Several assignments can represent the same pairing. The theorem uses a direct argument.

### Why these ideas have not settled the game

The [second branch](turn.md) shows that the demand solver can select a losing move before it declares its job finished. The trace uses only actual graph edges and records the relevant byte positions. We must screen candidate blue replies before reducing away satisfied vertices. Keeping just the current demands would lose information needed to compare the extreme scores.

We also tried requiring Bob to announce a vertex reaching minus three while preserving a ceiling of three. An unrestricted search for a suitable time to do this did not finish. An experimental two-stage search for a commitment by round ten exceeded 1.3 billion recursive calls to the demand solver including repetitions. The [weighted obstruction](threshold.md) now rules out even a specified convex average and variable threshold up to and including round nine. The [pairing obstruction](hall.md) extends through round twelve for the fixed bounds and a nominated vertex. These deadlines do not rule out more adaptive play. Preliminary attempts to use a smaller core with a preplayed red edge or to steal a strategy by setting aside two red edges did not establish a general transfer. In the latter approach, a unique maximum can coexist with several tied minima, so the two potential continuations cannot simply be identified.

The next concrete step is to search for a blue strategy from the start of the marked game using the two groups in the repair as a stopping rule. Keep the scores and free graph. At candidate nodes, try two disjoint pairs of vertices and reserve their internal edges as one move pair, requiring a negative sum of at most minus four on whichever side receives blue. Where this fails, expand all red moves and seek other blue replies, including ones that can give up the cap if the signed comparison still holds. In particular use both concrete branches as regression tests. Even a negative answer for this marked game would leave the original game on fourteen vertices open.

### Checks for this stage

```sh
sh check_cap.sh
python3 -B repair.py
sh check_switch.sh
sh check_turn.sh
sh check_threshold.sh
sh check_hall.sh
```

Separate AI reviewers tested the reachability of the profiles, the strategy files and the mathematical leaf rules. The profile check now includes every tie-breaking choice, and the generator rejects incomplete records. Independent enumeration checked all 58,212 allowed exterior colorings and the 84 adaptive choices on the six singles. We made the role of the root lists explicit. We clarified that the score ceiling concerns final scores, since a temporary score of four can occur between a red move and a blue reply. Another reviewer obtained the same twenty outcomes on the second branch by minimax using the original fourteen-vertex degrees.

### Publication of the three-profile analysis

The public [submitted revision](https://github.com/srfahd/erdos-778/tree/79cf1ac7f9b1e80536be65f46e2e359b01ec7d9b) matched all 83 tracked files, and all six verification commands above passed on that download. The five manuscripts and the README were checked against GitHub's rendered math and MathJax. Erdős Problem a Day acknowledged the [partial follow-up](SUBMISSION7.md) on 22 December 2026 under **5gn5he**. The external verdict is pending. The general winner, including the unrestricted game on fourteen vertices, remains undetermined in this work.

## 2026-12-22 · A win on fourteen vertices

The [problem](https://www.erdosproblems.com/778), the [tracker](https://erdosproblemaday.com/problem/778) and the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) use a strict comparison for Alice in (iii). The tracker reports checks through eight. For background see [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497), Conjecture 7. A further search for the maximum-degree game, including fourteen vertices, found no prior proof of this case. This is not a priority determination.

The [joint target strategy](joint.md) wins the marked game of order ten from the start. In particular it closes the gap left by all three loss profiles on fourteen vertices. Instead of waiting for the old cap to be reached, Bob chooses two vertices depending on play and aims for a total of five extra blue incidences on them beyond their ordinary demands. Their scores sum to at most minus four and are odd. This provides a sufficient negative score even when the higher member of the pair exceeds the cap. Contracting those vertices lets us return to ordinary demands. A [reduction by deficiency](deficiency.md) handles these in arbitrary order. A smallest maximizing set with deficiency one and nonnegative slacks admits an exact classification by the presence of a cycle.

```sh
sh check_joint.sh
sh check_joint.sh audit
```

The generator reproduced the same 54,865,342 uncompressed bytes. The first verifier also rejected copies with an illegal target, truncated data and an extra trailing byte. Separate AI reviews examined the lemma and the interleaving, checked the strategy with a second implementation and tested the exterior partition. The second reader constructs actual continuations at deficiency one, including replies to singles. See [the supplemental tests](joint.md#5-supplemental-tests) for direct minimax checks and the exterior enumeration. The reviews led to an explicit integrality assumption, a clarification that eligibility is only a strategy restriction, the invariant for nested simulations and a specification of the bonus signs and compiler support.

### Generalization in progress

The joint criterion holds with a parity-compatible threshold $t$ and $2t-1$ extra blue incidences in any order. The missing claim is that Bob can attain it, or a suitable alternative, in every order. Transferring a marked win gives ordinary wins, so the implication alone cannot be iterated. The [exterior obstruction](exterior.md) excludes a direct repetition keeping the same marked core and crossing bounds. A preliminary search with a smaller, nine-vertex core charged twice did not produce a win. The next test is the marked eleven-vertex game for order fifteen. Try thresholds two and four and allow the threshold as well as the pair to depend on the history. Failure of a restricted search gives no verdict on the original game.

### Publication of the order-fourteen proof

We downloaded the [public revision](https://github.com/srfahd/erdos-778/tree/126fc44f7c9325b45bcf58f30074c81989bf3631) without authentication. All 93 tracked files matched. Both strategy readers, the transfer enumeration and the small-board minimax tests passed on that copy. The mathematical notation in seven updated pages was checked with GitHub's rendered output and MathJax. Erdős Problem a Day acknowledged the [partial submission](SUBMISSION8.md) on 22 December 2026 under **457kf8**. An external verdict is pending.

## 2026-12-22 · What fails at fifteen vertices

The [marked eleven-vertex game](limits15.md) is a sufficient route to a win at fifteen. Alice has a single strategy that forces a maximum of at least four and a minimum of at least minus four. Against this strategy Bob can only win with both bounds tight. This rules out the thresholds two and every even value above four for the joint criterion, even with no deadline on choosing the pair. It also forces a 9–9 tie if Bob wins after the stated 25 exterior rounds at order fifteen. All of these conclusions respect the difference between a conditional opening and unrestricted play.

An independent implementation checked the red strategy with incidence vectors and explicit continuations at deficiency one. Another review repeated the search with the cycle shortcut disabled. In the published check we include all single moves, even at nonisolated vertices. We also verified the assignment of signs and mark in all 4,620 cases in the numerical obstruction for odd extensions, and the full colorings up to order 47.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 test_star.cpp -o "$work/star"
"$work/star"
python3 -B test_odd.py
c++ -O3 -std=c++17 explore11.cpp -o "$work/search"
"$work/search" 9
```

### Search limits and next step

The variable-threshold search did not find a strategy committing by round nine. It makes extra restrictions, in particular on temporary scores. Separate searches for a pair at threshold four and for a defensive strategy keeping all scores at least minus two both grew beyond hundreds of millions of recursive calls without yielding a strategy. Trying an unmarked ten-vertex game with an extra unit of joint demand, or restricting both members to a smaller eligible set, also gave no certificate. These attempts do not decide the corresponding mathematical claims.

There is a specific gap between the known red guarantee and the pair test. A minimum of minus four alone can yield a tie even when the second smallest score is zero. Then no pair sums to minus six. The next step is to solve the split-star ten-vertex game of Section 1 with five offsets of each sign and to retain the separate minimum witness as an option throughout. Keep branches with a current score above four when a compensating minimum is still possible. A win there would address one branch only. The other departures and interleavings are essential for a full strategy.

### Publication of the limits on the transfer

The [public revision](https://github.com/srfahd/erdos-778/tree/c28d940c6a44e8dd47ec21038ea3d5992ce7301a) matched all 98 files. On that copy the star check, odd-exterior examples and variable-threshold experiment reproduced the results above. Erdős Problem a Day acknowledged receipt of the [supplement](SUBMISSION9.md) on 22 December 2026 under **va9by5**. Both this and the order-fourteen proof are pending external review.

### Reproducing the three additional pair searches

[explore_pairs.cpp](explore_pairs.cpp) consolidates three preliminary searches. The arguments are the increment to the joint demand, the round deadline and a maximum number of recursive calls. Run a small version with

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 explore_pairs.cpp -o "$work/pairs"
for increment in 5 6 7
do
    "$work/pairs" "$increment" 8 10000000
done
```

| Increment | Board and restrictions | Calls at deadline eight in the test run |
| ---: | --- | ---: |
| 5 | Marked ten, only the mark and five other vertices eligible | 3,215,817 |
| 6 | Unmarked ten, sum of the two scores at most minus six | 491,084 |
| 7 | Marked eleven, threshold four | 275,431 |

This code only screens potential targets. It applies heuristic exclusions and stops after contraction at a local slack test. A positive answer would still require solving the resulting demand games. A zero only records failure of this search. Exit status 3 means the call budget ran out. The original programs and the consolidated version gave identical call counts in the three short trials.

At deadlines ten, eleven and eleven respectively the three screens returned zero. At deadlines eleven, twelve and twelve we stopped the next trials after at least 1,200,000,000, 860,000,000 and 1,060,000,000 calls respectively, including repetitions. The separate variable-threshold trial at deadline ten was stopped after at least 80 million opening calls and 482 million demand calls. These larger trials were incomplete. Extending a deadline costs substantial computation while still imposing the irreversible choice of a target. The missing argument concerns how to change the target after a tentative commitment. In particular retain the two original vertices and their mutual edge when investigating the split star, since their contraction forgets the individual scores.

## 2026-12-22 · Moving the target on fifteen vertices

We checked the [problem](https://www.erdosproblems.com/778), [tracker](https://erdosproblemaday.com/problem/778), [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and searches for the maximum-degree game and order fifteen. For background see [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497), Conjecture 7. We found no prior resolution of the fifteen-vertex case in these searches. No priority determination is claimed.

**Results.** The [main proof](strategy15.md) establishes the score restriction on the whole board. Bob can delay specifying a single vertex or pair, discard balanced pairs permanently and continue with new candidates. In the auxiliary game, a [fully split star](split.md) is a win, with sharp deadline five for the stated commitments. For an earlier interruption the 23 types split into 18 wins and five cases with a sharp 9–8 loss against this policy. The two AA cases require respectively three and four residual rounds before Bob can guarantee a named exception. Alice can force the defeat after the prescribed removals in those two regardless of the later play. In both AB cases and the AC case the counterplay allows the blue exception to change among the initially feasible ones while at least one such plan stays viable. The actual policy takes the immediate commitment in these three cases.

A second result classifies [665 ways of leaving the star before Alice](early15.md) while splitting the prescribed pairs and using the stated sum criterion. Alice wins 635 and Bob wins 30. There are no winning choices in the first three rounds of this family. The sole six winning options in the fourth round are equivalent. The new compressed reply tree covers the difficult subcase where either of two edges can be charged as red. It checks 5,694,118 distinct states within the three cache groups, including 3,891,864 stops and 20,649,466 verified replies. A separate [family of repeated openings](repeated.md) fails in infinitely many orders, including three repetitions on fifteen vertices.

The [delay check](delay15.md) establishes an obstruction for twelve rounds to committing to threshold four. Its opening in fact lies in one of Bob's winning branches. This explains why a single threshold is particularly expensive in the early search. The run at twelve took 573,506,741 recursive calls and 15,844,991 expanded states. A second implementation variant also enumerated singles alongside ordinary incident moves. It confirmed the result. This check is separate from the main script.

### Failed approaches and reproduction

In the marked game, answering a spoke with a leaf edge and immediately removing its endpoints loses in all 225 cases. After interruptions, keeping the score ceilings feasible forever also fails in the remaining five cases. Lengthening a search after the fatal AA removals cannot help. In AB and AC one must allow the initial ceilings to become infeasible or replace the earlier choices.

The [optional experiment](explore_cases.cpp) searches for a win with additional changes of target after the initial removal in each of these five cases. It can stop at an all-two cap because the pair already supplies a score at most minus two. This option is separate from committing to a single exceptional vertex. Partial runs on the two distinct AB and AC boards at horizon 13 exceeded 2.2 billion calls each before being stopped. The two AA runs ended without a certificate after 128,092,886 and 136,816,949 calls. Failure of this search alone would not prove impossibility. The direct red searches are what establish the AA obstruction.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 explore_cases.cpp -o "$work/probe"
for i in 0 1 2 3 4
do
    "$work/probe" "$i" 6
done
```

At horizon six the five counts were 168,021, 168,021, 171,890, 141,051 and 421,105. The first two boards coincide after relabeling. Unrestricted red counterplay searches in `counter15.cpp` with arguments 1 and 4 were stopped after over 2.1 billion open calls each. We changed the question to the exact restriction imposed by the proposed blue policy, obtaining the two positive conditional checks in `conditional15.cpp`. Neither interrupted run enters a proof.

### Review and next step

Separate adversarial reviews checked the opening, the lower bounds, pair removal and contraction, the counterplays and the exact fourth-round certificate. In particular the alternate deadline computation for the AA cases uses direct minimax in both phases. The conditional AB and AC counterplays were also reproduced with the direct demand solver. The [submitted revision](https://github.com/srfahd/erdos-778/tree/7e13df749c1ae0c9959722ad4377a254e25fa8f7) matched all 120 files when downloaded anonymously. The main and audit checks were run by component from public snapshots with the same sources and certificate. GitHub rendering and a MathJax check passed for the new notes. [Submission 32hx9v](SUBMISSION10.md) was acknowledged on 22 December 2026 as partial and awaits external review.

**Next step.** Start with the first AB interruption, red `ab`, blue `ac`, red `bc`. The mark and the first red neighbor have identical free neighborhoods and score two. Try blue `cd` with `d` fresh, keeping both asymmetric crossings `ad` and `bd` live. Search on the full eleven vertices, with separate tests for Alice's attack at four and for Bob's ability to force a negative extreme. Do not equate loss of feasibility of the initial caps with loss of the comparison. A second necessary repair is to replace the AA response `ce` or retain control over the common crossing edges. No transfer from these results gives an unrestricted win at fifteen or a classification for all orders.

## 2026-12-22 · The five interruptions close and Bob wins on fifteen

### External review of the preceding work

The first ten submissions now have automated PARTIAL reports. The [review of 32hx9v](https://erdosproblemaday.com/submission/32hx9v) was updated after the full search-mode run finished successfully at `7e13df7`. It did not run the audit or verify the general arguments. The [order fourteen review](https://erdosproblemaday.com/submission/457kf8) replayed and audited the certificate and tested a corruption. The [earlier degree review](https://erdosproblemaday.com/submission/q8p99j) reproduced six certificates. The opening transfers were not machine-checked in those reports. [The new program](transfer.py) now checks those transitions, with the three cases at fourteen totaling 6,097 transitions. We ran `python3 -B transfer.py all`, `python3 -B test_transfer.py` and `sh check_stars.sh audit` successfully. The [separate review on (ii)](https://erdosproblemaday.com/submission/wnfcdu) reproduced the finite computations and left the potential argument open for independent verification. An independent checker for orders 42–56 and 72–86 would help there.

A new search of [the tracker](https://erdosproblemaday.com/problem/778), the [statement](https://www.erdosproblems.com/778), the [formal version](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and recent literature found no prior resolution of the fifteen-vertex case. The general references remain [Malekshahian and Spiro](https://arxiv.org/abs/2410.18304) and [Cambie and Provoost](https://arxiv.org/abs/2505.03497). This is not a priority determination.

### Changing the first reply and deferring commitments

The old AA positions after `ce` cannot be repaired inside the nine. In AC the old `cd` response led to difficult positions after `ad` and the search did not establish a win. The new response `af` and removal `ce` in both two-round AA and AC leaves the internal edge unclaimed and takes both blue neighbors out of the core. Giving their internal edge to red is affordable. After three rounds of AA, `bc` and removal `eg` lead to a descendant of the two-round AA root. In AB taking `de` and removing `de` works for both round counts. Early exception ceilings had been the obstacle. A separate AB experiment attacked Alice's floor of minus two after securing a ceiling of four. The final proof uses the same positive target rule in all five cases, without needing that experiment.

The [new search](deep15.cpp) permits play to continue to the end and reorders candidate moves to favor the extremes, including edges between scores minus two and plus three. The proposed replies are checked by [a score audit](audit_deep.cpp). The five roots together gave 24,106,573 blue replies before commitment. The new [combined certificate](certificates/degree/P11.gz) includes the old winning branches and the full split star, totaling 24,405,021 open replies. The [proof and reproduction commands](fifteen.md) do not require the negative results about earlier strategies.

### Adversarial review

An independent reviewer tested the transfer including all orientations of the 23 exterior pairs for each of the three patterns. Their small explicit minimax comparisons covered 262,144 four-vertex positions and 1,397,760 five-vertex positions with four moves free in the latter test. They produced an [alternate reader](audit15.cpp) with explicit singles. We clarified distinct labels in the transfer, required canonical endpoint order in both readers and disallowed removals and the all-red shortcut on the split star. There are no outstanding objections from this review.

The standalone reader checks the entire combined table, including the five replacements, against all leaf types. It also passed with undefined-behavior checks and with the Hall shortcut disabled. A preliminary concatenation made while group 2 was still being written failed as expected at the truncated group. The build script waits for each generator to finish and runs the reader before emitting a gzip file. There are eight negative tests including invalid targets and trailing data.

**Next step.** Test the analogous two-round strategy on the marked twelve, starting with the AB interruption. After removing `de` it gives a ten-vertex game with a preplayed triangle of scores 2, 2, 0. No result in the present proof assumes this induction step.

### Publication of the fifteen-vertex proof

The anonymous archive at [88abe96](https://github.com/srfahd/erdos-778/tree/88abe967a6454560d3ca09057c00bb63c376420b) matched all 135 tracked files. We reran the primary, alternate, direct and negative checks from that copy and verified the GitHub math rendering. Regeneration with `sh make15.sh` reproduced the uncompressed 33,818,785 bytes. [Submission u5z89m](SUBMISSION11.md) was acknowledged as queued on 22 December. It claims the exact case of fifteen as a partial result for (iii).

## 2026-12-22 · Extending the method beyond fifteen

**Order sixteen.** The [two-round reduction](sixteen.md) gives the same triangle game T from both AB interruptions. We checked 11,040 labeled exterior openings and 6,798 inner paths, with 407 paths to T. The ten vertices now have odd final scores. Two blue neighbors removed after the blue response to most other interruptions give useful credit. The ten-vertex joint-target proof works for a single initial red edge and for a star with two red edges and one blue. In the four other shapes Bob can use a ceiling of three together with a removed sum of minus four. The stronger common test U also controls two more vertices in a potential loss. Both readers accepted the generated certificates, including the 187,988,573-byte common test.

A direct attack on six vertices gives the missing negative extreme separately. [The small minimax check](six_attack.py) confirms that three attacks fail on an isolated six and four suffice even against extra red replies. The obstacle is maintaining the positive ceiling at the same time. Neither separate computation licenses taking their conjunction.

**Failed strategies.** Searching T with a fixed pair, then changing the pair while keeping threshold three, did not provide a short proof. Unbounded searches with reordered moves and an additional test for preventing a red floor ran into very large subtrees. The [ten-round barrier](delay16.md) explains why simply repeating the short approach cannot work. It allows arbitrary odd thresholds, arbitrary changes before commitment and scores above three during play. At a first four the crucial check is simultaneous protection of a red five and the floor minus three. Protecting only a floor of minus seven would not rule out higher thresholds. The fresh traversal checked 279,768,688 blue replies. A separate adversarial review also reran a variant with subset enumeration, explicit play at deficiency one and an empty fixed cache for the second traversal. We reproduced the counts using `-DALTERNATE16`, which uses the slack implementation from the order-fifteen reader.

**Scope corrections.** The bound on how many vertices have red degree nine is conditional on a loss. The removed pairs can themselves contain such vertices in a blue win. The sum of four in T is computed before raising the third score for the auxiliary ceiling proof. In the opening table the two classes of used neighbors can each be relabeled independently.

**Another transfer experiment.** [The five-vertex exterior script](lift5.py) starts with one split pair of vertices and a pending edge at the exceptional vertex. It tests a three-vertex exterior over the remaining board. For odd core orders 5 through 31 the exterior bounds in the program pass. The lone exterior vertex can have score three. A strict first-player victory on the core would give enough margin when the core order is one modulo four by the calculation in [the density proof](degree.md). That inference fails for the other odd residue and the direct even version can give score four at the lone vertex. The experiment is not used as a general theorem or a density improvement.

**Next step.** In T keep the highest score and the attempt to deny a floor of minus one coupled throughout the game. Search for a certificate that changes the chosen pair beyond move ten, or prove that Alice can combine a three with a floor of minus one against all blue replies. Either route must address the 42 remaining moves. A red win in T would only refute this specific opening for order sixteen.

### Publication of the sixteen-vertex results

All 147 tracked files in the anonymous archive at [323f579](https://github.com/srfahd/erdos-778/tree/323f579058feb0640ce08b701f3f4411a6b16e1c) matched. The opening enumeration, local minimax and full ten-round traversal ran successfully from that archive. The generated subgame proofs passed both readers with `sh check16.sh` and `sh check16.sh extra`. The earlier order-fifteen submission remains a separate proof. [Submission 62n9us](SUBMISSION12.md) was acknowledged as queued on 22 December for the conditional reduction, loss bound and ten-round obstruction. The winner on sixteen is still unknown here.

The exploratory build below runs just the relaxed search at another deadline without retaining move advice. It cannot certify a strategy. An affirmative result would only mean that the necessary tests in this relaxation were passed. Use the original build and both traversals for the proven deadline ten.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DPROBE16=11 delay16.cpp -o "$work/probe"
"$work/probe"
```

The eleven-round probe was stopped after passing 500,000,000 calls and 268,652,282 red-move tests without a verdict. This was an exploratory run without a table of red advice. Saving full advice at this scale is a separate obstacle. The nine-round probe returned zero as expected, and the unchanged ten-round proof path was rerun with the full second traversal. No claim for round eleven follows from these runs. The next computational step is to split the search by the three first-red-edge types in T (from a two to an outside vertex, from the triangle zero to an outside vertex, and between two outside vertices). Reuse permutations within each class and store red advice only for the reachable proof tree.

## 2026-12-22 · External reviews and the three openings

The automated review of [u5z89m](https://erdosproblemaday.com/submission/u5z89m) is VERIFIED for the computer-assisted win at order fifteen. Two Claude reviewers checked it, one blind to the other. The [62n9us review](https://erdosproblemaday.com/submission/62n9us) is PARTIAL. The reviewer reran the order-sixteen computations and checked the opening table and local attack, leaving a line-by-line code audit and independent derivation of the deadline tests outside that review. Neither verdict decides order sixteen. A new search of the [tracker](https://erdosproblemaday.com/problem/778) and recent literature found no solution of the general maximum-degree game.

For T label the triangle 0,1,2 with the twos at 0,1. The first-red-edge orbits are 03 (14 choices), 23 (7) and 34 (21). Pursue each separately. For a positive proof try first to impose the score bounds three and minus three after each blue response, limiting the effort spent on each candidate fixed target, then check only the successful branches independently with no time cutoff. A failed trial with such a limit gives no negative conclusion.

## 2026-12-22 · The zero in the triangle

With first move 23 and reply 45 the positive generator found a strategy committing by round nine. Our first recording attempt failed when a tie in the sorting weights led to different labels during reconstruction. We now transport the stored representative and its replies through an explicit permutation. The two readers accepted the same 15,553,997 bytes, checking 42,652 red choices before commitment and 15,480,728 in the fixed phase. A third check in the adversarial review solved all 29,069 target positions via the slack solver. The reviewer found a parity error in the original prose of [the delay argument](delay16.md). Each vertex at minus two has **odd** remaining degree. The sum of the two degrees, hence the number of crossings when the internal edge has gone, is even as required. The correction does not change the tests or the proof conclusion.

Under the promises from that argument, the optimal deadline following 23 is nine. The four reply types other than 45 fail through round nine and 45 fails through eight. The negative traversal for 34 excluded all six first replies through round nine. For 03 it excluded all seven through ten. Each orbit here is under the permutations preserving the two starting scores, the missing triangle and the specified first move. Continue with 34 56 and 03 04. A time or effort cutoff in a positive search cannot rule out a blue win.

## 2026-12-22 · A strategy using all three starts

The three-spoke proof in [twostars.md](twostars.md) works even if the opening stars alternate. A separate set of continuations uses XZ compressed byte streams under `certificates/triangle/`. In [triangle.txt](triangle.txt) the columns give file stem, additional reply deadline, generator budget per fixed test, then moves after T in alternating order. An optional `except=` field lists uncovered early moves as consecutive pairs of digits. It affects just the next red move. The generator and both checkers now reject omissions covering an illegal edge or the entire turn, following a negative control suggested in review. The earlier guard in both readers already rejected an empty turn.

The two readers accepted the nineteen initial streams. Run `python3 -B triangle.py --paths` for the combined verification and the maps from a position to a certified continuation. The program can reuse a proper descendant of a partially covered root, never the incomplete root itself. The first combined run covered 1,219 histories after 03/04 and 1,490 after 34/56 out of 1,520 in each. It used the second-round replies 24/34, 34/25 and 45/34 following 03/04. Further searches are changing those replies. These are counts under a policy, with no assertion about the chance of winning. One omitted history can suffice for Alice.

## 2026-12-22 · The three opening types and the first four rounds

We obtained an optimal deadline of nine after 23, a lower bound of ten after 34 and a lower bound of twelve after 03. See [the proof and commands](triangle.md). The full key and red choice fit together in the packed table. When a collision erases the move, the second traversal asks for a replacement and checks every reply. There is no assumption of a collision-free hash. This overcame the memory obstacle from the earlier eleven-round probe. The successful 03 checking run examined 3,221,333,894 blue replies with possible repetitions.

The final choices after 03/04 include 05/46, 13/45 and 14/15. The order of play at the two stars can be changed to reach previously solved positions. At 03/04 34/25 the proof for 56/27 covers four moves at once. The same positive search failed to certify 26/47 and 26/57 at eight extra rounds and a budget of 300 per fixed attempt. The former took over 700 million calls. This only records the obstruction in that search. One can reproduce those trials with the following commands. The generator exits unsuccessfully on an unproved position.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 makeT.cpp -o "$work/make"
"$work/make" "$work/trial47" 8 300 03 04 34 25 26 47
"$work/make" "$work/trial57" 8 300 03 04 34 25 26 57
```

The move lookup requires a full isomorphism taking scores and free edges to scores and free edges. Eight redundant streams were removed and another was added. Both readers agreed on the remaining 45, comprising 302,535,756 uncompressed bytes. They checked 746,405 open red choices and 301,224,090 fixed replies across the separate streams. Counts across streams can overlap. We verified all 204 files from an anonymous download of [4b18ce5](https://github.com/srfahd/erdos-778/tree/4b18ce50c1df896ad746e94ff0bbfa84ce096c97) against Git and ran the positive checks and lower bounds through nine from that archive.

An independent adversarial review of the manuscript reconstructed the orbits and compared all the coverage rows and the 45 pairs of reader totals with the public run. An earlier review used a separate isomorphism test. The fallback statement was narrowed to the exact nodes where the policy calls it. There are seven direct ceiling checks and fifteen checks before a fourth red move in the attack test. At least 62,104 histories through round three and 2,289,476 through round four admit winning continuations. All other histories still have the original loss bound. An outright winning continuation can allow a result above three for one member of a joint target.

## 2026-12-22 · The five positions and an extra round after 34

The [five residual positions](five.md) A through E have 171 possible blue moves in total. A red search first tried to maintain a floor of minus one while creating a three, then raised the targets to minus three and five. The latter attack works on 64 moves. In C the attack needs one more round against blue moves missing 0, 1 and 3. At the other 107 moves Bob can separately deny the floor of minus one and guarantee a ceiling of three. An initial attempt to reach a sweep position directly in just three more blue replies failed. We used the zero-neighbor tests, then a separate review obtained a direct five-reply check. The [alternative verifier](auditFive.cpp) also checks the fixed demands with an independent solver. Both methods agree on every retained and discarded move.

The public archive at [2481695](https://github.com/srfahd/erdos-778/tree/248169524d72cc77e269a44e76c20eb0f9ff45a2) matched all 207 files and reproduced the local tests and all five individual deadline runs. After this we extended the 34 lower bound by another round. All six reply types fail through **ten**. The checking traversal covered 1,852,553,207 blue replies. A separate reviewer checked the six orbits and the scope of the computation. After 03 a second full run reproduced the earlier total for eleven.

**Where the strategy stops.** A needs a commitment later than round twelve, B and D later than eleven and C later than ten, if a strategy of this type exists after the indicated prefix. No count rules out a red win. After 03, the 548 histories remaining per initial representative include 385 coming from 45/46 in the second round. The 34/56 and 03/04 responses are choices available to Bob.

**Next step.** For E, test 37, 08 and 38 first, using symmetry of 8 and 9. These cover every move still eligible for commitment by eleven. For A and B compare the equal scores after the last red 16. The occupied edge 57 in B is replaced by the alternating occupied path 5–0–6–7 in A. The free graphs differ, so simple isomorphism cannot transfer a win. Try postponing the choice of a target in the residual graph and seeking a joint bound only once one member of a low pair has no free neighbor at score three. For 03 change Bob's second reply to 45 before further splitting the largest class. A red win in a residual position would require an earlier change of policy and would not settle T or the full board.

### Final trials and submission

We tried E with replies 37, 08 and 38 after the moves above. All three failed to produce a certificate with six extra rounds and a budget of 15,000 per fixed attempt. With nine extra rounds and 2,500 per fixed attempt the generator used 39,208,785, 75,866,727 and 65,189,963 open calls respectively, again without a proof. These tests are heuristic, even though they go beyond the deadline used in the obstruction.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 makeT.cpp -o "$work/make"
for b in 37 08 38
do
  "$work/make" "$work/trial-$b" 6 15000 34 56 35 68 36 69 89 67 06 "$b"
  "$work/make" "$work/trial-$b" 9 2500 34 56 35 68 36 69 89 67 06 "$b"
done
```

The next test in E is to allow a change of threshold or prove a direct comparison without naming any vertex, starting with the same three representative blue moves. In the 03 branch, try changing 45/46 at the second round. The existing proof of the five positions is conditional on the moves that lead there.

[Submission 6d928h](SUBMISSION13.md) was acknowledged on 22 December 2026 as queued for review of a partial result. The public archive at [1b51555](https://github.com/srfahd/erdos-778/tree/1b515559768741628d46dcc04850844d75fda630) matched all 208 tracked files. The alternative five-position check also passed from that archive. The general question and order sixteen are still open here.

## 2026-12-22 · Return to the five positions

We checked the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and searched for later work on the [maximum-degree question](https://www.erdosproblems.com/778). We found no answer for all orders. We are testing variable thresholds, different choices before the residual positions, and the dual red attacks. A red proof would have to survive all of Bob's choices, including sacrifices allowing a high red score in exchange for an even lower minimum. A loss in one of A through E does not decide the auxiliary game.

The first exploratory model required both a ceiling of three for Bob and a floor of minus one for Alice on their respective turns. This is too restrictive for Alice. In particular the separate attack in [five.md](five.md) ends that contest immediately on some lines. A new search lets Alice leave a low score to build a five instead, and lets Bob try the global ceiling one as well as a witness at three. A proof must allow the opponent to play unrestricted moves regardless of the conditions used for ordering.

### Strategy changes and checked subtrees

The first search that let Alice sacrifice the floor found a possible win after each of the 19 representatives in A. An early replay failed after a permutation of two tied high vertices. The search had only considered the first maximum. We now try every high vertex and reconstruct the move in a verification pass. The first demand-based traversal visited 144,998,720 nonterminal red positions, including repeated visits, and checked 576,768,766 blue edges. The version in [redT.cpp](redT.cpp) instead verifies each proposed continuation with a separate representation and the fixed margin solver.

For C and D, moving the closure point and changing the pair certifies 1,068 and 1,083 of 1,088 histories. In E, 37 leaves only 07 and 16. The two red strategy files in [the new directory](certificates/five) arose from a proof-number search. Neither the search score nor a negative heuristic verdict enters the proof. A second temporary reader using the demand solver checked the same 3,378,582 and 481,238 open positions as the margin reader. The two blue readers checked the complementary alternatives. All checks use the same T rules as before.

A reviewer found an error in the count of histories. D arises from 06 followed by 36 as well as 36 followed by 06, with the 0 and 1 interchange in **both** orders. The corrected weights for A through E are 12, 12, 8, 16 and 8. [The driver](branches.py) now derives them by orbit enumeration and tests conservation of the fourth-round count. The bounds on gaps through moves five and six per initial 34 are 120 and 652.

The deadline check at minimum minus three uses the exact cancellation of two equal-incidence moves. It rejects commitments through twelve on all 107 retained first replies. The bounds increase to thirteen in C and D and fourteen in E. At fourteen in C, 08 and 05 survived the relaxed test. Their survival gives no winning strategy. The earlier conclusion that either separate fixed bound can be forced is compatible with a loss on the full comparison.

### An unrestricted red win and an adaptive blue continuation

Alice wins in A against arbitrary play. The final [margin-based verifier](redT.cpp) completed the 19 representatives with 261,033,288 visits and 1,010,894,268 blue choices including repetitions. A separate run with a smaller fixed cache reproduced all totals. The [first moves](responses.md#2-a-and-b) were identical. The blue strategies in `offAB.cpp` and `d056769` give the complementary exclusions needed for uniqueness. In X if Bob tries 16 instead of 26, the demand-based second walk after red 26 checked 916,578,939 blue replies. A third option, blue 28 in X, meets 33 of the 34 red choices. The remaining reply 18 was still unresolved after two billion exploratory calls. A fourth option is to change the reply to 67 in the preceding round.

In E, blue 03 loses to red 26. The verification covered 805,115,187 subsequent blue edges. This rules out the exact same continuation in the D strategy after 03, 89 and 67. After E followed by blue 37 and red 16 the two first red checks excluded blue 07 and 17. Allowing a minimum of minus three in the red search excluded 28 more blue moves in two checking runs with 13,011,776 and 223,207,895 blue moves. Hence 23 is necessary.

After this 23, a first trial with `makeT.cpp` at 15 rounds and budget 5,000 did not find a blue strategy in 191,265,007 calls. A variant with a ceiling of one and joint targets at one also failed. The new [switching experiment](switchT.cpp) makes a concession at a vertex of score four if an immediate larger target works for Bob. It tries a pure ceiling of one, single witnesses and pairs as the position changes. A first replay relying on stored child labels alone stopped on a missing move. Permuting a board can change the ordering of ties in its children. We now regenerate a missing proposal and recheck all replies from it. The program fails if any of the requested roots lacks a verified strategy.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 makeT.cpp -o "$work/base"
"$work/base" "$work/trial" 15 5000 34 56 35 68 36 69 89 67 06 37 16 23
```

The preceding trial is expected to exit with a nonzero status. The positive and negative guarantees are in [the manuscript](responses.md). The archive at [36ffb44](https://github.com/srfahd/erdos-778/tree/36ffb44) matched all 236 tracked files, replayed the stored strategies and reproduced the round-fourteen obstruction for E. A reviewer tested the 14 positive representatives with the first blue replies fixed, an independent open board and the fixed solver in `split_win.cpp`. That traversal covered 2,815,068 red choices and checked 990,982 closures.

### Settling E and checking the original board

After 37 and 16 in E, the only surviving blue reply 23 wins. We used the direct search for 14 representative red moves and a proof-number search for four more. The other exception after 37 was red 07. A single proof-number search from this last red move was still inconclusive after 192 million calls. Working backwards from the verified 17/15 after 16/23 suggested **05** after 07. It transposes when Alice chooses 16, since the free graph and the scores after 16/23 admit the exchange of 0 and 1. Splitting at 05 gave a short proof for the other 29 moves. A second run reproduced all 9,592 red visits. The driver requires the 17/15 response used in the transposition. An independent reviewer checked that the symmetry was applied at the correct node. This proves E even with the earlier exclusion of commitment through fourteen.

The complementary X16 check with [redT.cpp](redT.cpp) completed in 1,882 CPU seconds with 655,467,941 visits and 3,081,188,576 blue choices including repetitions. The difference in totals from the first check is expected. Both checks need to meet all blue choices, but use different cache sizes and state orderings. The uniqueness of 26 follows from the stored blue proof on the other red moves. A proposal for red 18 after B28 took 3,174,191,892 calls to generate. A proposal by itself does not count as a proof.

We asked whether the earlier exterior rows could help Bob after a loss in T. The [construction](lift.md) makes all six exterior scores unit scores and preserves the exact mark. The proof of necessity allows adaptive exterior replies that still guarantee the stated coordinate bounds. It places the loss from A at move 87 on the actual board, conditional on Bob's opening. The [classification](exterior16.md) further allows both first blue types and a choice of pairs and mark after two rounds. A review of case 2 found that the four remaining edges after wx/vx have to be relabeled. The corrected identification sends the ordered vertices of the small ending to `w,a,v,u`. The two Python checks and the separate review agree on the five cases. This result is uniform in even orders starting at twelve. It leaves unrestricted exterior play open.

In C, 08 followed by the indicated responses in [the table](responses.md#3-c-d-and-e) reduces the initial 20 exceptions to four. The proof-number approach after 18/19 covered four more moves than the root stream. In the 89/67 line a direct search failed on 18 in 2,882,637,688 calls and on 26 in 5,213,123,617 calls. It found 46/78, reproduced from a fresh start in 875,926,860 calls and 6,204,400 checked red choices. Negative search reports do not exclude any winning strategy.

The rules of [the program](switchT.cpp) can be tested on these failed trials as well.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 switchT.cpp -o "$work/direct"
"$work/direct" --after "34 56 35 68 06 69 16 08 89 67" 18 46 36
"$work/direct" --after "34 56 35 68 06 69 16 08 89 67" 26
```

These two exploratory runs are expected to return a nonzero exit code. The [manifest of additional blue subtrees](continuations.txt) contains only verified results.

### The four remaining edges at 6

After D followed by 03 and 89, the defense 67 loses to 26 as in E03. The first alternative 16 left 26, 46 and 67 outside a short strategy. After any two more spokes leaving a single free edge at 6, the initial plan was to claim that edge on the next blue turn. This fails completely. The [six red streams](responses.md#when-bob-has-to-leave-vertex-6) cover all 24 orders. The fastest way to reproduce the positive proofs is through the public streams. To regenerate, for example, the largest isolated case, one can use the following commands.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 makeRed.cpp -o "$work/make"
c++ -O3 -std=c++17 auditRed.cpp -o "$work/read"
"$work/make" "$work/test" 34 56 35 68 06 69 36 03 89 26 16 67 46
"$work/read" "$work/test" 34 56 35 68 06 69 36 03 89 26 16 67 46
```

For the three triples with 16 in the middle, a depth-five search with budget 30,000 failed to prove that all non-spokes lose. A second red move really does win in each case. With blue 26 and 67, 13 failed but searching without the last spoke gave 17. The opening byte 71 in that proposal represents red 17. We removed it and checked the rest starting after 17. The independent verification checked 842,025 blue responses. A second reviewer checked the transpositions, alternatives and orbit sizes. The last two prefixes have exactly two winning replies. The other four nonunique cases have at least two.

The verifiers do not rely on the search budgets. In particular an unresolved answer to the unrestricted blue search after 89 gives no additional red claim. The following are reproducible exploratory searches at the remaining roots. They can require hours and substantial memory. No assertion relies on their termination.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DBLUE_ADVICE switchT.cpp -o "$work/pn"
c++ -O3 -std=c++17 redT.cpp -o "$work/red"
"$work/pn" --after "34 56 35 68 06 69 16 08 18 19" 89
for edge in 18 26 36
do
  "$work/pn" --after "34 56 35 68 06 69 16 08 89 67" "$edge"
done
"$work/pn" --after "34 56 35 68 06 69 36 03" 89
"$work/red" B28 B18
```

**Next step.** The previous plan to rescue A with extra time or by changing the target is impossible. In X try 28 and resolve the only red candidate 18, avoiding a second choice from the remaining pair 16,26. If this fails, move the change back to Bob's reply to 67 in the preceding round. In B, 18 followed by 28 remains the critical line for the policy used in the count. In C split the four remaining cases by blue responses before searching. In D try a move away from 6 after 16 and each of 26, 46 and 67. A win at 34 would still leave the opening 03. The full-game order 16 and the third question in general remain unresolved.

### Final checks on B and the published strategies

The independent replay after B28 has now finished. It checked 564,542,253 visits and 2,067,448,063 blue replies including repetitions. The red strategy starts with 18. Together with the exclusions in `offAB.cpp` this proves uniqueness. This check took 2,717 CPU seconds including search. It used the five-position build of `redT.cpp` preceding the addition of X to the list of inputs. We compared the compiled instructions with a rebuild of the five-input version. The differences were in source line numbers for assertions. Both the B prefix and the independent scoring traversal agree. This result leaves the counts unchanged because the combined policy selects 18 in B.

The public archive at [9c67d86](https://github.com/srfahd/erdos-778/tree/9c67d86617f0d8765ddf1d43b0a8f6dfbd9194e2) matched all 261 tracked files and passed groups `streams` and `blue`. The next revision added the last alternative red proof after 26 16 67 and verified all 28 losing alternatives by the 21 representatives in group `more`.

**Current barrier.** All four responses to 89 in D that start on vertex 6 run into the star obstruction if Bob persists there. In C, 18/19 followed by 89 and 89/67 followed by 18, 26 or 36 remain outside the proof. Large searches in both directions have not resolved the policy. More importantly the family of plans through A is refuted, regardless of computation time. The outstanding move in X and the change before X described above are independent of any remaining gains in C or D.

### Publication and stopping point

[Submission rzs7rf](SUBMISSION14.md) was acknowledged by the form and by email on 22 December 2026 as queued for review of a partial result. The public archive at [36ecaa2](https://github.com/srfahd/erdos-778/tree/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c) matched all 262 tracked files and passed `sh check_responses.sh streams`. We ran the expensive checks in separate groups or individual commands. We did not repeat the entire serial driver from the final archive. A reviewer also reproduced the original B28 executable from the five-input version and rechecked the 33 excluded alternatives. The corrected weights, the wins in E and A, and the extra continuations leave at most **56** and **476** histories outside the blue guarantees through red moves five and six per initial 34. These totals use both orders for D.

We stopped the exploratory searches without taking any negative conclusion. The proof-number searches reported at least 182 million calls for C after 18/19 and red 89, and 153, 116 and 34 million for C after 89/67 and red 18, 26 and 36 respectively. The unrestricted blue search after D03 and red 89 reported at least 177 million calls. The B18 trial that followed the successful B28 verification had no checked outcome. These are counts of search calls, not separately verified game positions. [The next step](#the-four-remaining-edges-at-6) remains to change the reply at X or earlier.

## 22 December 2026 · Changing the opening before the triangle

**The original problem.** In [the third game](https://www.erdosproblems.com/778), Alice and Bob alternate claiming one edge of the complete graph until it is full. Alice opens and needs a strictly larger maximum degree. Our goal is a blue win for every order greater than three, as in [Cambie and Provoost](https://arxiv.org/abs/2505.03497). The [tracker](https://erdosproblemaday.com/problem/778) and the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) were consulted again. We found no published resolution at order sixteen or of the all-orders question in the references checked. This search does not establish priority.

**Testing a change within 34.** We started from the five positions in [the previous submission](SUBMISSION14.md). A is lost for Bob whatever thresholds he uses. E is won by switching targets. In X and B we continued testing the exceptional replies 28/18 and 18/28 respectively with the red search. A run in progress gives no proof in either direction. A change to 16 instead of 68 after 34/56 05/06 67 avoids the previously identified route into A. Requiring all eight moves at 6 after 34/56 05 still fails.

[The complete spoke classification](spokes8.md) shows that the winner with unrestricted subsequent play is Bob in 17 distributions and Alice in 53. Alice can force one of her 53 whenever Bob insists on staying at vertex 6. The proof checks all 384 sequences of Bob's choices against her priority rule, with no restriction on the terminal strategy. This identifies a genuine obstruction to that policy and makes changing the first answer to the interruption especially attractive.

```sh
python3 -B spokes8.py
```

**Changing the response to the interruption.** The old `de` response to `bc` in the marked game keeps a difficult triangle. We tried `cd` with another round on the whole board before a withdrawal. After one spoke round and red `ce` the candidate `cf` produces a further triangle with a pendant edge. We replaced it by `ae`, retaining the option to withdraw a different pair after Alice plays. After two spoke rounds we can use `bd` to answer `cf`. The resulting paths end at known roots or seven new ten-vertex games. In particular a single red edge with signed adjustments of plus and minus two admits the old joint target in every relative position. See [the new proof](win16.md) and [the labeled transition check](path16.py).

One independent reviewer recalculated all 11,040 exterior transitions and 36,025 subsequent paths without using our case classifier. This review highlighted that `b,c` must be named independently among the red and blue leaves. Another compared all seven free graphs and demand vectors across the three C++ programs, checked the contractions, state keys and terminal rules and rejected 42 damaged streams. The prototype for F produced a different proof from the production generator. Both proofs passed both readers. The table records the production version.

```sh
sh check16.sh win
```

The public archive at [ab91032](https://github.com/srfahd/erdos-778/tree/ab91032) matched all 263 tracked files. We generated and replayed all ten streams with both readers in parallel groups from this archive. At [24c4cf1](https://github.com/srfahd/erdos-778/tree/24c4cf1) the new combined driver also reproduced the outer and inner counts and replayed the stored P8 proof. An independent final review checked the combined argument against the production files.

**Conclusion.** Bob wins $P_{12}$ and hence $K_{16}$ against unrestricted play. This resolves the original order sixteen question even if Bob loses T. The results on 34, including the losses of specific blue policies, concern a different branch of the research.

**Next step.** Try the opening on $P_{13}$ with eleven survivors. Check which of Q, S, H, F, P and R can be reduced again to ordered nine-vertex tasks. An odd residual order changes the parity of final scores and therefore the appropriate joint threshold. In parallel look for a structural strategy that avoids any bounded-size list of residual games.

### An exact restriction on marked openings

[The star theorem](star.md) quantifies the failure of induction via a small residual core. Suppose Alice's first $t$ moves all use the marked vertex of $P_N$. If Bob declares $r$ disjoint pairs, guaranteeing their individual sums at most zero and an exterior contribution at most two at the mark including the bonus, then $3h\ge t$ and $2r\le t+h$ for $h$ internal red edges. The second inequality uses an attack on trees of pairs joined by an odd number of free edges. The construction attains the exact joint bounds. These results concern a specific set of guarantees and leave unrestricted play open.

We originally obtained $r\le2h$ by counting blue incidences. The obstruction sharpens when Alice attacks an entire component rather than one pair at a time. Two independent reviews of the strengthened proof checked the attack and the construction. A further review identified that for even orders Alice can force one more red spoke than originally counted, subject to the board having room for a reply. The corrected last forced round gives $`N-2\lfloor(3N-2)/8\rfloor`$ as the exact minimum core size. At order six the third round permits two pairs and two survivors. The revised argument passed a further review. Running `python3 -B star.py` checks the construction at 4,762 feasible triples through order 40. The finite check supplements the all-orders proof.

The public [K16 archive](https://github.com/srfahd/erdos-778/tree/debeceb70b0cdfc426a5d301a433bf3c8e5f1bc3) matched all 288 tracked files, and both `python3 -B path16.py` and `python3 -B spokes8.py` passed there.

### Publication of the order sixteen proof

Erdős Problem a Day acknowledged [the partial submission bqfyx6](SUBMISSION15.md) via the form and by email on 22 December 2026. Acknowledgment records receipt only. The submission links [be860ca](https://github.com/srfahd/erdos-778/tree/be860ca03fa8c510ba23d5cc3903595408206e00). All 290 tracked files matched the public archive at that revision. We reproduced the 36,025 paths and 4,762 construction checks from the archive. We checked the proof pages as rendered by GitHub, including replacing an asterisk in a mathematical subscript that was interpreted as Markdown.

### Reproduction of K16 and the new odd-order experiments

An additional sequential execution of `sh check16.sh win` finished successfully in 25 minutes 50 seconds on the public archive [24c4cf1](https://github.com/srfahd/erdos-778/tree/24c4cf1). This includes generation and both readers for the ten tasks, and the opening and marked-eight checks. The path counts and all the stream sizes agree with the table.

## 22 December 2026 · Seventeen vertices

The first unclassified order is now seventeen. We began with the new interrupted-star argument from sixteen. The obstacle is that the eleven surviving vertices now have even final scores. A sum of minus four on a removed pair only forces a minimum of at most minus two. The previous ceiling proof used the odd parity.

**New smaller games.** Bob can even allow Alice to take her first three edges consecutively on nine vertices. The [five certificates](preload.md) include this theorem, a bonus of two disjoint from a red edge and two further score patterns. They allow a further withdrawal from eleven. The first calculation covered 432 of 478 red moves in the nine roots apart from the group C. A new path J and the rule for the two pending moves improved this to **461 of 478**. An independent checker tested embeddings for the reductions and verified all five certificates with the Hall shortcut disabled. It rejected 20 corrupted inputs. The arithmetic concerns the specified intermediate roots only.

**The two stars.** The 17 exceptional red moves give just two games, with score four at the center and Bob next. He can continue the star, choosing the second blue spoke to make a negative leaf meet the interrupting edge when possible. This reduces most transitions to the marked nine with an extra red edge. The first tests on that board showed an important dependence on the signs of its endpoints. At four split rounds an interruption joining two positive leaves failed in the search. Replacing the withdrawal by keeping all ten leaves instead gives K401, also used in the [full split star on thirteen](split17.md). At score four on the center we explicitly restricted the reader to threshold four for the ten leaves after five rounds. In the first four stages all interruptions are now covered except edges between positive leaves at stages two and three.

The [star reductions](high17.md) were checked by an independent reviewer, including 5,040 choices in the full star with varying withdrawals. All eleven proofs were accepted with direct play in place of the Hall shortcut. The terminal checks for ten leaves require a target, so the omitted isolated center is covered by the threshold. In particular the center at four is covered by the proof with threshold four only.

**The three-edge group.** In the marked thirteen one case of C can be replaced directly by a winning move. After two split rounds and a red edge on two fresh leaves, join the two red leaves and withdraw them. Also withdraw the two blue leaves, conceding their internal edge. This gives exactly D on the nine. In all four C cases one can concede the edge between the blue leaves before choosing Bob's move on the eleven. Thus Bob can play **first** against the three red edges. The remaining shapes are a triangle, a three-edge path and a three-leaf star.

```sh
sh check17.sh
```

**Next step.** The combined [five-game reduction](seventeen.md) leaves two interruptions and three first-player games on eleven. Try moving the negative pair earlier in the two interruptions or using the remaining undecided spokes as separate options. In the other three games first allow Bob to answer the three-edge shape on the eleven before selecting his next pair. A failed search in one of these positions would give no converse. A first-move alternative with disjoint red and blue edges on seventeen also ran into a missing internal edge on a proposed withdrawal, making its sum positive in one orientation.

The public archive at [ffe9bc4](https://github.com/srfahd/erdos-778/tree/ffe9bc455c1c0bdcb273b9d0e6dc32b350b3fdec) matched all 324 files and passed `python3 -B path16.py` and `sh check17.sh`. An independent enumerator reproduced 14,416 exterior transitions, 52,362 interior paths and the counts for all intermediate games. It directly checked the turn and the concession of the removed internal edge in C. The project checker now counts that edge as a red concession as well, obtaining the same scores for every survivor and sum zero for the pair. The three C games have 52 free edges and Bob next. The two high-center interruptions have 49 and 47 free edges and Bob next.

### Why Bob might have to wait to name his candidates

There is a family of legal positions for every order from nine onward where Bob wins and must keep as many as $`\lfloor(n-1)/2\rfloor`$ possible witnesses available. The [path theorem](witnesses.md) gives the exact number after each round. The construction came from late positions in D. The first example used roughly four vertices per candidate. The new one uses a bipartite graph on cyclically ordered vertices for the opening, bringing the required number down to about two per candidate. These are possible histories with both colors specified. They do not prove that Alice can force them from the start. A separate reviewer checked all four congruence classes. The [independent minimax](verify_witnesses.py) recovers the optimal number for every order from 9 to 16.

### D after 03 and 89

The [spoke classification](d89.md) rules out 16, 26, 46 and 67 for Bob. The adaptive red solver and its second verification pass give a winning response at 6 to each of the four choices. Both blue readers rule out all 116 off-spoke red replies. The independent review checked the reduction of the last case to E and the blue exclusions, and confirmed the proof rules and logs of the red searches. It did not rerun all the red searches. After any blue spoke and any other red spoke, there is a continuation to a five-witness path. A separate minimax confirmed the bounds for all twelve prefixes. Further searches are testing the 29 blue choices that avoid 6. These subgames are no longer required for the win on sixteen.

### Can a first-player win be transferred by four?

The [separate exterior plan](four.md) fails if Alice wins the smaller board of order at least six. A matching opening forces exactly two simultaneous bonuses of two as a possible outcome for any exterior strategy meeting the required sum bound. Alice can simulate a red opening between those vertices even if Bob moves first in the core. The finite examples and all three admissible patterns were independently reviewed. A strategy coupling the exterior play with the inside moves would avoid this particular restriction.

```sh
python3 -B witnesses.py
python3 -B verify_witnesses.py
python3 -B four.py
python3 -B pathD.py
sh check_d89.sh
```

The longer red commands are listed in [the D proof](d89.md). The next target in the unrestricted problem is a uniform treatment of two possible locations of a bonus on eleven vertices after a pair of disjoint red edges on thirteen.

### One outstanding position from the incident opening

The [Q13 argument](q13.md) no longer tries to fix two exterior vertices immediately after two disjoint red edges. The unknown location of a positive adjustment was the obstacle. By waiting one red turn after blue 02, Bob can select the right pair to withdraw. The case with two positive leaves and a neutral center reduces to Q9, J or T9. This proves Q13 and both locations of the extra blue edge in the marked fifteen.

The [new opening](single17.md) on seventeen covers 120 of 134 second moves by this result. In the remaining class 13, reply 12. This covers 131 of 132 third moves. After 03 reply 23. Of the 130 fourth choices 52 lead to Q13 and the other 78 are equivalent. A reviewer tested 8,639 transitions and instances independently, including both orientations of the pending pair and each type in the two new tables. The numerical counts are separate at each level.

```sh
python3 -B q13.py
python3 -B single17.py
sh check15.sh
sh check_preload.sh stored
```

The outstanding position is `01/02 13/12 03/23 45`. The question is whether Bob can handle the already completed four vertices and Q13 together. One candidate plan is to split every row of four crossing edges and play Q13 independently. Another is to play a crossing edge and delay withdrawals until after the next interruption. The alternative five-position reduction remains available.

### Changing an answer in C

The [complete refutation](c89.md) after `C 08 89 67 18` covers all 31 legal blue choices. This forces Bob to change the move 67 after C 08 89 if he is to win. Alice has a unique win with 36 after `C 08 89 67 18 17` and with 78 after `C 08 89 67 26 18`. After `C 08 89 67 36` nine blue moves still lie outside the refutation. No claim is made for all of C.

Two search changes helped. A red joint objective can already be useful when both current scores are one short of the desired threshold. A blue continuation may succeed after a temporary failure of a fixed bound at three. Neither change alters the logical verification rules. The red searches and checking passes were run in groups. The independent reviewer checked coverage including the transpositions, regenerated both streams and replayed them with both readers, ran the direct cases and the four adaptive blue proofs, and reran six of the longer adaptive red checks. The new [combined driver](checkC.py) verifies coverage from fresh runs instead of depending on earlier logs. Its quick mode leaves out adaptive red checks.

```sh
python3 -B checkC.py
```

The next target for this separate line is a replacement for 67, or a proof that the position before that move is already lost. In particular swapping 15 and 17 in a later line does not avoid the red victory.

### Two restrictions on the seventeen-vertex approaches

The row plan above fails. The [general proof](cross17.md) applies whenever the core has at least thirteen vertices. Suppose Bob requires two blue edges in every crossing row after the exterior red triangle and blue star are complete and Alice has begun the core. Even with free interleaving and adaptive thresholds, Alice wins strictly. The first experiment forced the exterior to fail separately. A [stronger enumeration](cross17.py) at order seventeen showed that Alice can even arrange an exterior maximum of ten or more while winning the exterior comparison. The proof for all larger orders uses Hall twice and does not rely on that computation.

In the older five-position approach we first investigated the interruption between positive leaves followed by a second blue spoke and withdrawal of two negatives. The [stronger obstruction](withdraw17.md) permits any first blue move and any pair with the two exterior guarantees, leaving the center unbounded. It rules out all such immediate reductions for stages two through four, including stage four where Bob wins without them. The program was reproduced independently with undefined-behavior checks. One branch requires a switch of the red threshold from four to six.

```sh
python3 -B cross17.py
work=$(mktemp -d)
c++ -O3 -std=c++17 counter17.cpp -o "$work/check"
"$work/check" 2
"$work/check" 3
"$work/check" 4
```

The next route switches the blue reply to 13 before the completed exterior clique can occur.

### Changing 12 to 14 against the second red move

The [new opening](close17.md) avoids the complete exterior clique by answering 13 with 14. It reduces the question to the winner of `01/02 13/14 03/23 15` with Bob next. No prescribed reservations remain. It leaves 12 of 130 fourth choices under this policy, all equivalent, in place of the earlier 78. The two unresolved positions have different graphs. Their counts do not compare the difficulty of winning those games.

An independent reviewer tested 2,642 instances for this and the previous opening, varying the fresh vertices and the symmetries. Each reservation preserves the required sums. The two exceptional moves in the N13 cases can be played adaptively as in M15.

```sh
python3 -B close17.py
```

The next step is to try 45 against 15 and delay the choice of pairs. Another route is to treat the two unclaimed edges 04 and 34 as pending moves after setting aside 1,4. The interruption at 2 then needs a new response.

### Submitted for review

Erdős Problem a Day placed [the order-seventeen reductions and related results](SUBMISSION16.md) in the queue under **adx9bq**. This was submitted as partial. All 347 tracked files matched the public archive at [85cf716](https://github.com/srfahd/erdos-778/tree/85cf716cc27ab324f92079dc2e6dde94b3d17faf). From that archive we reran `sh check17.sh`, the Q13 and both new seventeen-vertex openings, the crossing-row search, the three immediate-withdrawal checks, both path experiments, the independent witness verification, the four-vertex patterns and `sh check_d89.sh`. The longer supplementary red searches were verified in groups before submission. A further combined run of the C driver is in progress.

The first open order here is still seventeen. The remaining type in the new strategy is `01/02 13/14 03/23 15`. Nothing in the submission requires an outcome for that case.

### One remaining position after the sixth red edge

After 15 Bob plays 45. The [new tables](after15.md) use the option of splitting a free internal edge with an exceptional crossing edge at a cost of one, improving on the cost of three from conceding both. They first leave two positions. The [separate answer 16 against 46](reply46.md) closes the second. The sole remaining position in this line is `01/02 13/14 03/23 15/45 16/12 06`. At the fifth red turn 11 choices of type 16 survive, each with two sixth red choices 06 and 36 out of 126 after 12. The two are equivalent. All other fifth red choices are covered against every later move.

The independent reviewer rebuilt each actual split and checked the upper bound on the final sum and scores. The branch 46/16 covers 1,391 red decisions in the 15 nodes of the table, with 227 terminal lines. The earlier red 46 followed by 12 has ten unhandled moves. We do not need to decide them for the revised strategy.

```sh
python3 -B after15.py
python3 -B reply46.py
```

Next investigate play at 06, especially 67 with simultaneous withdrawals and 46 with a delayed choice of pairs.

### One marked eleven and two restrictions

The [simultaneous withdrawal](common11.md) after 06/67 assigns scores to groups instead of removing pairs in sequence. A win on eleven with the opening red 01, a bonus of two at 0 and Alice next would now suffice. The second earlier position under the 46/12 rule also reduces to that game, independently of the direct win after 46/16. The verification covered 220, 220 and 990 labelings. An initial finite-horizon search did not settle the marked eleven.

A different route via 06/56 07/05 78/79 results in two marks on the nine if Bob uses the specified 42 splits. [Alice wins against that strategy](double9.md). Separately in the earlier completed four-vertex clique, Bob cannot guarantee two blue edges on even [nine specified rows](nine17.md). An independent reviewer enumerated the row outcomes by a second method, verified all 42 splits and the mixed splits, and ran both fixed-demand checks with undefined-behavior checks. The counters in the two nine-vertex programs count opposing moves for which a successful answer was found.

```sh
python3 -B common11.py
python3 -B cross17.py
work=$(mktemp -d)
for name in floor9 double9
do
    c++ -O3 -std=c++17 "$name.cpp" -o "$work/$name"
    "$work/$name"
done
```

The next target is still 06 after `01/02 13/14 03/23 15/45 16/12`. Keep the 11-vertex game as an alternative while trying to avoid the two-mark game on the nine.

### From five games on eleven to two

The [reply 56 after 06](after16.md) leads to three tables and ultimately a four-cycle. When Alice takes 78, play 68. Withdraw 23 and 15 and use a diagonal of the four-cycle that avoids her next edge. This gives one of the four signed single-edge games H. Only the two positive-leaf interruptions at stages two and three are still needed by that proof. Coupled with the [independent 46 branch](reply46.md), this **removes all three first-player games on eleven** from the sufficient conditions. A reviewer independently verified 124 seventh moves, three sets of 122 eighth moves and 74 red choices on the cycle, including every remaining high-star transition.

The [protected-row bound](fraction.md) now holds even with almost half the rows left unprotected, by a pairing argument on the core. For large orders a separate potential argument shows that a winning strategy in that position could guarantee a tie in only a sublinear number of rows. These are restrictions on an opening position and do not determine the unrestricted winner. The reviewer checked the turn, parity, matching inequalities and initial potential.

```sh
python3 -B after16.py
sh check17.sh
```

The next target is now the two AA games of [high17.md](high17.md), or an earlier change of policy that avoids them.

### Closing order seventeen

The [complete proof](win17.md) replaces 46/12 with 46/16, then on a separate line replaces 78/68 with **78/19**. The second choice was found by allowing a split between a crossing edge and a core edge. The two mixed splits use 27 with 7t and 34 with 35. All other reserved moves have equal incidences on the relevant coordinates. The [last step](final17.md) leaves exactly W for the simulated game on the nine. There is no dependence on any high-center interruption. The tables count all legal red moves from 01/02 onward up to the stated renamings.

Two adversarial reviews independently reconstructed the exterior incidence bounds on physical edges and the continuation tables. They checked the pending game, the spoke continuations and the link from the marked eleven to T9. All five required certificates passed using direct verification in place of the matching shortcut. One reviewer also used the alternate fixed-leaf reader on W, M, D and J. The final script checks 110,880 assignments of names and all four mixed orientations. The integrated check passed locally.

```sh
sh check17.sh win
```

A further search for K17 against the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/), [working report](https://erdosproblemaday.com/report/778) and recent indexed literature located no separate proof. This does not establish priority.

Next try lifting each opening by one vertex. The type tables concern only a few occupied edges, so a new fresh vertex introduces no new type where at least two fresh labels remain. The terminal games would need new strategies. In particular T10 is the old order-sixteen triangle whose winner is still undetermined here. Seek other withdrawals before reaching it.

The anonymous GitHub archive for `4032ef1811ea4f68dd0541d81cddd1ce73a117d6` matched all 365 tracked files. The check of order seventeen completed successfully from that archive. The GitHub math displays checked for the proof, final transition, fraction and index rendered without errors. A further reviewer checked the integrated proof and amended driver. The [prepared submission](SUBMISSION17.md) is pending. The site's owner quota caused Cloudflare error 1027 on the POST at 20:51 UTC. Check availability before retrying and keep this distinct from the earlier partial submission adx9bq.

### Lifting the tables past seventeen

The [even-board auxiliaries](even14.md) establish Q12, the two-leaf game Z12, Q14, N14 and M16. An independent reviewer checked the withdrawals and replayed the three extra P10 proofs with a separate reader. We corrected a permutation of the negative leaf in the line 05/24 of S and verified the corrected table. The three stored-count comparisons involve 41,488,286 blue replies in total. The local driver generated and checked them all.

The [uniform reduction](pad18.md) isolates the hypotheses for any order from seventeen onwards. On eighteen these are W10, M10 and D10. Replacing the 89 reply uses W10 again, keeping M10 and D10 out of the 16/12 branch. In the 46/16 branch, padding the older table gives 1,610 moves and 227 terminals, of which 51 still require one of the three hypotheses. This is a sufficient condition. Only at order seventeen do we yet have all the hypotheses. The example runs at 17, 18, 19, 30 and 55 all passed the structural checks.

```sh
sh check_even14.sh
python3 -B pad18.py
```

An attempt to generate the usual joint target at three for W10 and M10 produced no certificate. The search uses pruning and a deadline. Neither negative search implies a red win. Next try variable thresholds on W10 and change the policy in the 46 branch before the first reduction to ten. The submission form still returned error 1027 at 20:58 UTC.

### Removing the disjoint two-red-edge game

A clean public archive of `1437614` matched all 372 files, including the corrections to the two-leaf game. The checks for seventeen, the four even-order auxiliaries and the first lifting theorem succeeded from this archive. Review of the lifting step checked the 89 transition under 1,440 assignments and all mixed orientations. At order eighteen the last 139 choices are 70 P10, fourteen Q12 and 55 W10 after the change to 89.

Now [M is unnecessary](pad18.md#eliminating-m-for-every-order-in-the-theorem). To see this in the proof of Q, use two pending edges when the first two red edges are disjoint, and reserve an edge of the surviving clique when Alice joins the two special vertices. In the 46 branch two shortened continuations and a change to the response after 9A reduce the remaining uses of W and D to 18 and 25 terminal lines. An independent reviewer checked the shorter table and the auxiliary argument. The new goal at eighteen is W10 and D10 or an opening avoiding them.

### Further verification in the old 34 branch

[The checked red wins](extra34.md) exclude three blue moves in X, eleven in B, and eight in D after 03/89, counting the earlier results. An independent reviewer compared the instrumented search and verification code with redT.cpp, reviewed the completed logs and reproduced the off-path exclusions for the uniqueness statements. Each positive has its own verifying traversal. The reviewer did not repeat the hours-long traversals. These conclusions count only cases with completed audits, even where an earlier search already suggested a first move. Next check the other direction of the 18/28 pair in B.

### One interruption of the initial star in all orders

The [signed symmetry argument](starinterrupt.md) gives a win for Bob for every order from six onward when Alice makes at most one interruption of the initial star before it fills. The leaf game is unrestricted. If the leaf game in odd order favors the first player, Bob starts it instead of taking the final spoke. He charges that spoke to Alice. An exchange at the last two or three moves rules out the all-zero score vector, supplying a negative score large enough to cover the center.

An adversarial reviewer checked the sign cases, endgame exchange and the simulation with a conceded spoke. We have specified both possible colors of the last real spoke, and the two ways the partial involution can fail. The [checks](starinterrupt.py) illustrate the proof. They include 311,877 continuations and 691,793 simulations of the concession. The proof uses no bound on the number of vertices. Next handle a second interruption aimed at an edge joining partners, or change the symmetry before that edge is played.

### Two remaining uses of D

The [wedge lemma](wedge.md) gives P on $m$ and Q on $m$ and $m+2$ from W on $m$ alone. The key is to answer a move missing a special vertex by converting its pending edge to a split with an edge meeting the new red move. On the marked board, take a blue spoke to an endpoint of a disjoint red edge.

The [new 46/16 strategy](reply46two.md) leaves exactly two uses of D among 164 terminal lines. At order eighteen they concern nine and 36 choices after `17/57 18/12`. An independent reviewer checked the wedge argument and the table for orders 17, 18, 19, 23 and 41. The two D terminals have a mark at 9 with red 03, and a mark at 1 with red 9A. A second route to the order-eighteen win is therefore W10 and a direct strategy at the two eighth moves 89 and 9A. Try changing the seventh reply before committing to 12.

```sh
python3 -B wedge.py
python3 -B reply46two.py
```

### Two interruptions of the opening star

The [even](two_even.md) and [odd](two_odd.md) arguments cover any two interruptions in every order from eight onward. After the star fills, Alice may play arbitrarily. In even order the comparison tolerates one edge redirected by moving a single endpoint. In odd order the second interruption can be answered with a plan that uses two additional blue leaf edges and reserves two red spokes. The final exchange ensures a score of at most minus two. Neither proof presupposes a positive answer to the unrestricted game on the remaining leaves.

The reviewer reconstructed the edge maps and checked 2,296 choices with 10,075 orientations. We clarified which reservation stays active if an already reserved positive is inside the four in even order. The odd strategy's decision at the last blue spoke does not require anticipating another interruption. Next test how a third interruption can destroy the signed symmetry.

```sh
python3 -B two_even.py
python3 -B two_odd.py
```

### The equality case of strategy stealing

The one-point score bound is [Cambie and Provoost, Proposition 1](https://arxiv.org/abs/2505.03497). The [location result](steal.md) identifies the extremal vertices. In particular every winning first-player strategy on a regular graph of order at least three with edges has to allow both endpoints of its opening edge as unique maximizers in different plays with the same winning degree. In a clique the second player may select either of the first two red edges after the first three moves and localize the extremes there in the event of a loss. The proof includes edge counts of both parities. The reviewer verified the equality property on all 192 labeled regular graphs with edges of orders three through six. The [finite check](steal.py) separately verifies the schedules and comparison on small cliques. Next try to preserve an additional restriction on which endpoint can be the unique maximizer when the omitted edge is chosen.

Two more positive audits, [B27 and D038927](extra34.md), both give red 17. The checked counts are now twelve blue choices excluded in B and nine in D after 03/89.

A fresh download of `a441a9c` matched all 386 tracked files. The seven Python checks for pad18, wedge, reply46two, starinterrupt, two_even, two_odd and steal passed there. The submission page was still returning HTTP 429 on the latest check.

### Beyond regular graphs

The [direct degree comparison](irregular.md) also locates the two extremes on irregular graphs unless all maximum-degree vertices lie on the omitted edge and their degree is odd. The exception allows an overlap without forcing one. The independent review identified that distinction and gave the extra restrictions on possible winning openings and the spare edge. `python3 -B irregular.py` verifies 6,274 comparisons up to five vertices. Next use distinct winning openings to constrain a single fixed strategy.

### Receipt for seventeen

On 22 December 2026 at 21:32 UTC the submission page was back online and [the proof at order seventeen](SUBMISSION17.md) was acknowledged as **sdsahj**. The result is in the queue as a partial contribution to the third question. The earlier failed attempt received no identifier.

### Where can a fixed strategy win?

The [covering argument](cover.md) forces any fixed winning first-player strategy to allow at least $n-1$ distinct vertices as unique maximizing vertices in victories by one. The [prefix version](sameprefix.md) forces different possible unique maximizers even after any three moves of that strategy except when they make a triangle. The reviewer checked the permutations, pointed out that the orientation cannot be prescribed and found a direct argument in the triangle case that excludes any **permanent** maximizing vertex. This last assertion permits ties at the maximum. Run `python3 -B sameprefix.py`. The next question is whether more moves can be fixed while keeping control of possible maximizers.

### Allowing Alice to switch freely between two centers

The [double star](double.md) allows one interruption missing both centers and arbitrary play after the last spoke in every order at least six. A separate rule covers arbitrarily many interruptions avoiding the matching on the leaves. An independent adversarial review checked the two consecutive blue leaf moves and both branches of the comparison, including the zero exception in odd order.

The first idea of just exchanging two pairs with opposite internal colors fails when their absolute spoke scores differ. The two largest entries can sum to four. The repair defers a reply and uses different withdrawals depending on the winner of a smaller signed game, so no hypothesis about that game is needed. `python3 -B double.py` checks both arrangements across 97 sizes and counts 3,912,703,104 possible schedules with at most one internal interruption through ten leaves. Next try to preserve this freedom of withdrawal if an earlier interruption already used a vertex of the critical pair.

### Three interruptions for every even order from ten onwards

The [finite reduction](three_even.md) tracks up to one delayed leaf reply and permits withdrawals after the last spoke. It keeps all touched leaves and bounded numbers of the other classes. A transition that returns to the same compressed state consumes actual moves. The independent audit checked every kind of successor, added full map and parity checks, changed the key representation and used undefined-behavior sanitization. All counts agree with the original verifier, including 2,022,191 stored positions. The estimate of 31 retained leaves has been included.

After 01/23 and 13/14 a third interruption 34 can preclude every direct symmetry certificate. The review supplied the degree-and-score count argument extending this obstruction from nine leaves to arbitrary order. With 04 and withdrawal of 14 the symmetry is recovered. Next try to extend the representation to odd order, where the last blue spoke needs a different treatment.

```sh
c++ -O3 -std=c++17 -Wall -Wextra three_even.cpp -o /tmp/three_even
/tmp/three_even
python3 -B obstruction3.py
```

### Receipt for the interruption theorems

The public GitHub archive for [2393a04](https://github.com/srfahd/erdos-778/tree/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e) matched all 396 tracked files. The eleven Python scripts for the new reductions, star arguments and extremum statements, plus the C++ three-interruption checker, passed from that download. The [grouped submission](SUBMISSION18.md) was acknowledged as **fnhuu5** on 22 December 2026. Like **sdsahj**, it is a partial result on (iii). A receipt confirms entry to the queue only.

### Two further audits in B and D

The new [B29 and D038917 results](extra34.md) have passed the verifying traversal. The reviewer checked the differences in the cumulative counts, respectively 1,375,385,461 and 1,766,113,044 further blue choices. This brings the number excluded in B to 13 of 35 and in D after 03/89 to 10 of 33. The search for B18 produced a proposed red 28 but still has no completed audit.

### Both directions of 18 and 28 in B

The [last uniqueness claim](extra34.md) is now verified. After blue 18 in B, red 28 passed a separate traversal of 2,485,294,344 open visits and 9,957,967,548 blue choices. The review connected this result with the independently checked 33 off-path exclusions. The two B command groups in extra34.md now account for 16,227,127,546 checked blue choices. The number of excluded first blue moves in B is fourteen. Try the remaining orientation of this same pair in X.

### Three interruptions in odd order

The [odd-order theorem](three_odd.md) holds from seven onward. A mark of two in one copy of the comparison can be dropped, or can represent conceding the last blue spoke. The verifier allows one leaf reply in advance or one reply delayed. The count from the original verifier agrees with independent tests including the complete maps on isolated vertices and all changes in the numbers of hidden pairs. The reviewer also checked orders seven, nine and eleven with no clipping of counts, and all labeled choices at seven. The full labeled check beyond seven was memory-limited and is not required for the proof.

```sh
c++ -O3 -std=c++17 -Wall -Wextra three_odd.cpp -o /tmp/three_odd
/tmp/three_odd
```

There are 3,380,403 stored positions in this run. Both parities now have proofs for three interruptions. The essential obstacle to removing the bound is the number of active leaves, since their graph of occupied edges is retained in full. Next try to discard entire components before the final exchange.

### Probing W10 and D10

The [ten-vertex probe](probe18.cpp) applies the joint search to the four first-move types of each game, trying every individual blue reply. This is exploratory. A question mark means the search did not supply a strategy under its pruning rules. The fixed search gave question marks for all four first moves of D and at least 03, 12 and 13 of W. No game value follows. The [variable-threshold checker](switchT.cpp) now also accepts those two initial boards. Its original T default still verified 07 with 05. Short endgame tests passed for both additional boards.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 probe18.cpp -o "$work/probe"
"$work/probe" D
"$work/probe" W
c++ -O3 -std=c++17 -DCHOOSE_REPLY -DFLEX_BLUE -DWEDGE10 switchT.cpp -o "$work/w"
c++ -O3 -std=c++17 -DCHOOSE_REPLY -DFLEX_BLUE -DDISJOINT10 switchT.cpp -o "$work/d"
"$work/w" 03 12 13 34
"$work/d" 01 03 13 34
```

The variable search can take hours per branch and has a growing positive cache. An instrumented version of W 03 reached seventeen billion search calls with no verified result. A promising alternative is to change the reduction to seek a common lower bound on blue degrees in a twelve-vertex game.

### Changing the target on the two exceptional lines

In the two positions left in [the 46 table](reply46two.md), Bob may use one of [two common twelve-vertex tasks](outside18.md). The second requires three blue incidences at 1 and four everywhere else. Bob reaches it by playing 2B and using two special splits and a concession. In contrast [the direct W10 reduction](deadline18.md) is insufficient through the third blue reply, even with adaptive exterior play under the stated independence requirement. Neither auxiliary task on twelve has been decided here. For [slack four](slack4.md) there are three distinct reduced exterior games where adaptive replies are essential. The 101 cases and the impossibility of direct reduction at the indicated stages passed a separate adversarial review. The stage-five counts are 257,792 and 447,698 positions.

```sh
python3 -B outside18.py
python3 -B h4.py
c++ -O3 -std=c++17 -Wall -Wextra deadline18.cpp -o /tmp/deadline18
/tmp/deadline18
```

Next seek a simultaneous strategy on the twelve lower bounds or a smaller obstructing subset of those demands.

### Probe of simultaneous blue lower bounds

The [probe](limit12.cpp) for the [twelve-vertex bounds](outside18.md) allows a specified initial segment of the twelve requirements. All moves stay available outside the six missing edges. The twelve-vertex graph needs 66 bits. The first 3 are stored beside the requirements so the adjacency word plus its flag fits in 64 bits. The ordinary ten-vertex key and array sizes are unchanged.

```sh
c++ -O3 -std=c++17 limit12.cpp -o /tmp/limit12
c++ -O3 -std=c++17 -DDIRECT12 limit12.cpp -o /tmp/direct12
/tmp/limit12 9
/tmp/direct12 9
/tmp/limit12 12
```

The first two runs suggest a solution for the first nine requirements, with 1,334,276 and 4,391,169 calls respectively. They are searches only, with and without the Hall shortcut. The full search has passed 600 million calls without a result. Next subject any successful subset to a separate verification, and test whether the omitted vertices can be protected simultaneously.

### Playing the clique of leaves first

The [lexicographic strategy](corefirst.md) answers Alice's first move with any prescribed disjoint edge. It wins without any early red spoke and gives a criterion on the realized scores when the two kinds of play interleave. The reviewer checked the core objective for each opening with two through six leaves, the count of available rows and the obstruction. The obstruction is an example of a possible bad completion under a restricted criterion. It does not force that completion against an adaptive strategy. `python3 -B corefirst.py` also checked 1,185,414 orientations. Next control early spokes independently of the realized scores.

### Allowing two early spokes

Bob may now play any first edge disjoint from Alice's first edge, and handle [up to two red spokes](early2.md) at the original two centers before the other clique fills. This holds for every order from four. With [one early spoke](early.md) use the ordinary same-row reply and two six-edge endings. Against a second, if the number of core edges is odd, delay the reply until the core is full. For an even number use a fresh leaf at the same center as the second early spoke. Larger scores then permit horizontal splits with a controlled set of individual rows. For the two smaller levels we checked 70 finite endings. Reviewers independently checked the parity cases and the protection of a minimum. The independent pairing proof found plans with just 278 orientations in all.

```sh
python3 -B early.py
python3 -B early2.py
python3 -B early2pairs.py
python3 -B corefour.py
```

The [earlier obstruction](corefour.md) applies from four leaves on. The reviewer checked the 630 schedules through both possible choices of a red path and 48 cases for three leaves. Next distinguish how many early red moves can force a problem for **immediate** blue spoke replies, and which of these cases can be handled by another delay.

### Every choice of nine in the common twelve

The [nine-vertex requirement theorem](nineof12.md) was verified for each of the 220 subsets. The generator and independent reader both reported 19,871,651 states and 502,710,149 blue replies. The reviewer compared every root and 342,436 first move combinations, examined the reduction to single incidences and checked that a missing, invalid or truncated stream is rejected. We added explicit success returns to the included stand-alone programs. The compressed proof expands to the same bytes as the verified stream.

```sh
sh check_nineof12.sh
```

The fixed-target W10 search also returned no certificate on 34, leaving all four first move types unresolved. The variable search is separate. The twelve-vertex problem can be probed by asking for ten of the requirements at once. The exploratory solver suggested a strategy when both omitted vertices are untouched by the six missing edges. The next step is a direct replay without any Hall shortcuts and a check of the other orbits.

### Four more first moves in B

The new red proofs [after 35 and 36](extra34.md) use 18. The two verifications extend the cumulative number of checked blue choices in that run to 7,296,349,986. Review included the symmetry swapping 3 and 4, so the results also settle 45 and 46. This covers 18 of 35 initial blue moves in B, including the two earlier uniqueness results. Continue with 37 and the four representatives at 1.

### Three additional blue exclusions after 03/89 in D

[Red 38 after 18 and red 13 after 04](extra34.md) passed their verification traversals, with 1,580,780,605 and 352,674,247 additional blue choices checked. The independent review confirmed the swap of 8 and 9 giving red 39 after 19. Thirteen of 33 choices are now excluded. Check 05 and 28 next.

### Disjoint interruptions

An [adaptive pairing of the leaves](matching_star.md) now permits any number of disjoint interruptions in even order and [a growing number in odd order](matching_odd.md). The response to a leaf edge may be determined only when the signs of two spokes are known. Until then every possible image of that edge meets an earlier red interruption, protecting it from red play. An arbitrary number of such debts is possible. The proof also gives a local test allowing repeated leaves. The reviewer found a script choice of a block unrelated to a debt. It was changed to a block affecting that debt and the checks were rerun. The finite checks concern the invariants through the terminal comparison.

```sh
python3 -B matching_star.py
python3 -B matching_odd.py
```

The unresolved odd-order case occurs if Alice's interruption takes the two last unassigned leaves together. Their edge is fixed by the desired involution. Try keeping this edge in the comparison with a score correction instead of insisting on an immediate image.

### Sharp limits of the independent comparison

With [immediate replies on the spokes](earlysharp.md) and at least five leaves the threshold for defeating the comparison is two when the core has odd size and three otherwise. The [first proof](earlylimit.md) used at least twelve leaves. If Bob can answer each early move with [any free edge](earlypasses.md), [three are necessary and sufficient from five leaves](earlypasses_extension.md). These are obstructions based on **some** favorable completion, under alternation on the core after the early block. A strategy for Bob could make such completions unavailable. A reviewer corrected the sum at the centers to include two per extra blue core move. Another checked 4,576 positive witnesses in the small unrestricted cases with a separate minimax.

```sh
python3 -B earlylimit.py
python3 -B earlysharp.py
python3 -B earlypasses_small.py
```

An extension to arbitrary interleavings needs more than the terminal comparison. Test a strategy that forces particular score inequalities at the leaves touched before the core fills.

### Reducing each size to two tests

An [injection of incidence sets](embed12.md) replaces a special target by an ordinary one. If a single is lost at a fixed vertex, one newly available edge between two targets serves in its place. The code checks all 2,509 subsets of sizes six to eleven. A reviewer examined the injection, the 55 and 11 sets of size ten, the AB root and the exact fixed-target checker. [Protecting ten including vertex 1](tenof12.md) used 236,949,513 blue responses in a direct traversal. The extra clearing rule never identifies unequal keys. A separate direct traversal for omissions 03 checked 257,426,185 responses. We stopped the redundant searches for 02 and 14 after the reduction.

```sh
python3 -B embed12.py
c++ -O3 -std=c++17 tenof12.cpp -o /tmp/tenof12
/tmp/tenof12 AB
/tmp/tenof12 12
```

The second model omitting 1 and 2 is still under study. The unrestricted twelve-demand search reached three billion calls without a verdict. Neither computation is a proof of failure.

### Transferring the ten bounds back to eighteen

In each exceptional line, Bob can [confine the maximum](pairbounds.md) of any strict red victory to a prescribed pair within a specified set of twelve. It must be unique. For a pair of fresh vertices the other member must be a global minimum and the winning margin is one. The reviewer confirmed that the same strategy supplies both conclusions. Cancellation of common crossings is applied in the projected game **after** the injection. The two tests below check 66 abstract pairs, both actual prefixes and all choices of the fresh labels. The public revision of the nine-row reader again verified all 220 choices and the ten-row driver repeated AB with 236,949,513 replies.

```sh
python3 -B transfer18.py
python3 -B pairbounds.py
```

A direct independent allocation of the 39 AB moves and 21 residual moves fails by a sweep at a vertex outside the embedding. Try having Bob take the internal edge of a fresh pair immediately after the next red move and then change the protected rows. The first fixed-target tests of this rule failed to yield certificates after red 04 and 05 in the twelve-vertex labels.

### One more direct attack in D

[Red 13 after blue 05](extra34.md) passed 85,040,702 additional visits and 319,705,232 blue choices in the verifying traversal. The reviewer confirmed that the swap of 8 and 9 gives no further case here. The cumulative total of both D groups is 11,141,281,351 choices, with fourteen of 33 blue moves excluded after 03/89. Next check 07.

### Delaying an independent copy of AB

[Postponing the choice](pairbounds.md#delaying-the-choice-of-the-ten-vertices) does not suffice if the embedded 39 edges have to be untouched and one only credits their 29 promised incidences. In any feasible lower-bound problem on a simple graph with Alice next, every free degree is at most the sum of all slacks. Before a short red matching one omitted vertex violates this inequality, and later the free copy is impossible. A reviewer checked the timing and the sweep argument. The next possibility is to preserve a partially played model game.

The unit-margin conclusion also holds for the original pair 03. The [example with 08 omitted](margin08.py) checks that the numerical guarantees alone allow a margin of two elsewhere. Run `python3 -B margin08.py`. It does not show that the illustrated coloring can be forced.

### Twenty exclusions in B and seventeen in D

[Red 18 after 37](extra34.md) passed the checking traversal with 1,577,239,885 further blue moves. The reviewer confirmed that the same reply works after 47 by the symmetry exchanging 3 and 4. In D after 03/89, the new wins after 07 and 28 account for another 313,611,713 and 2,955,153,098 blue choices. Exchanging 8 and 9 gives red 19 after 29 as well. The next representatives are 38 in B and 08 in D.

### Removing the odd-order restriction

The [last-pair modification](last_matching.md) gives a win against any matching of interruptions from order five in odd order, completing the [even-order proof](matching_star.md). Bob can switch from a center target of zero to two and keep the first move on the leaves. With two fixed points the sign defects are plus two and minus two, still allowing the comparison. The reviewer checked the count of promised red spokes and the special assignments, and extended the ordinary comparison to five. In cases 1 and 2 exactly two leaves in all remain in the pool and both are undecided. The check `python3 -B last_matching.py` exhausts the continuations through the comparison on five and seven and samples larger orders. The reviewer also exhausted the 2,014,704 continuations on nine in a separate check of the invariants and timing.

This does not cover arbitrary repeated endpoints. Next test an extra interruption sharing an endpoint with an earlier one, particularly a move which is its own image.

### Follow-up on the disjoint case

Erdős Problem a Day acknowledged [the partial submission](SUBMISSION19.md) under [qgwv5g](https://erdosproblemaday.com/submission/qgwv5g). It points to public revision `938701879444cdafbbc2d14cd42a6d11bcebae75` and includes the disjoint interruption theorem in both parities, the odd three-interruption theorem, the core-first strategies and sharp limits, and the reductions and checks on twelve. We compared the 438 files in the prior public archive, checked every subsequent change in this submission against the published sources, replayed the two degree tests and ran the new star checks. The acknowledgment indicates receipt only.

### Changing the objective after the first red core move

The new [response on twelve](first18.md) guarantees the actual comparison over 25 first edges in either of the two remaining lines, in addition to the case where Alice takes 47 before starting the twelve-vertex graph. The original search traversed 677,600,463 responses cumulatively, including negative tests for 04, 05, 06 and 02. Only positive tests are used. The production replay of 12, 15, 24 by themselves checked 315,668,798 replies. Counts change when earlier positions are cached. The independent reviewer checked all five positive roots, their relabelings, the table using exact keys and the treatment of the exterior moves.

Play AB in blue on two still unused ordinary vertices and withdraw their sum. The two sets of crossings are split. On the other vertices demand two at 1 and three elsewhere, with **two** initial reds in succession on the smaller board. Next check red 27, 46, 56. For the other types try postponing the two mixed splits and including the score of 2B directly.

### Ordinary against ordinary

The [sixth positive test](first18.md) is 27, which covers all fifteen edges between ordinary vertices. The direct traversal from the experimental checker used 315,916,326 additional red choices with verified blue answers for this root, reaching 993,516,789 cumulative choices. The two remaining tests 46 and 56 failed to give a strategy in this approach. The reviewer checked the six positive roots and the coverage. A new way to avoid these two tests is to postpone the mixed splits.

### Delaying the mixed splits

[Leave all three links free](mixed18.md) and wait for the first of 64 moves. Once a red edge has been added to the holes, its incidence is indistinguishable from an earlier hole for the score calculation. A withdrawal can include a vertex incident with one missing crossing. This observation covers the two troublesome types 46 and 56 and all ordinary red contacts at the triangle. A separate auditor assigned the physical edges and checked the orientations for all 128 initial moves. The remaining choices are equivalent to three games on eleven. Check them with the extended reader, keeping the whole key including the score at the contracted pair. The search for W10 is independent of these three tests.

```sh
python3 -B mixed18.py
c++ -O3 -std=c++17 mixed18.cpp -o /tmp/mixed18
/tmp/mixed18 A04
/tmp/mixed18 A05
/tmp/mixed18 B06
```

An independent projection to ten without vertex 1 and the exploratory test of eleven requirements have also consumed over a billion calls apiece. No negative conclusion follows from their running time.

### Changing the first response to 89 in C

The [new blue proof](switchC.md) takes 18 after 08, 89. The search was prompted by a failed red search for C088918 at 203,714,335 calls. The new proof checks 3,440,930 red choices, using thresholds from one through five. A separate reviewer compared the instrumented code and the published driver, inspected the verification and checked the previous coverage. The composite strategy now leaves at most 48 gaps through the fifth red move and 452 through the sixth in the triangle after 34. Only 18/19 89 in C remains uncovered. Check that continuation first.

The red verifier also confirmed [08 and hence 09 in D](extra34.md) after 03/89. This adds 687,928,409 blue choices and brings the total of excluded moves there to nineteen of 33.

### One repeated endpoint among the interruptions

The [repair strategy](one_repeat.md) handles one repeated leaf at an arbitrary time within a linear bound on the number of interruptions. In particular Alice can take a proposed delayed reply. When a two-element orbit becomes entirely red, use the two crossed edges in blue instead. A fixed red interruption requires a different comparison with a one-edge redirection. The independent audit checked both signs of the discrepancy, 106,252 transitions, and 1,680 additional adversarial samples. Rerunning `python3 -B one_repeat.py` checked 12,060 continuations on seven and 36,498 on eight, then sampled ten further orders. The next step is to remove the numerical cap when the pool runs out before the first repetition.

### One exceptional line covered at eighteen

In the [new withdrawal](corner18.md) Bob can take a triangle corner with an ordinary vertex. This gives a small game on eight edges where the reply takes one of two links and the rest can be split. The checker verifies the isomorphism with the earlier successful game 12. A second audit from the original history covered both orientations of B06 and 2,688 choices per orientation. The 9A line is now covered. In A04 and A05 using a six-edge game instead leaves a common forty-edge test. The uniform search on this test returned no certificate after 95,338,549 replies. The next step is to isolate a vertex that no longer needs help on its other edges.

The production run of `27` alone in [the first-move test](first18.md) verified 989,452,696 replies with 47,472,524 cache misses. The [D continuation](extra34.md) after 23 is also verified against all blue replies, giving twenty exclusions and 15,537,238,950 cumulative blue choices in the two runs. A separate reader checked the move and counts.

### Separating six edges in A04

The vertex 4 after A04 has six available edges. [Three splits suffice there](isolate18.md). The remaining game was independently verified with two array sizes. The first run checked 100,084,131 replies with 24 index bits and the published source checked 89,276,814 with 25. An independent reviewer checked the reduction, the cache and the first run. For A05 the same approach leaves one missing incidence at 5 even when keeping a single at 0. The search did not give a proof on that smaller board. Next try keeping more of the incidences at 4 and 5, and test the six-move auxiliary game with a different extra edge.

### Removing the repetition bound in odd order

Use [a prescribed first move](odd_free.md) in one of the two linked plays when there are two fixed interruptions. This fixes the sign of one discrepancy, allowing the other to go either way. The argument includes the capture of the first exceptional image. The run of `python3 -B odd_free.py` checked 87,872 complete prefixes at order seven and 3,300 samples. A separate reviewer repeated these and ran 1,050 independent checks of the free-edge bijection. The [shared-endpoint lemma](shared.md) offers a second way to make the two corrections when their blue edges share an endpoint. Its even-order version needs a separate parity calculation. The outstanding even case involves the last three unassigned leaves, when Alice can fill their triangle with two red edges against one blue edge.

### W10 alone suffices

The [six-edge auxiliary game with 07](corner18.md#a04-and-a05) gives two different forty-move games. The original computation and the new production run of `six18.cpp` both verified 409,911,115 responses for A04 followed by 60,419,556 for A05, with 21,503,668 total cache misses. The separate audit checked the auxiliary responses, both hole lists, the extension of the earlier tables to eighteen and the elimination of D. The 89 and 9A branches are both covered without W10. The next step is to remove W10 itself. Its remaining uses in this strategy are the two terminal classes after 16/12 and 24 lines of the 46/16 table.

### Removing the two uses after 16/12

Bob can [remove three pairs](paths18.md) with one of their sums at most minus four and leave three red holes on twelve, with maximum degree of the holes two. Every red choice adds a fourth hole. The four-hole table works in all ten possible shapes on ten. Independent classification of all 147,735 labeled choices satisfying the degree bound assigns 123,480 to 12, 18,900 to 24, 4,725 to 27 and 630 to 0507. The remaining 1,260 choices are four-edge stars. The reviewer verified all opening counts and the reservations. The only W10 uses remaining are in 46/16. For 27 an alternative blue reply of 12 before any withdrawals allows stopping at known games except when Alice plays at 7 to a fresh vertex. Work next on that variant and on a change to 05 instead.

The [D calculation](extra34.md) verified 37 with red 17. The two commands now account for 16,024,978,272 checked blue choices. This excludes 21 of 33. Blue 13 after 18/19 89 in C returned no proof at 3,088,419,402 calls. Try changing 19 itself.

### Public snapshot and pending submission

All 459 tracked files in the anonymous archive at [42f331d](https://github.com/srfahd/erdos-778/tree/42f331dc17ae493ce621855af72a43cd71c5e787) matched. The five Python checks and the independent A04 verifier were run again from that copy. The form declined [this draft](DRAFT20.md) at the daily intake cap on 22 December UTC, with no reference number. Retry the grouped submission after the cap resets, incorporating further reviewed results if available.

### Three red edges on twelve without a shape restriction

The [fourth red spoke](star12.md) is the exception to the four-hole proof. A blue spoke and three splits give an eleven-vertex game on the leaves. Withdrawing a fresh pair there reduces to two checks on nine. The independent audit checked both orbits and the role of the weak demand at the blue leaf. The production replay on nine verified 7,780,216 replies. Thus all C cases in the two-round opening of a marked fourteen are covered. This has a different use from W10, which requires the full comparison even without any earlier negative pair. Tests of the nine with two holes and the weaker demand at a vertex outside both holes were successful for disjoint holes only.

### Another exclusion in D

[Red 26 after blue 24](extra34.md) passed the independent traversal, adding 1,367,552,074 legal blue choices to the earlier count. Both reviewers checked the update. The two groups together now verify 17,392,530,346 blue choices. This brings the number ruled out to 22 in D after 03/89. Keep testing the other representatives, including 38. We have no conclusion from a candidate without the final verification line.

### Shifted scores on twelve and two further replies in D

[H on twelve](shift12.md) with two red moves before Bob's turn reduces to the marked ten whenever a red edge goes from the negative vertex to an unmarked vertex. The initial reviewer pointed out that withdrawing both leaves of a path through the negative vertex need not work if one leaf is the positive vertex. The unified rule instead withdraws the negative vertex and one unmarked neighbor **before** the second red edge. With the four-hole table this covers 2,045 of 2,145 choices. A transfer of the remaining double spoke by identifying only the sum of its center with the negative vertex does not yet work. The Q12 strategy changes partners. Investigate keeping both vertices active through the next response.

[The red win in D after 38](extra34.md) extends to 39 by exchanging 8 and 9. The reviewer confirmed the cumulative counts. The verification of 38 brings the total number of blue choices in the two runs to 18,194,889,858. This leaves nine candidate responses after 03/89.

### Removing the bound in even order

The [last triangle](even_free.md) can be arranged so that its repeated leaf has score three. The other two scores are opposite. Withdraw those two leaves and compare *different* blue payments at the remaining one. Switching this leaf with an exterior vertex requires at most two redirections and one of the signs can be prescribed. In the linked sum only one entry is two, all others vanish.

An initial comparison preserving the triple failed, since the total on the triple in the linked sum can reach four. A timing objection was also raised. After choosing the special payment another interruption might change the exterior graph. The revised strategy begins the comparison virtually, leaving the special payment reserved while promised red spokes remain. All these payments are protected by the unique repetition condition. The adversarial review checked the two interpretations of the triple, the protected moves, the transfer to the earlier shared-endpoint lemma, and the bijection for both signs of the prescribed move.

The production tests of `even_free.py` at eight visited 176,692 states, with 126,997 transitions to a final comparison including 3,164 with the new rule. They also sampled 1,500 more games. The independent `compare_even.py` tested 1,044 cases. These tests are separate from the proof for arbitrary even orders. Combined with the [odd-order proof](odd_free.md) and the earlier finite results this gives every order from four under the sole restriction that one leaf can repeat once. Try allowing unbounded repetition of that one leaf.

The earlier certificate suite `sh check_responses.sh streams continuations` completed again, including all the base continuations for C. The last direct continuation in that run verified 6,204,400 red moves. A new search changing 19 to 13 is still inconclusive.

### Four links after 17/57 28/12

[Return to an earlier withdrawal](fourlinks.md), taking out 46 and 57 before the eighth red move. That leaves 84 choices on fourteen. After either 89 or 9A take 2B and retain all four links to this pair. The auxiliary table covers 65 of 66 red choices in each case. On the other choice use 8B/0B. The new tables cover all 64 next moves in B and 53 of the 64 in A. A third table, tested separately on all 62 replies, raises A to 60 of 64. The reviewer expanded actual physical edges, including all split orientations, at both stages of the audit. This covers the 9A line and reduces the 89 line to 08, 18, 38 and 09 in the original labels. These four moves come from a branch different from [the earlier 89 and 9A pair](corner18.md). Run `python3 -B fourlinks.py`. Next try keeping the two remaining links active across the move at 8.

### One arbitrarily repeated leaf

The [star and matching theorem](hub.md) permits arbitrarily many red interruptions at one leaf in odd order, and any such star plus disjoint matching subject only to the old linear bound on total interruptions in even order. To prevent a late conflict with the special pair, the second contact of the hub with it can be paid by a blue edge fixed by the involution. This changes which missing images have to be exchanged in the comparison.

The adversarial reviewer found a timing failure at eleven. After `2, (0,1), 6, (6,7), (2,8), (3,8)` in the test labels, the mate of 8 could still be ambiguous. The correction settles its block on first contact with a special endpoint. The regression and all two-turn extensions followed by spokes were checked independently at 11, 13 and 15. The reviewer rechecked the four changes of exceptional payments and their signs. The next step is to remove the numerical bound in even order, where the edge between the hub and a member of the last triple may be unavailable.

### One more move after the four links

Answer [04 by 56](fourlinks.md#the-move-04), then split both links and withdraw 56. This gives unequal degree requirements. Splitting two edges at 3 first was inconclusive in both variants tried. The unsplit game succeeded. The reviewer checked the reduction, the code and the distinction between the cumulative exploratory count and the isolated one. A new run of `last04.cpp` from the empty cache verified 280,711,386 red moves. The remaining cases are 03 and 13 up to symmetry. The tempting idea of reducing 03 to a diamond of five holes fails by the two-target attack below.

### Two attacks from tight vertices

[Distinct representatives](tight.md) give necessary conditions for simultaneous blue demands on any simple graph. This proves that the diamond among the five-hole cases fails. In review we separated blue replies joining two ordinary vertices, which leave four tight corners but may leave only four untouched ordinary vertices. In this case even the first inequality fails. The attack also gives exact thresholds for a missing triangle on nine and a missing four-clique on ten when demands are three except at some prescribed corners of demand two.

The constructive part uses [the weak corner test](weakmark.md), which also proves a twelve-vertex game with three scores of two and a missing triangle. Independently checked were the 52 direct moves, all 671 second moves after other openings and 1,651 orientations of individual exceptional split lists. Our direct K9 run and the two independent runs agreed on 2,745,469 replies and 154,022 misses. A next target is the analogous position with two free links to the sum of an earlier pair.

### A five-leaf comparison in even order

The [additional interruption](hubextra.md) raises the proven bound for a single repeated leaf of arbitrary degree to $2+\lfloor(n-2)/4\rfloor$. The hard case uses every available leaf in blocks of four except the final fixed point. Two different payments and a relabeling on five leaves suffice. The reviewer checked the signs, timing and integration with the triple rule. A replay of `hubextra.py` covered 2,200 sample plays, including 503 uses of the five-leaf comparison. Next try to preserve this local comparison if an earlier interruption already used the repeated leaf twice.

### The first corner in the four-link strategy

[Answer 03 with 13](reply03.md). The two possible intervening rounds commute and the forty terminal rows use two new tests D1 and D2 on ten. The reviewer expanded all terminal choices including 58 after each ordering of the two rounds. The fresh production run verified the same 57,512,733 replies. This resolves original 08 and leaves the equivalent 18 and 38. Try interchanging the two remaining corners on the next blue move.

### The last two corners

[Answer 13 with 23](reply13.md) or reverse these moves. The two exchanges bring the game to previously proved positions. In two other cases the extra edge of the hole graph changes and E1 or E2 suffices. The adversarial reader checked the transpositions, 51 direct choices and all 60 in R. The fresh production run verified the same 96,812,131 replies. This resolves the entire branch 17/57 28/12, replacing ten of the 24 lines of the 46 table that used W10.

### Play 2B immediately after 18

The [earlier change of answer](early18.md) withdraws 46, 57 and 2B together. It solves the whole branch after 17/57 18. One can discard the earlier ten uses of W10 in this branch and both uses of D10. Three opening rows settle 52 of 64 moves. In the three other types the new tables settle all but one red move, namely 23 in R. In that case the linked game on ten passed both with the last link active and with the link split off against a clique edge. Keep the latter proof. From a cold cache `early18.cpp` verified 78,996,172 red moves. A reviewer reconstructed all 153 original edges and expanded the moves and auxiliary games separately.

Together the new proofs leave only 17/57 48, 17/57 58, 27/78 19 and 27/78 49 in the old list of 24 W10 uses. No use of W10 in a different branch of this order is required. Try 29 in the first two, keeping two links of a marked triangle. For the last two, 27/24 instead of 27/78 would give the negative sum on 24 early, leaving six links.

### D after 03/89 and blue 45

The [reply 13](extra34.md) passed the full traversal with 1,476,525,398 additional blue choices. A reviewer checked legality, cumulative counts and the remaining eight choices. Next in this group is 47. The independent computation on C after 18/13 still has no verdict.

### Two branches reach the same marked triangle

After 17/57 either 48 or 58 permits [29 with two pending links](linkmark.md#the-earlier-48-and-58-lines). A 19-row table handles the eight ordinary neighbors of the mark in addition to two links and 52 choices missing the mark. The [linked corners](replymark13.md) are covered by 16 more rows including the nine-vertex test with two pending links. That test verified 13,500,820 replies, with 734,596 cache misses. The adversarial reader checked 501 split orientations in the first table and 889 in the second, and reconstructed both withdrawals. Only red 03 in the new labels, or 18 on the full board, is outside these tables. Try delaying the split that raises the score of 8 to two.

### Two more replies in B

[After 38](extra34.md) Alice wins with 18. The verification covered an additional 2,939,176,324 blue moves. The reviewer confirmed the counts and the exchange of 3 with 4, covering 48 as well. This gives 22 choices for Bob eliminated in B. Next in this group is 39.

### Avoiding the last marked triangle

[Answer 48 by 68 and 58 by 78](reply48.md). Both replies reset vertex 8 after the withdrawals of 46 and 57. This leaves 86 red choices of five types. For a first edge at 0 three continuations reach exactly earlier positions. The other cases use 35 new terminal rows and no new tests. The adversarial reader checked all five types, the three identities with earlier positions, and the small games without the negative-slack shortcut. Only two W10 uses survive anywhere in the proof for order eighteen. They are 19 and 49 after 27/78. Try alternatives before the 02 withdrawal.

## 23 December 2026

### Submission 9mmbud

After the previous intake limit the form accepted [the combined submission](SUBMISSION20.md) as partial at 00:00 UTC. Receipt 9mmbud was confirmed by email. All 494 files of the [public snapshot](https://github.com/srfahd/erdos-778/tree/26c6a6126acb7cd43a7c8c93b5a145592af5a099) matched the local files, and the final changed tables ran again from the public archive. No mathematical verdict was implied. The earlier unaccepted draft has been marked superseded.

The search for C after 18/13 ended at the working limit of 50 million stored positive states after more than 15.5 billion calls, with no conclusion. The 18/15 search continues. For the main problem, examine the two remaining lines at eighteen, including an alternate reply to 27. In the general single-hub problem try a final comparison when the hub threatens a last fixed edge.

### Replace 27/78 by 27/17

[Withdraw 02 and 17](branch27.md), preserving four links to 17. On a clique move, an extra split may involve the edge 56. After the link 47 answer 37, then treat 56 and the two remaining links as a group. If Alice plays one of these, take a free link and concede the third move. This avoids having to deal separately with the timing of the 56 move. Independent reconstruction of the physical edges covered all 93 first moves and 91 further replies after 47/37, including both possible blue links in the final group. The reviewer found no objection. This changes strategy before either withdrawal in the old 27/78 branch and removes both of the last W10 lines. Next verify the composition from the opening, including all earlier certificates.

### Assembly at eighteen

The [complete order-eighteen proof](win18.md) uses the 17-to-18 lifting only for the ordinary initial tables. On the 16/12 side, replace both 78 and 89 after 07/05. On the 46/16 side retain exactly 70 terminal rows and change the strategy at the five listed entries. These retained rows give 4 ordinary fourteens, 14 Q14, 16 P12, 35 Q12 and 1 QX12. A separate audit of the chain checked that no W, M or D hypothesis was being carried over into the proof. In particular only the concrete three-link strategies are invoked by fourlinks. The last 27 branch was reviewed independently, including a separate enumeration in physical labels.

All components passed in separate runs. The [combined script](check18.sh) checks four groups. The table group passed, including the independent table of the 27 branch. I started an additional repeat of the three computational groups. D and E drivers now also signal any unsuccessful search by a nonzero exit status. I discontinued the separate W10 search after 54 billion calls with no conclusion. Its result has become unnecessary. The published problem, [formal wording](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and [working report](https://erdosproblemaday.com/report/778) were consulted again. No priority claim is made.

Next isolate the reductions still valid at larger orders. The 27/17 construction relies on marked and single-edge games at the two smaller sizes. Requiring an absolute ceiling of three on a core of unbounded size would be a separate and much stronger condition.

### Independent reconstruction

An independent reviewer used all eighteen labels directly in a further check of 2,119 red choices across 15 representative nodes. The 84 unchanged choices after 07/05 give 70 P10 and 14 Q12. The reader also agreed with the 70 retained rows on the other side. There were no remaining objections to the composition. Specify Python 3.10 or later because the table code compares counters with absent zero entries. The table group also passed from the downloaded public source.

### Intake status for the proof

The form returned its daily intake cap for [the new submission](DRAFT21.md) on 23 December at 00:11 UTC. The [public proof snapshot](https://github.com/srfahd/erdos-778/tree/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40) includes the version clarification. All 500 files of the earlier snapshot matched the archive and both changed documents were then compared against the public raw files at this revision. The site receipt 9mmbud belongs solely to the previous two-line reduction. Retry the form after the daily intake resets. No separate email was sent.

### Pairwise intersection and delayed responses

The [intersecting-family theorem](pure.md) handles an unbounded star of interruptions including the possibility of turning into a triangle on the third move. In even order first settle undecided signs and carry the images as debt. A star cannot reduce the pool to one leaf until enough turns have elapsed to settle all signs. The first target avoids both possible common leaves, and later ordinary targets miss the one common leaf. Triangle completion needs a separate check when a special edge is involved. The previous finite proofs supply orders four through six.

For one arbitrary star plus a disjoint matching in even order, the [single possible excluded edge](hubedge.md) can be handled in three patterns on five or seven leaves. A [fourth pattern](isolated.md) uses an exterior matching edge. The restriction outside these patterns is genuine in the statement, with no assertion of a corresponding Alice win. The reviewer asked for the unresolved block list to be included explicitly in the test key in `pure.py`. After the change the counts were still 6,091 and 31,529 nonterminal states, and 2,400 sampled plays. The local tests in `isolated.py` checked 16 configurations and `hubedge.py` included 1,500 sampled continuations. These are checks on the construction. The general results follow from the comparisons. Next try allowing two leaves to repeat and covering all the remaining single-leaf cases at even order.

### An opening between leaves

[One specified leaf](coverodd.md) suffices for interruptions covered by two leaves in all odd orders from seven. Bob pairs this leaf with the second endpoint of the opening edge and plays their edge in blue. If the leaf is that endpoint, pick any partner. The prescribed pair isolates an even set where the star correction can be used without knowing its hub in advance. The crossings can be split throughout. The independent review found no objection. I reproduced 29, 256, 1,645, 9,386 and 50,443 states of the ordinary rule in `python3 -B coverodd.py`. The next issue is whether one can allow a matching disjoint from that star without blocking the correction on a free crossing.

### Keeping one link after 27/17

The [reduction](lean27.md) applies to $n=m+8$ with P and Q on $m$ and Q on $m+2$. A first version needed the marked game on $m+2$ as well. Leaving a link from the next board to a pair of sum minus one allows Bob to split it against a different edge according to the first red move. This removes that larger marked game. The review found no objection for either position of the mark, including the minimum $m=2$ as a conditional statement. At nineteen the counts are 70 ordinary, 116 P11, 847 Q11 and 102 Q13. At twenty they are 76 ordinary, 126 P12, 1,002 Q12 and 117 Q14. Running `python3 -B lean27.py` reproduces these. This only handles the specified branch. The current obstacles for the rest include P13 and a way around W11 on 16/12, since a pair of sum minus four no longer guarantees a vertex at minus three.

### An obstruction for every odd increment

The [odd increment argument](gapodd.md) starts with a matching chosen in response to the first blue move. This forces a limit on choosing a core with exactly one blue move and no red moves already played, regardless of the time of commitment. Forced responses within a row and parity in the remaining crossings exclude the prescribed independent strategy for $2h+1$ extra vertices at singleton bound one, also at bound two when $h$ is even. The proof uses no enumeration. A reviewer checked the five-vertex argument and then the extension including $h=1$. The last red edge from fresh vertices is needed to rule out the second internal blue edge. This does not exclude using information about play on the core, or comparing exterior vertices without a partition fixed at commitment. In particular it leaves the singleton bound three untouched.

### Separating crossings independently

In [the stronger odd-order result](coverhub.md), splitting each of the two unrestricted leaves' crossings at its other endpoint keeps these moves independent of the evolving pairing. This permits a star of arbitrary size and a disjoint matching in the rest. The first fixed interruption can use an ordinary assigned pair to make a correction. If the second fixed interruption uses the auxiliary pair, completing a blue orbit restores the comparison. The review checked timing, the split of the remaining crossings and the case of four ordinary leaves. Running `python3 -B coverhub.py` gave 831 nonterminal states, 540 closing moves at seven and 1,500 sampled plays with 25 completed orbits, 12 captures and 11 preventions followed by a fixed pool move. Next check what happens if a triangle closes instead.

### Keeping a link with one red edge

[The linked Q reduction](pendingq.md) uses Q two vertices down. It works for all three positions of an endpoint relative to the preplayed red edge, with the two equivalent positions handled by exchanging labels. Both orientations of the exceptional split satisfy the necessary inequalities. The proof passed review and I reproduced 13,555 cases of `python3 -B pendingq.py`. In particular linked Q15 and Q16 now follow. An ordinary Q15 with no negative correction remains separate.

### Two more exclusions in B

[After blue 13 or 14](extra34.md) Alice wins with 06. B13 was the first case in its process. The verification finished after 3,148,858,515 visits with 12,638,686,751 blue choices, counting repetitions. A reviewer compared the instrumented binary source to `redT.cpp`, checked the traversal result and confirmed that the 3,4 symmetry fixes 06. This brings B to 24 excluded blue moves of 35. B39 and D038947 are still searches until their verification traversals finish. The exploratory C08 reply 18/15 hit the fifty-million-position storage limit after over 19.8 billion calls. This proves neither outcome. Now test 18/14 and 18/17.

The new grouped `sh check18.sh ten` run also finished with exit zero. The cumulative counts for the three commands were 315,668,798, 661,111,937 and 989,452,696, as in the result. The tables and other groups had already passed.

### Triangle completion with the two separated leaves

The [triangle extension](covertriangle.md) preserves the strategy until the third interruption in the smaller set. It uses a prescribed sign on one redirected edge in two cases. The four-leaf ending needs a direct argument. The independent review checked the two debts and the choice of which linked play opens at the prescribed edge. I reproduced 16 four-vertex terminal vectors and eight linked sums using `python3 -B covertriangle.py`. The next objective is a corresponding result for even orders.

### Two centers with an unbounded star of interruptions

The [two-center theorem](doublehub.md) splits the spokes separately at both ends of the first edge, pairing the two remaining spokes at an odd fixed leaf if needed. The key change is to wait to prevent a fixed red edge until **every other edge** at the hub has been taken. Thus prevention never interferes with triangle closure. An unmatched edge can meet the fixed leaf because its incidence cancels at that leaf under redirection. The strategy also handles a fixed first interruption before the hub is known. The independent reviewer found no objection including the last exchange at five leaves. Besides reproducing all seven counts, the reviewer varied the auxiliary choices at five through nine leaves and obtained 141, 681, 1,505, 5,257 and 11,033 states. Next try allowing two disjoint interruptions under this spoke rule.

The earlier verification group for `sh check18.sh win` finished with exit zero. The four component commands of the combined run have therefore all passed. In particular these reruns regenerate the six large direct tests and check the marked-twelve dependencies.

### Two branches on nineteen and twenty

Retaining the last crossing used as a concession changes the proof requirements for [the tables after 26 and 46](linked19.md). The former closes. The latter still leaves red 67 after 46/12, or the two alternatives 48 and 78 after 46/16 17/12. All three are before Bob's choice. One root game used elsewhere is [the marked seventeen with a blue edge](m17links.md). Its new reduction uses only the triangle, path and star on eleven with three red edges and **Bob next**. The three together are equivalent to W11 since the fourth possibility in W11 withdraws to D9. The reviewers checked the lifted rows including the minimum order, both symmetries and all 303 cases in the three marked tables. Run `python3 -B linked19.py` and `python3 -B m17links.py`. Unknowns include the three C11 games and unlinked Q15.

### Three arbitrary interruptions at the two centers

The [three-interruption theorem](doublethree.md) uses up to three free images at the end of the spoke game. The last two choices leave only a directed triangle of differences or two independent transfers. One prescribed opening suffices to keep the sum of the two largest entries at most two. The reviewer reproduced the full deterministic checks and separately allowed every auxiliary choice on six, seven and eight leaves. At eight the extra enumeration visited 18,885 states, including 192 with three corrections forming a cycle and 384 with a free outside pair. The reviewer checked the signs of the explicit bijections as well as those from the search. Next test how far one can continue through four fixed edges using new permutations of the occupied path and deferring the last correction until all spoke signs are known.

### Relaxed exterior conditions

For transfers with four extra vertices, [an obstruction from order eighteen in the core](fourmax.md) allows a positive exterior sum, provided the exterior maximum plus minimum is nonpositive. This is a separate condition from the earlier obstruction. For an odd increment a [three-singleton bound](gapthree.md) complements the odd increment proof. Each argument passed independent review. Running `python3 -B fourmax.py` gives seven reduced cases from 174 descriptions per parity. The [pairing version](fourmaxshort.md) gives 110 checked orientations in `python3 -B fourmaxshort.py` without minimax. A remaining direction is to allow a small positive exterior maximum covered by the core even when the exterior comparison itself fails.

### One more exclusion after D 03/89

[Red 07 wins against blue 47](extra34.md). Its verification added 587,617,412 visits and 2,169,935,250 blue choices. A reviewer checked the instrumentation, incremental counts, 407,491,464 target closures, 2,840 internal-edge cases and the remaining symmetry. The seven gaps here are 48, 49, 57, 58, 59, 78 and 79. Blue 48 is being examined next.

### Two unrestricted leaves at even order

The [even-order result](covereven.md) permits a triangle or a star of size at most $(n-6)/2$ in the remaining set. The comparison vector with entries minus four, two and zeros permits a score of three at the center. This leaves enough room to split the crossings at the two unrestricted leaves and avoid guessing the hub. The reviewer checked the timing of the debts and the terminal exchange of signs. I reproduced 66,405 nonterminal states and 25,017 terminal transitions at order ten, including 7,804 triangles and 2,158 after resolving a block, as well as 1,000 sampled plays. Next investigate deferring the auxiliary blue edge until just three leaves remain in the pool.

### An actual loss against independent row guarantees

[Four extra vertices](fourlarge.md) suffice for a limitation on the whole outcome. At core order $m\ge192$ allowing one positive row of at most two and any number of preplayed core blues does not suffice if the chosen core is still free of red. Alice can force a strict win against such a policy. The proof uses the matching opening, an adaptive choice of the outside vertex to attack and an exponential weight to play the core second in the overall strategy. The review checked spare simulated blue moves, both uses of monotonicity and the bound of eight core blues. For the last numerical comparisons use exact arithmetic.

```python
from fractions import Fraction as Q
a, b, c = Q(6,5), Q(24,25), Q(3,2)
assert 192+16*a**8 <= 192*a**2
assert b**191*c**48 > 192**2*a**4
assert b**3*c*Q(192,193)**6 > 1
```

This does not show Alice wins against unrestricted play. One possible extension is to allow a red start in the core.

### Four interruptions with one shape left

The [four-interruption proof](doublefour.md) leaves only a triangle with a pendant edge and two partner edges. Of six small configurations from the first exploratory search, three have four fixed edges in red. One of these passed directly when the fourth reply was allowed to complete an existing orbit. For the other two, search permutations of the occupied vertices and their partners after the spoke signs are known. The [first table](links3.txt) is complete. In the [second](links5.txt) a single missing string 21010 is excluded by delaying the third correction. The two tables were generated by permutation enumeration and are verified without a solver in `python3 -B doublefour.py`.

An independent reviewer tested all 323 table entries using explicit free graphs and reproduced the counts for both parities. The reviewer pointed out that two fresh partner pairs can also enter on a fixed red move with a correction to a fresh pair. I corrected that sentence. The bound of eight pairs suffices in either case. The remaining barrier is a four-vertex triangle with a pendant edge on two partner pairs. Try choosing the earlier blue correction with its spoke signs already partly decided, or withdraw a pair before the final comparison.

### Exact classification on ten with five holes

The [five-hole result](fiveholes.md) generalizes the four-hole proof to all cases except the diamond and maximum missing degree at least four. The eight direct cases all passed, with 6,934,146,340 replies checked. The verifier uses the same fixed-size cache as the six earlier checks. The reviewer recompiled the original driver against the current verifier, obtaining a byte-identical executable, and checked that the repository driver differs only in validation, failure handling and formatting. Independent orbit counting gives 871,920 labeled inputs from the eleven reductions, 30,240 from the two earlier forty-move cases and 271,719 from the eight direct tests. The 1,260 diamonds and 46,620 cases with higher missing degree bring the sum to all 1,221,759 labeled inputs. The reviewer also checked the consequence for four holes on twelve. For a four-cycle on twelve the next move can form the forbidden diamond. The fresh withdrawal alone then fails, leaving the unrestricted strategy open.

### One round in the marked thirteen

The [one-round reduction](oneround.md) changes the reply on the second red spoke and reuses the triangle strategy for a mixed interruption. It suffices to win $U_1$ to cover P13, Q15 and M17. An independent reviewer checked the rules including the transfer at the neutral center. The [enumeration](oneround.py) passed, including the 135 possible red openings in both M17 classes. The [withdrawal obstruction](starq.md) limits an alternative strategy of removing pairs before the first interruption in Q when the core has a small budget. The reviewer checked the parity tests and the possibilities for deleting edges. The next step is to attack the two high-center interruptions or change the first blue move of $U_1$. None of these reductions on its own proves a result for order nineteen.

### Allowing red edges inside the core

[The stronger result](fourfast.md) lets Bob wait until up to $\lfloor m/2\rfloor-\lceil\sqrt m/2\rceil-22$ red edges have been played in his chosen core, provided blue has more edges there. The proof uses a matching opening, an accelerated way of increasing the maximum on the four outside vertices and the potential from the earlier obstruction. A reviewer checked the row count after a departure, the rounding at a positive star, the spare moves and the final potential inequality. The basic limitation is the row bound. Open directions include letting two rows reach two or using a smaller imbalance in the core.

### Two fresh leaves in P13

[Two more star branches](fresh13.md) in P13 lead to certificates 134 and 378. These pass independent replay with and without the Hall shortcut. The paper gives the counts with the shortcut disabled. Using it instead gives 656,101 and 301,842 fixed replies. The reviewer checked the 18 splits, all 16 red choices and the two stored streams. We discarded a second proof for 145, equivalent to 134 by relabeling fresh vertices. The same generator failed to certify 212, 312, 317, 215, 256 and 113. In particular removing two negatives after taking one more spoke does not currently resolve the two [high-center interruptions](high17.md). Try responding before committing to that withdrawal.

### Four arbitrary interruptions at two centers

The [four-interruption theorem](allfour.md) now holds for all orders from four. An initial search among fixed choices of a common fourth payment left problematic sign strings, even with one withdrawal. Leaving the far endpoint of the first payment free to choose later allows two nonnegative spoke signs. Linking games after different payments settles 35 of the 36 remaining cases. For the last case, type 2 with string 221, link two different withdrawals and change which player starts. The full leaf strategy can then use the last exchange to cover the centers.

Two independent cross-checks and a separate adversarial review gave no outstanding objections. The latter reviewer also checked all 35 rows on the full graphs at 16 and 17 leaves and rechecked the two older tables. Run `python3 -B doublefour_ext.py` and `python3 -B fourduo.py`. The next question is how to handle a growing number of fixed red edges. One possibility is to open a spoke pair for each new fixed edge, leaving its payment pending until the signs are known. A later interruption taking one of the proposed payments is a difficulty when the fixed edges need several corrections.

### Five more exclusions in B

[The extended check](extra34.md) now includes B39, B58, B59 and B67. In each, 18 wins for Alice. The symmetry covers B49. The full group of 18 checks reached 3,743,977,055 cumulative visits and 14,410,681,697 blue choices. A reviewer checked the completed verifications, the source used with progress output and the six remaining moves. The other three positions still under study on this route are X, C and D. None of these branches is required in [the order-sixteen proof](win16.md).

### Early stars of arbitrary size with two unrestricted leaves

For [the even-order strategy](coverlate.md), a growing size limit on a star can be removed unless the first interruption comes when only $xt$ remains and a particular negative leaf becomes saturated. Failure there requires a three and otherwise only scores of absolute value one. The independent reviewer confirmed 8,948 nonterminal states, 54,145 stopping transitions, six exceptions at order ten and 2,000 sampled runs. The proof now specifies that the preceding turn is in the game with separated pairs omitted. The remaining board has one missing edge with endpoint scores of minus one and one. We need to exclude an ending with every score of absolute value one in the even clique left over.

### Another round at the high center

In [the two interrupted stars](lowstar.md) answer with another spoke and delay withdrawal until the next round. Two new nine-vertex proofs G2 and G3 and the previous K401 now handle 22 choices at each stage. Four further choices at stage two advance to stage three. Three response types remain at stage two and six at stage three. Both proofs passed the standalone reader. The reviewer also reran both with the direct verifier. The direct full search on eleven is expensive. Try eliminating each remaining type separately by finding new nine-vertex withdrawals.

### Unbounded internal interruptions at two centers

[Deferring the internal payments](doublemany.md) makes possible an arbitrary number of red partner edges and ordinary red moves. A matching in a graph of compatible pairs supplies blue payments. Once two pairs are marked, the strategy uses the condition that a new red move cannot join two already marked pairs. Without it Alice can take a debt before Bob gets to pay it. The one-marked-pair argument does allow such captures of proposed images repeatedly. The reviewed checker reproduced all 3,810 spoke states, 43,578 comparisons for the main case and 1,724 for the extension. Try removing the second restriction first when at most three internal interruptions occur.

### Switching payments and surviving captures

[Switching a whole orbit](lastmany.md) postpones the restriction on red moves between marked pairs until only one spoke is left. The [three-active-pair proof](threelive.md) allows red to take the free images of the blue links even at that stage. If the middle link is captured, complete the last orbit to cancel two pairs and keep a single active pair. The new triangle orientation also works with one prescribed opening. This permits any number of early internal moves and up to two more with just one spoke free, or three internal moves at arbitrary times. Both the timing and the local reply tables passed independent adversarial review. The reviewer rechecked 24 local states, 5,208 payment states and 5,832 leaf comparisons, as well as the 33 immediate comparisons.

Trying to extend a long chain by one more link runs into a difficulty. For four internal edges and an initial link to a fifth pair, the simple rule matching the four free images to a permutation of the four corrections with one red opening no longer suffices. Investigate two plays linked before the last spoke instead of waiting for it.

### Delaying the high-center replies

The existing K401 transcript allows the [three-interruption strategy](pendingstar.md) after the first positive interruption and its [extension to four](fourstar.md). The new readers reproduced 36,507 bytes and 16,856 replies, with 5, 32 and 471 positions at the first three levels. A reviewer checked the timing and replayed the new readers. Key to the fourth move is allowing Bob to change which edge is treated as the latest red. The two special cases each have a separate threshold-four response. Remaining possibilities include a fifth interruption taking an intended payment, and direct search on the complete eleven-vertex positions.

### Four responses still open in B

The [verification](extra34.md) after B78 and B79 gives 18 in both cases. The group of twenty checks now totals 4,064,487,143 visits and 15,634,900,114 blue choices. A reviewer confirmed both completed traversals. B15 and B89 remain under investigation. In C the attempt at 18/14 reached the working storage limit after over 14.6 billion calls, with no conclusion. The 18/17 search continues.

### Comparing before the last spoke

The [two-center comparison](duel.md) keeps a changing list of one or two links before the last spoke, allowing arbitrarily many internal interruptions. It uses at most one red interruption between each two pairs. The [odd single-center comparison](duelodd.md) allows both red moves of one orbit. With single spoke signs the only possible common failure would have one two and zeros on both residual boards, with the last spoke blue at the end of the second play. A first argument tried to exclude this by saying every internal edge must be red on both boards. Two reviewers pointed out that internal edges could already be red in both plays in the earlier canceled groups. The corrected argument applies a final three-move test twice. The blue leaf edge in one test is the red leaf edge in the other, giving incompatible requirements.

Two reviewers rechecked the corrected argument including the exchange with four moves left. The timing checker covered 5,779 and 10,791 states. The separate illustrative test of the two endings in odd order passed. The next step is to remove the orbit condition, which is currently used both to be able to switch a grouped payment and to control the scores when all links have already been played. In even order a single center would leave an extra leaf. The two-center rule has spoke contributions of magnitude two, so the possible equality case there is more difficult.

### Early linked withdrawals on a large clique

A [potential at multiple heights](heatrows.md) gives a bounded number of complete rows needed to force a positive comparison whenever the withdrawn block has positive total score and even fixed size. This leads to an [obstruction to two early withdrawals](twoplans.md), even allowing adaptation inside each exterior game. It rules out applying the two-choice comparison directly at bounded depth with these guarantees. A reviewer examined the ceiling in the potential inequality, the restart after a departure, the count of positive rows by averaging, and the final parity argument. The obstruction does not cover play that depends on the evolving core. Look instead for an adaptive way to link the two plays as the spokes fill.

### Five choices left after D 03/89

[After blue 48](extra34.md), red 18 wins. The symmetry also excludes blue 49 with reply 19. Both groups together now have 6,589,797,708 visits and 24,334,600,852 blue replies. A reviewer checked the completed traversal and totals. There are five blue moves left here. In C the attempt 18/17 hit the 50 million positive entry limit after over 8.7 billion calls. Trying to prove that 89 wins for Alice after 18/19 instead failed at Bob's reply 79, also with the red search threshold moved down to minus three. Neither failure proves the other player wins. The next step is a direct variable-threshold blue search on 89/79.

### Three choices left in B

[After blue 89 in B](extra34.md), red 18 wins. The full twenty-one checks reached 4,324,353,170 visits and 16,613,786,903 blue replies. A reviewer checked the completed traversal and totals. B15, B17 and B19 remain. The direct answer 79 to 89 after C 08 18 19 failed to yield a blue strategy after 2,459,094,287 calls. The red program pruned moves at the very next turn unless they covered a low score or touched a high one. Try removing that restriction here.

### Why unrestricted mirroring fails

[One internal interruption suffices against the fixed initial rule](mirrorlimit.md). Alice keeps one spoke free while taking two links at a common endpoint between pairs. By assigning these blocks and choosing the spoke signs she arranges a unique dominant pair and only then takes its internal edge. Even unrestricted Bob play from then on cannot save the comparison, both for the two-center strategy and for the odd-order single-center variant. A reviewer examined the minimum number of pairs, the singleton case, the response to a blue final spoke and both counts of the example generator. The script reproduced 32,936 and 270 first replies. The next step is to stop mirroring earlier, for instance by securing the internal edge of a uniquely dominant pair as the last links are taken.

### Leaving the mirror rule in time

[Take the internal edge before closing the last orbit](premirror.md). For a unique leading pair Bob takes its internal edge and may need to split the remaining image with the internal edge at its other end. With two leaders he can take one internal edge on his next turn. This defeats all the preceding counterplays even with arbitrary later play. An earlier sufficient test allows links to remain and uses Hall's criterion. Independent review covered the odd-order single center as well as both parities with two centers, and the test reproduced 8,796 cases. Next consider the first internal interruption with several ordinary orbits not yet taken.

### A triangle with three positive scores

[Permuting just the triangle](tripcert.md) cannot give the required linked bound with two alternative payments and a single prescribed sign. Letting two further leaves enter the comparison gives four local certificates, two with the payment protected before the last spoke under the partner-orbit condition. A reviewer checked the obstruction, all four vectors and the assumptions needed for previous moves and protection. A red capture of an unprotected payment or additional occupied crossings at the five leaves still need separate treatment.

### Five additional interruptions in the high-center stars

[Extend the urgent rule through the third interruption](fivestar.md), allowing a different payment when an intended edge is taken on either of the next two interruptions. The K401 and F5 transcripts give 36,507 and 5,746 bytes with 16,856 and 2,464 replies. The checker reproduced 227, 280, 92 and 299 representatives for the four first types. A reviewer checked the timing and independently regenerated the extra transcript. This covers five further interruptions in either positive game on eleven with unrestricted play after the last spoke. It is not yet a full solution of those games. Try using a self-contained reply table in place of selected safe third payments so that a sixth interruption can be absorbed as well.

### Remaining orbits and an earlier obstruction

The [remaining matching rule](mirrormatch.md) is sufficient even with many free orbits when the one being opened is part of the matching. The same note gives counterexamples when that orbit is left out, even with just one further orbit. A reviewer checked the low-score witnesses, the singleton, the exceptional unit magnitude and the extensions of the obstructing configuration. The tests reproduced 129,156 and 432 instances.

The [sparse construction](sparsemirror.md) forces Bob to deviate even with only $O(\sqrt{n\log n})$ mirrored star edges, each to a different partner pair. The next red edge is internal. Later red captures on links while the last spoke remains need not respect the orbit assumption, which explains why this does not contradict the linked-play results. A reviewer checked the estimate with two preliminary blue moves, priority for the spoke and the asymptotic inequality. The test reproduced 8,576 and 30 prefixes. A future general rule needs to handle a growing pair before the internal edge is taken, while its endpoints still have many free neighbors.

### A single red option at three successive positions in C

The [79 defense](line79.md) after C 08 18 19 89 restricts Alice to 39. In the 39/17 branch only 67 remains, and then 67/27 loses to the unique 37. The alternative 39/37 loses to 17. A reviewer compared the 81 prescribed blue replies with the exploratory runs, checked the full remaining red sets, the two red verifications and the effect of OPEN_RED. The production run from the repository passed. It rechecked 6,843,270, 1,013,760 and 50,048 red options with the replies prescribed and 16,061,529 and 1,063,186 blue responses in the other direction. The initial wider search for red after 79 spent time on 17, which already loses to 13. Restricting the first proposal to a known candidate is useful for discovering red subtrees. Next try all 27 replies at 67 and all 29 replies at 39.

For R3 in the eleven-vertex stars, giving both undecided leaves positive signs as a worst case did not produce a certificate through eight open rounds. With zero signs the comparison would suffice by parity, since one actual sign can raise the comparison by only one. Thresholds two, three and four with an additional test for the sum on both fresh leaves were inconclusive with a six-round search. This experiment imposed the same responses regardless of the signs. The next step is to let Bob decide one spoke early.

### Alice wins V

[The 39 table](win39.md) covers all 29 blue choices at 39. In particular 17 loses uniquely to 67 and 15 loses to 59. The five red verification groups sum to 68,162,576 visits and 221,146,461 blue replies. The first reviewer checked all 29 replies, including the last two prescribed initial choices, the legal moves and the equivalent search options. The original search on 15 stopped without a reply. Admitting a provisional low score of minus four and all candidate red moves allowed the proof with 59. The positive result uses the full checking traversal. The remaining question here is whether Bob can change 79 after C 08 18 19 89 or must change an earlier move.

### An opening between two negatives and its limitation

The [pending row strategy](pendingrow.md) uses a blue edge between two clean negatives after Alice's first leaf edge in either R game. If Alice plays twice outside the sixteen links before they fill, Bob can take a full row, guaranteeing a score of at most minus four in the removed pair. A Hall bound applies to the core, reserving four edges when there is danger of a score of five. A reviewer checked the timing and arithmetic, and the script reproduced 186,240 and 161,616 ordinary cases and 1,680 reserved cases at each stage.

The [adversarial check](rowlimit.md) shows that the exact-balance case without a move inside the core cannot simply be left to the end. Alice wins in all nine types if Bob stays on the sixteen links. This holds even with arbitrary adaptive blue choices among them. Searching for immediate commitments worked in six types, a further round resolved 317 and 256, and up to two further rounds gave 378. A reviewer reproduced all nine runs and checked both the unrestricted blue choices inside the block and the later objectives. Next try leaving the links early, or change the very first reply to the leaf edge.

### Four choices left in D after 03/89

[Blue 57 loses to red 37](extra34.md). The completed D038957 verification adds 435,768,505 visits and 1,590,399,002 blue replies. A reviewer checked the reply, cumulative log and total of 25,924,999,854 blue replies across both groups. The remaining blue choices here are 58, 59, 78 and 79.

### An arbitrary star and a disjoint matching

[The six local comparisons](allhub.md) complete the even-order star plus matching strategy. Together with [odd orders](hub.md) and the earlier finite solutions this proves a Bob win for all orders at least four when at most one leaf occurs in two or more interruptions. The later play after the last spoke is unrestricted. In particular no numerical bound, designated hub or excluded interruption is needed. The key change is to leave some matching payments unsettled so that a late payment can be replaced when a triangle forms.

Two independent reviews examined the priority changes, hub identification, the two susceptible images with opposite signs, captures, the last three leaves and the extensions of the local tables. The readers reproduced the six rows and the [four preliminary comparisons](flagmore.md). The scheduling examples reproduced 11,311 states at eight and 8,000 sampled plays. As a next step allow more repeated leaves, first for graphs of maximum degree two.

### One exceptional link for even orders

[The late change of correspondence](duelflag.md) allows arbitrarily many internal interruptions and both links from any one orbit per two pairs at even orders. At most one extra red link needs to be excluded, after at least $2r-3$ earlier ordinary interruptions during the final spoke. This count can be replaced by a local check at the positive end of the pair. A reviewer examined the schedule and the transposition, and the script reproduced 19,600 patterns, 7,252 priority states and 561 score vectors. The odd-order proof using a terminal exchange does not apply when the extremal scores are three and minus one. Next try changing the order of the first blue links or the moment the correspondence changes.

### A single move in the core

[The one-exception test](singleexit.md) covers 313 and 215 when Bob can choose one early blue move in the core but otherwise splits the rows. Alice can predetermine her eight openings. A reviewer checked the sign of the retained link, the lower bounds, the reader and the command. Verification reproduced all 225 and 241 positions and 818,197 and 2,943,498 fixed replies. Two early moves in the core leave many cases beyond this argument. Next investigate using this additional freedom or combining a change of row with a move in the core.

### Disjoint paths and cycles

[The degree-two proof](degreeduel.md) allows arbitrary disconnected triangle-free interruption graphs and more. Each triangle must be a component and no edge may dominate all the leaves. Only groups that actually need payments must pass the orbit test. In the linked strategy the unique obstruction requires exactly half the links in red when Bob takes the last spoke in blue. A degree-sum bound rules it out. The same bound with a strict case analysis prevents running out of moves before the terminal exchange. An independent reviewer checked these implications. The test confirmed the inequalities and grouping condition on 4,588 graphs including 1,858 of maximum degree at most two and 44,280 ordered disjoint edge pairs. A spanning star has a dominating edge and lies outside this test. Next treat forests of stars and investigate balanced dominating edges.

### Forests of stars

[The forest argument](forest.md) handles disjoint stars of arbitrary sizes by preventing the last edge of a possible spanning star, then protecting a single payment at a previously touched leaf. The sole unprotected mark needs three different responses to an ordinary contact. One has the comparison data of a different blue payment. An independent adversarial review examined those three cases and the timing of the earlier prevention. The script reproduced 614, 2,988 and 16,791 local comparisons. The remaining forest case for the degree criterion is a tree with a dominating edge and nontrivial branches at both ends.

### Two moves in the nine-vertex core

[The two-row strategy](tworows.md) handles the direct link attack in every one of the nine types. In 313 with two negative leaves it gives a sharp threshold for the policy otherwise splitting rows, in view of the one-move obstruction. Six types use a different pair for withdrawal. The checker and independent review cover both versions of 313, 796 positions in total, 19,556 third red moves and 1,836 fixed replies. Early red moves in the core that do not pass the two tests are still open under this policy. The next experiment is to test the first active row on its own with a negative blue target already in the core.

### Balanced domination

[Five final moves](balance.md) extend the single-center theorem at odd orders from nine. If every triangle is a component, only a dominating loose pair needs a degree test. At its positive end either half the leaves or one fewer suffices. The equal-degree case includes the complete balanced bipartite graph. Two independent checks of the inference about the last column and of the final reversal found no remaining objection. The local script checks 306 ordered windows, 1,572 exchanges and eight final degree exclusions. Next explore the effect of replacing balance by a restriction only on the last links.

### Fifteen exclusions facing Bob after C 08 18 19 89

[The new table](after89.md) uses thirteen direct replies, the transposition at 67 and the unique win at 79. The checking traversals with additional progress logging verified 186,958,928 visits and 681,534,615 blue replies for the thirteen. The reviewer recompiled the instrumented reader, compared the executable byte for byte, checked the active macros and compared all moves. Sixteen blue moves remain outside the table. The next two in the search order are 27 and 13.

### Forty-two of forty-four in 334

[Keeping a single move on a row](freshrow.md) works in three of the third-stage cases. In 334 the change of withdrawn pair after the center row covers the two remaining moves there. Only 13 and 23 before this row are outside the strategy, and these are equivalent. A reviewer examined the reduction and the code, which verified 811,996 open cache entries and 574,542 fixed replies. The next try is 13 with 15 in reply, delaying the withdrawal if Alice plays 35.

### Removing the last exclusion in the one-orbit rule

[The ten-move proof](tenmoves.md) works at two centers for every order from eight and at one center with two unrestricted leaves in odd orders from nine. Earlier attempts transposed the two links at one column late in a fixed schedule. Alice could have already occupied one of the two links in the other copy. The new argument puts the four links and the last spoke in each copy together, allowing Blue to choose which play to continue. After three red links it leaves a forbidden link as the only alternative to the spoke. If a copy fills just after blue, give the remaining copy an extra fictitious red move and use a spare until completion.

Two independent reconstructions checked the local minimax. A separate review of the hand strategy and of the complete schedule covered both ways for a copy to end, the exterior finish, the move counts and the terminal exchange. The local script reproduced all 16,032 terminal histories. Without a local restriction the calculation does not establish the needed linked inequality. Next weaken the test to three of the four rows and columns, and distinguish between restrictions needed for the grouped payments and those on the final block.

### Two arbitrary repeated leaves in odd orders

[The two-hub proof](twohubs.md) works even if the two repeated leaves are adjacent and may coexist with a disjoint matching. Its last cases replace the partner permutation by one fixing both hubs and exploit the small final score at the positive one. A reviewer examined the reassignment, the transferred debt, captures and the final exchange. The check reproduced 11,565 states on six leaves, 2,853 comparisons, 576 repairs, 96 isolations and 800 sample plays on larger boards. The fixed positive hub in the same approach at even order might have score three. Seek a different argument there or one that also permits paths and trees.

### Allowing one more red pair in the final block

[The three-line rule](threelines.md) lets Alice use both edges of one selected row or column as well. A first priority rule overlooked the different paths of allowed red pairs in the two plays. For example, with labels from the proof, opening I2 and then playing I0, II0, II2, I3, I1 leaves two legal red choices. The corrected strategy changes the reply on exactly two ordered prefixes. An independent reviewer reconstructed the exception and checked the argument in both labelings. The script reproduced 1,602 histories and both exceptional prefixes. Next consider two arbitrary columns whose endpoints already have a red edge between them.

### Four forbidden orders

[The ordered variant](fourarrows.md) requires only four of the twelve ordered pairs of distinct links in the final square to be excluded until the last spoke. A reviewer examined the least-type priority, the two exceptional prefixes and the exchanged order lists. The independent test reproduced 1,476 local histories, 72 early spoke decisions and 44 third-link decisions. Removing all restrictions in this ten-move comparison did not give a sufficient linked inequality.

### Two columns under the triangle condition

[The two-column comparison](twocolumns.md) uses columns joined by an earlier red interruption, even without any relationship under the involution. The first play alone needs the rule on rows, by insisting that fresh blue choices be made in the second play. Every remaining obstruction at the payment stage has a single mark dominating all nonisolated leaves. The reviewer checked the preliminary cases, nonpartner columns and terminal count. The check reproduced 6,496 histories, 368 early spoke decisions and 192 third-link decisions. There is still an obstacle when both red links to each used pair were taken at the same endpoint of the loose pair. With no red edge between untouched columns the ten-move calculation using just the column rule did not suffice. Adding the free edge between columns did not suffice either.

### Case 334 settled

[The flexible withdrawal proof](tree334.md) handles the last two red moves after 34/9A in the third star stage. A direct eleven-vertex search after 23/35 25/26 was still open at 1.4 billion calls. Delaying withdrawal through branching combinations and calculating on eleven only on one line worked. This one line also passed a different search with 1,413,731 calls. An independent reviewer reconstructed all 56 tables and counted 667, 879, 122 and 16 withdrawals retaining zero, one, two and three singles. Verification from this repository passed with 1,684 withdrawals and one direct continuation, 11,616,714 cache entries, 105,908,848 calls and 323,389 fixed replies. The earlier 42-move check still gave the same counts after parameterizing its board size. Next try the other red choices in this stage including 337.

### Four more exclusions after 89

The audited responses in [the C table](after89.md) now include 27 to 37, 28 to 17, 29 to 09 and 13 to 79. The combined verification logs for 17 direct cases give 385,560,028 visits and 1,391,261,914 blue replies. Including 67 and 79 gives 19 of 31. Twelve choices remain to test, including 45 and 14.

### Ordered links of arbitrary shape

[The partition test](linkorders.md) uses arbitrary link sets, allowing the two copies to have different forbidden orders. Even one type forced to one side is enough. An independent reviewer checked the last duplicate and the proof with three types. The script reproduced 20,257 and 1,648,513 terminal histories on three and four types, 4,339 on a pentagon and 30,528 for the extra three-type condition.

Applying the comparison on all the spokes of the opening edge at once runs into [an obstruction](columnlimit.md). Thinking of a column split as a signed unit vector in three coordinates suggested keeping the product of those coordinates nonpositive and their absolute values small in the balanced case. The stronger color-count obstruction permits every distribution on the second board. A reviewer examined the auxiliary strategy, opposite exterior assignments and counts, and the script checked 5,141 choices. It remains to examine how much freedom over turn order such an obstruction needs.

Blue 45 also loses to 17 in [the C table](after89.md). Across eighteen direct checks this gives 396,147,220 verification visits and 1,432,660,277 blue choices, reviewed including the additional row. Eleven choices remain after the two earlier arguments for 67 and 79.

### Matchings in the two local copies

[The matching obstruction](linkmatching.md) is sharp for identical symmetric conflicts when the last promised spoke misses the marked pair. Pairing conflicts across their own copies and then the leftover moves also works when the two matchings differ. The reviewer checked the red strategy and the application of the three-type rule. A local failure leaves room for using actual turn order or for controlling one of the extrema of each play.

### X after 18 and two more red wins in C

The independent verification traversal [after X18](extra34.md) completed in 18,735 CPU seconds including search, with 29,265,562,244 blue choices. This fourth exclusion needs a separate proof because interchanging 1 and 2 does not preserve the position. We do not yet know whether 28 is forced. The [C table](after89.md) also excludes 46 via 36 and 47 via 17. A reviewer compared the instrumented sources and checked the commands, replies and verification counts. These two groups now give 427,821,375 visits and 1,553,521,530 blue choices in C. Nine replies in C remain after accounting for the two separate arguments.

### The third positive and a fresh leaf

[The 337 path](path337.md) settles a second class of the nine in the two star stages. The path ends by changing the two withdrawn vertices and bounding each by an existing maximum of four. This avoids requiring a nonpositive sum for that pair. An independent reviewer checked the reduction, coverage and recursion. We reproduced the 224 exits and 81 endings, 9,927,932 calls and 1,480,575 fixed replies. The next test is 317, which can reach the same path after permuting the three positives.

### Turn order in the obstruction

[The transfer and star construction](columnorder.md) answers the scheduling question for the two-copy column obstruction. The first solution used alternating cycles at fifty or more leaves. Taking transfers from two candidate centers instead gives a direct argument from six leaves and allows every spare. The review checked the two kinds of final move, the boundary at six and the counts. The script reproduced 8,100 schedules. The obstruction still assumes the requirement of splitting every column and the prescribed cross-board replies.

### Allowing the exterior comparison to depend on the play

The initial minimax experiments on the three positions in the density proof failed to give a uniform comparison even at small odd sizes. [The direct obstructions and the 130 reduced positions](variable.md) now cover every odd size from seven and every early choice leaving a single blue and no red in the core. The reviewer checked the opening matching, projection, parity and search. We reproduced counts 5, 30, 25, 58 and 12 on odd boards of sizes one through nine. This rules out the exterior-only target tested here. A more promising direction is to use the extra information about which core vertices have a negative row when the core strategy is chosen, or to change which edge of the core is being simulated.

### Uniqueness after X18

[The missing converse in X](extra34.md) passed both readers and independent review. An initial stream excluded all but 28, 38 and 48. A deeper search closed 38 and its image 48. The new combined stream in five.txt checks every first red choice except 28. It has 7,791,387 bytes after decompression, 1,705 open and 447,175 fixed entries. An independent reviewer enumerated the 33 replies directly in addition to the checks in branches.py. The two readers agree on 2,069 replies before commitment and 7,787,613 fixed replies. The next question in X is whether Bob can succeed by staying away from the links to 6 and 8.

### Uniform comparison even with no row bounds

[Two possible strict core victories](universal3.md) suffice to refute the entire uniform comparison in the remaining residue. The five-row minimax on 159,426 positions forces the outside scores to be at least minus one, including when a row is all red. The reviewer checked the profile constructions at the smallest size as well as the relabeling to prescribe the first blue. This argument makes no assertion about the strategy that produces a particular core victory. Next try allowing a first blue edge that is only simulated, restoring its degree contributions at the two affected rows.

### Down to three replies in the C table

The [six further exclusions](after89.md) are 48 and 49 against 39, 57, 58 and 59 against 15, and 14 against 79. Both logs through those moves passed independent scrutiny. Together the 26 direct traversals give 688,447,817 visits and 2,477,587,931 blue choices. This leaves 15, 17 and 78 after using the previous two arguments as well.

### Conditional transfer in the missing residue

[The change of pairing](lightcore.md) uses the profile of the completed core. The first attempt kept every extra row of a light core within one. This missed the possibility of removing two unneeded rows with opposite scores three and minus three. Keeping the exceptional row instead gave all seven symmetry cases on three rows. Changing the response to 02 then removed case I. Every ordinary row can now be used once in the specified early splits. We can retain at most three ordinary rows, covering all such interleavings. The new reader proves the 120 cases at shifts from minus seven to seven. A reviewer also ran a separate minimax with shifts through ten and both locations of the exceptional row among equal rows, checking 210 cases and 561,231 states. For arbitrary shifts of absolute value at least eight, a pair with at most five incidences still free already provides the necessary minimum. The remaining difficulty includes an early second contact with the row where the light core will attain its minimum.

### A virtual first edge

An extra blue crossing can replace the onset of the core strategy, leaving its simulated first move free in reality. Taking that edge in red charges both its rows two. Designating it at commitment does not always achieve the ordinary row and comparison objectives, by [the marked-row obstruction](virtual3.md). An independent reviewer checked the projection and classifications. The run here reproduced all 161 reduced classes including 107 in the last group. This leaves open waiting to name a virtual edge and changing the row objective after seeing the core.

### Changing the final response after 317

[The 317 reduction](path317.md) reuses the 337 path with a rotation of the three positives and a second path after 24. Along that path 1A needs two different replies depending on previous splits. Review and independent rerun covered all 44 moves at the root, of which 31 are solved, six can be answered without changing the table, and seven remain. The run checked 272 ordinary exits and 367 final calculations with 8,886,317 calls and 5,622,066 fixed replies. Try 13, 14 and 1A from the initial position, or change the initial reply 9A before splitting.

### Two uses of an ordinary row and two more D exclusions

[The extension with full rows](usedrows.md) includes the case where the light core minimum is in an already completed row. It requires a comparison of the two kinds of open rows and an open negative row when there is a completed row. The independent reviewer confirmed the grouping and all 238 games. We reproduced the fourteen sums of visited positions. Next try allowing arbitrary open rows with a fixed number of fresh rows in reserve.

In [the D table](extra34.md), 58 loses to 57, so 59 does too. The reviewed traversal adds 927,762,556 visits and 3,146,977,016 blue replies. Totals for the two D runs are 7,953,328,769 visits and 29,071,976,870 blue replies. Only 78 and 79 remain and they are equivalent.

### One excess positive sign

A possible failure of the three-vertex transfer leaves a signed clique for which one also wants to force a minimum at most minus three. [The two smaller games](dualsign.md) give necessary conditions in the case of one excess positive sign. At order seven the cyclic orientation on five vertices suffices by hand. The reviewer checked the endpoint argument and its restriction on extra edges. This auxiliary result excludes neither a failure at larger orders nor the case with three excess positive signs.

### The only remaining reply after 89 in C

The [C table](after89.md) now includes the verified replies 07 to 78 and 36 to 15. The first verification group has finished. The two groups together reached 806,525,829 visits and 2,894,821,360 blue replies. Including the two earlier arguments for 67 and 79 leaves only 17, with 30 of 31 replies excluded. This would concern the position after 19 even if completed.

### Down to the last ordinary spoke after the two adjacent second moves

[The new strategy in II](lastv.md) answers a crossing at a fresh or negative row by immediately taking an ordinary spoke. If the core fills first, the small ending can be checked even after raising every core score to zero. This removes any issue with the location of the minimum. The independent reviewer confirmed the strategy and all eight totals for 152 checks. The first open case is a red last ordinary spoke while the core has free edges. There are then many negative rows to attack but a player who exhausts the exterior first may be able to balance the two other exterior scores.

### Continuing 317 through 13

[The 13/14 calculation](chain317.md) forces 15/16, 46/23 and 1A/17 up to specified relabelings and splits, then leaves three rows at the last fork. The independent review and additional run here checked 396 ordinary exits, 405 final calculations, 4,181,555 calls and 223,789 fixed replies. Compare the outstanding positions with those from 14 and 1A in the preceding table.

### Combining the second-move types

[The transfer for arbitrary early choices up to a linear bound](earlygap.md) combines the new [case III strategy](thirdcore.md) with [earlier splits in II](lastvx.md). A red move at an ordinary spoke in III is met by the blue special spoke. Taking the special spoke in red instead can lead to II, where the revised reader handles a single pending spoke. Two fresh ordinary rows suffice for this change. The independent reviewers checked the reductions, the 152 additional positions and all 72 comparisons in III including six failures with an already full exceptional row. Both alternatives left over by this strategy require more than half of the ordinary rows rounded down in early ordinary red moves. Try to exploit the unfinished core when the last ordinary spoke is taken in II.

### After the last ordinary spoke

[An exact exterior criterion](lastfight.md) narrows the exceptional attack in II to at most three completed positive rows, and often fewer. The necessity proof pairs negative rows with positive rows and also handles an extra blue move spent inside the core. The test reproduced 238 positions and 38 failures of the criterion, with and without a single pass, over 260,921 states. The independent reviewer found no remaining objections. One direction is to allow a row to exceed one while using information about the eventual core extremes.

### Transfer from 14 in 317

[Replacing the next reply after 14](second317.md) reduces all its remaining cases to the continuation already identified after 13. The independent review and a further production run checked the 277 ordinary exits and 108 last calculations, with 4,456,438 calls and 458,777 fixed replies. Reconsider the earlier answer to 46.

### Changing the earlier answer to 46

[The 46/27 line](endchain.md) closes 13 and 14 in 317. The reviewer and another run of the published code checked 368 ordinary exits, 243 final calculations and 81 transpositions with 585 more withdrawals and 1,494 direct continuations. The open line now begins 19/9A 1A. Test a new pair or an unrestricted eleven-vertex defense there, allowing the preceding splits.

### Selective protection in II

[Allowing triple red contributions on selected rows](criticalrows.md) gives an exact exterior test with at least one such permission. It proves the transfer in this continuation when at most $(m-3)/3$ core edges remain. The six-edge example rules out classifying all remaining cores by which of the two kinds of strict wins can be forced as first player. The independent reviewer found no remaining objections. A new run reproduced the 295 exterior comparisons, 2,040 checks of equality and the two lists of the example. Next exploit both colors in possible light outcomes to improve the bound on active vertices.

### A bound from playing first with a prescribed edge

[The active-vertex argument](criticaltime.md) improves the bound in II to $(m-3)/2+T$ free core edges. The simulated coloring is exact on this even board, so avoiding a heavy win does not need to be monotone. The independent reviewer also found the active-vertex count and the obstruction at equality. Test which residual graphs can pass both strategy conditions.

### End of case 317

[The 1A/14 strategy](leaf317.md) now covers the remaining continuation of 317. A second agent and the production run agreed on all 954 table entries, 120 internal exits and 30 further withdrawals. Of the 932 ordinary withdrawals in the table, 914 grant one interior edge. The checks use 32,453,498 calls and 255,141 fixed replies. This resolves the third of the nine types from the 11-vertex game. Next try 314 and 313.

### The last blue move after 18/19 89 in C

The [complete 31-move proof](after89.md) uses 17 followed by red 79 for the final entry. In the checking traversal this added 117,718,346 visits and 416,726,650 blue moves. The two batches together reached 924,244,175 visits and 3,311,548,010 blue moves. The independent reviewer confirmed the correspondence with the published reader, both transfers, the 31 replies and the 28 direct tests a round earlier. The earlier failed blue search on 18/89 now has a red refutation by 13. After C 08 18 try the four remaining replies touching 1. The proof for the complete board on sixteen already avoids C.

### The only simultaneous outcomes through twelve edges

[The residual classification](twoactive.md) shows that a strict win as second player and failure to force a heavy win as first player occur together only on the indicated complete bipartite graphs for two through twelve free edges. This is a finite exhaustive argument. The two-center strategy itself works at every size. A separate agent audited the labeling, capacity encoding, both turn orders and the dummy isolate, and reproduced all six rows. At twelve edges 132,381 graphs with repetitions gave 611,576 capacity vectors passing both color tests, 2,178 second-player strict wins among them and two exceptions before quotienting by center exchange. Check fourteen and try to generalize via all possible locations of the negative entry in a light outcome.

### Two possible sites for the negative score

[An exchange argument](twodefect.md) now gives the same classification for arbitrary free graphs if at most two vertices can receive the unique negative score of a light outcome. This uses all colorings of the indicated sizes. Two reviewers checked the component argument and both interleavings. A fixed negative isolate is impossible by swapping the last pair of moves. At two sites their component must be complete bipartite, and any nontrivial remainder would give a heavy strategy. Investigate three or more sites.

### Cases 313 and 314

[Answering 13 and 14 by 9A](triangle314.md) reduces these two cases to four prefixes, up to permutations and a possible split on row 0. The independent audit and a new run reproduced 179 ordinary exits, three extra exits, 31 stronger withdrawals, 81 fixed tests and 345,058 fixed replies. Start with the two possibilities 15 and 25 after 14.

### The exchange graph

[Alternating trails](defectcover.md) connect every pair of possible negative sites by exchanges. These sites meet every edge of their component, which is bipartite exactly when the sites are independent. This holds without a size restriction. The reviewer found no remaining objections. Look for an occupation strategy on either the independent part or a component containing a direct edge between sites.

### Changing the protected set during play

[Allowing a single positive row to reach three](adaptivecrit.md) gives two further tests. In a tight heavy outcome a row matters if it is maximal or the unique minimum. One can count these across outcomes of a single strategy, or count rows that cannot be avoided across all strict continuations at each prefix of one path. The second test permits a different continuation after an interruption in an unprotected row. The independent reviewer found no remaining objections. Look for an intrinsic bound on the number of these unavoidable rows.

### A sufficient Hall condition for classification

[The assignment proof](hallactive.md) gives the classification whenever the incoming demands $2(W_i-1)$ can be met by disjoint sets of edges. If Alice can eliminate the possibility of a heavy win with at least four moves left, the remaining free edges would need to use more vertices than their residual demands permit. The two boundary counts require additional arguments about orientations and tight sets. The reviewer found no remaining objections. For the other graphs consider minimal violations of Hall and the effect of two red choices within them.

### Three possible sites

[The component with three sites](threecover.md) has those three vertices on one side of a bipartition. Any internal edge would require either a path of two edges or a triangle in the site set. Exchange of the defect excludes the path. Separate play on the rest excludes an isolated triangle. The proof passed independent review. Examine degree-three vertices on the opposite side.

### First of the four prefixes

[The 14/9A 15/16 line](fork314.md) in 314 is closed. The independent review and another run checked 338 ordinary withdrawals and 57 strong ones, with 6,484,270 calls and 603,757 fixed replies. The remaining choices are 14 plus 25, 13 plus 14 and 13 plus 23.

### Red 25 and red 13 after 14

[The 25 branch](pair314.md) after 14 is settled. [The 13 and 14 branch](narrow314.md) narrows to a single history ending in 36 with no preceding splits. Both move orders use the same state after the second red choice. The review and production runs checked 405 and 633 ordinary withdrawals and twelve and nine strong ones respectively. Try withdrawing a different pair after 36.

### End of 314

[Red 36 loses](final314.md), completing the fourth of the nine types in the auxiliary game. The independent audit and another run checked 446 ordinary and twelve strong withdrawals with 571,511 calls and 1,499 fixed replies. The only other prefix in the four-prefix reduction is 13/9A 23 in 313, with an optional split of row 0. Test 45 there.

### One missing assignment

[Deficiency one is impossible when all initial scores are at least minus one](onefailure.md). Start with an edge inside the smallest deficient set. This eliminates the deficiency and leaves every tight set disjoint from both ends. If a second saving is needed, the tight sets threatened by the blue response have a common tight intersection meeting that response. The independent reviewer checked this argument and the exceptional four-vertex shape. Next consider two missing assignments, or vertices with initial score minus two. The [regular-graph degree game](https://arxiv.org/abs/2608.11007) has separate degree targets for the players. Its minimum-degree guarantee alone does not give the comparison required here.

### Shortening the residual graph

[Contraction of two neighbors](contraction.md) uses both second-player strategies on the graph after omitting pairs. A smallest exception cannot have two neighbors of the same vertex both with all possible scores between minus two and two. There is also at most one edge with both ends of this type. The independent reviewer checked the projection and the return from a smaller two-center graph. Examine configurations with no contractible vertices.

### A bipartite component with degree two on the opposite side

[Project onto the odd columns](subdivision.md) and then onto any remaining components. The latter cannot contain an edge. At the possible negative vertices all initial scores are at least minus two, giving Hall's condition. This settles the classification under these assumptions. The reviewer found no remaining objections. With three possible sites, at least one degree-three vertex opposite them would now be necessary.

### Iterated projections

[Delete the vertices that can no longer affect the heavy comparison](projective.md) and split equivalent moves in pairs. Positive deficiencies persist. Two independent reviews and the further production run confirmed the five lines of the table. At five vertices 236 boards produce 8,579 score arrays. The successive tests retain 4,769, 1,102, 51 and zero. The test applies regardless of the initial number of free edges. Investigate how the reduced game changes when the threshold for the minimum is lowered.

### End of 313

[The red triangle](final313.md) is covered by 23/45 and, if needed, 14/56. The reviewer and another run reproduced 333 ordinary withdrawals, ten additional ones and one with the stronger requirement, 9,317,614 calls and 24,902 fixed replies. This resolves five of the nine types. At the third stage only the two fresh leaves joined to each other remain. Try taking a spoke there and keeping the other as a single edge.

### Varying the comparison across components

[The residual free graph is connected](connected.md) on its active vertices. Choosing the largest threshold Alice can attain simultaneously with a nonnegative comparison lets either player combine first and second roles across a putative separation. [A version on retained vertices](projectconnected.md) uses exact preservation and excludes every separation with at least four moves. The [path and cycle case](projectpaths.md) verifies Hall's inequality with no bound on length. Independent reviews checked the spare moves for both parities and the two-move exception.

[Three possible defects](ternaryrows.md) are impossible. The repeated test gave 24 triples and one survivor, which fails on keeping one, two or three row pairs according to the original multiplicity. For [four defects](fourinner.md) the four possible lists with an internal edge all lead to contradictions. Both readers reproduced the reviewed tables. The next case has four centers and rows of degrees two through four, with at least one of degree above two.

### Two additional checks after 34

[The adaptive red verifier](extra34.md) passed B15 with 58 and X03 with 18. The independent review checked the two sets of 33 legal next blue moves, the cumulative counts and the relabelings. The new traversals alone checked 14,388,836,893 and 6,249,242,139 blue moves, respectively. Test B17, B19 and the remaining sixteen representatives in X. These tests are independent of the proof for order sixteen.

### The third stage is complete

[The final interruption 378](cross378.md) is answered by 78. A direct search on all eleven vertices stalled after 26 billion fixed calls in the initial high-center search. A short sequence of threshold commitments leaves the branch 47/58 68. Playing 89 and changing the pair withdrawn according to the next red moves works. The reviewer and another run checked 434 initial commitments, 1,080 later ones and 113 reductions to nine vertices. This finishes the third stage and the positive interruption with three positive leaves. At the second stage try 56 against an edge joining two fresh leaves, or a fresh blue spoke on a move from a positive leaf.

### Projecting rows of score zero

[Four possible defects](neutralfour.md) require both a positive and a negative row in the other part. An edge at a certain center and the reply there can be taken in either order while preserving both second-player strategies. Iterating exhausts this center. The adverse review and a new run both cleared the ten configurations, including the 131 reduced positions after a putative reply elsewhere. Next consider rows of opposite signs with all four neighbors.

### Two restrictions on the opposite part

[Up to four rows of degree three](fewtriples.md) are allowed with no bound on the number of degree-two rows or centers in a bipartite residual game. For four triples the new run gave 42,096 boards, 298 reaching minimax, 24 strict strategies and zero survivors. [Four possible defects with even row degrees](evenfour.md) would require at least eighteen rows of each nonzero sign. The independent reviews checked both claims and the computations were repeated. Study how to handle arbitrarily many rows sharing three or four neighbors.

### The fresh pair at the second stage

[Case 256](leaves256.md) reduces to 9A/56 57/36 46/35 38, including a transposition from 35/46. The separate review checked all 46 choices after 9A/56 and the two withdrawals. The new reader can use all eleven vertices until changing to a target. It reproduced 544 immediate commitments, 791 later ones and eight adaptive starts. A priority search focused on the three negative vertices did not close the final 38. Test a reply on 4 or change the earlier 46/35.

### Two tables after a move from a positive leaf

[Cases 213 and 215](early213.md) can both start by taking 56. This permits three transfers to direct lines in the 256 table. Independent review and new runs checked 404 and 536 direct commitments and 36 outstanding moves in each table before further symmetry. Test another blue move at the negative leaf under attack.

An alternative at the preceding star would join two positive leaves in blue and immediately withdraw them. It is unsafe to rely on such splits. In the resulting nine-vertex games a search found red openings forcing center score at least four and a floor of minus two. Check whether interleaving those links with play in the nine allows a different strategy.

### Where to change play in 38 and 215

In [the position after 38](pressure38.md) there are three nonadjacent low vertices. If Bob postpones all moves on the other eight vertices until the lows are exhausted, Alice wins by controlling the resulting eight scores. The new run and independent review reproduced 240 vectors with 218 certified. On the other hand [case 215](next215.md) reduces to seven prefixes and the link to 213. The reader reproduced 1,917 commitments and 1,641,500 fixed replies. Several of these seven lines lead to the same three low vertices as 38. Try entering the eight earlier.

### An obstruction before the interruption

[An immediate pair withdrawal](cut.md) with nonpositive pair sum and nonpositive crossings at other leaves is impossible in all six signed stars $U_0$ through $U_5$. A separate review checked the interleavings, forced moves and the transfer to nine vertices. The reader reproduced 30 tests and 13,892,192 responses. This covers the earlier attempt to withdraw the positives as well as alternative first blue moves and pair choices. Later withdrawals and less restrictive limits remain possible.

### Four possible sites with all degrees even on the opposite side

[The remaining even cases](evendone.md) are impossible. A run at the lowest column forces Bob to reply there after at most two initial blocks. The combined column test and a last selection of triples contradict strictness. Independent review and reruns checked 1,036 deviations, 30 finishes, eight triple games and 96 plus 12 block tests, the latter two batches using 26,022,679 evaluated states. Try splitting rows of degree three with the same support and opposite scores.

### Alice wins after 03 in D

[The last verification](extra34.md) gave red 37 against blue 78 after 03/89, checking 882,469,637 visits and 3,123,193,987 more blue choices. Independent review reconstructed the 33 free edges, checked the logs and applied the swap of 8 and 9 for 79. This completes the 29 moves avoiding 6, supplementing [the four spokes](d89.md). Hence 89 wins after 03 regardless of Bob's later choices. This leaves eight representatives in D before 03. Start with 04.

### One early round and opposite triples

[The restriction after 38](once38.md) still gives a red win with one early blue move on the eight at any time. Independent review and reruns checked 240 profiles, 233 successful, 338 ordered pairs at the root and 2,803,221 low states. Allow more early entries or change the preceding blue sequence.

[Matching triples by support](matchedfour.md) extends the four-site argument. The independent review checked the two different objectives required when deleting opposite rows and restoring them. Under this matching all degree-four rows must be neutral. Study the case with matched triples but no degree-four rows.

### Two further exclusions in X

[The answer 18](extra34.md) works after 07 and 09. The new checking traversal covered 504,983,079 visits and 2,270,675,004 blue choices. A separate review checked the log and the two independent swaps. Next test 23.

### Matched triples without neutral rows of degree four

[The five remaining center vectors](matched3.md) all fail if the degrees on the opposite side are two and three and the triples of each support balance in sign. The independent reviewer found a count of the second blue move that needed correcting. After correction both runs gave 14, 40 and 72 tests, 2,178 states of the three-column games and 1,826,527 states of the four other tests. Next combine the surviving rows with neutral degree-four rows.

### Changing the first two blue replies in 213

[After 13/9A 14/15](twored213.md), the remaining moves are 16, 19, 1A and 25, with 19 and 1A equivalent. The independent review and a new run reproduced 501 ordinary exits and 18 direct tests, with 942,221 entries and 411,297 fixed replies. This is separate from the 13/56 proof. Next try the branch 25.

### Using 24 to obtain a minimum of minus four on nineteen

[The new move after 89 and 78](holes19.md) uses the existing five-hole theorem on ten together with additional checks on nine and ten. This covers 89 unconditionally. The independent review corrected the labeled list after 78 on the fourteen. Both 08 and 67 make a triangle with a pendant edge, while 68 makes a four-cycle. The separate enumeration checks the four orientations of the two exceptional splits and 8,748 cases of the star rule. Seven fixed games required 167,852,877 verified red choices. The remaining shapes could produce a diamond after a further red move. Taking its missing diagonal and splitting at each high corner with the same four pairs did not suffice for an immediate withdrawal to the fixed-degree test. Try changing the response before the second red attack in a pair.

### Two early rounds and the 19 reply in 213

[The joint test after 38](early38.md) covers any two early blue moves among the eight or any number all meeting vertex 4. A single strategy for Alice handles both restrictions. Independent review and reruns checked the eleven representative positions, with 1,285,052 entries covering every opening, 166,975 final recursion states and 548,734 fixed replies. The extended blue search on 38 after 34, 13, 67, 78, 47 and 14 made over four billion calls in total without a proof. This does not decide the unrestricted position.

[The 13/9A line](twored213.md) now covers 19 and 1A after 14/15. Review and rerun gave 609 exits and 18 direct tests, with 1,077,394 entries and 421,803 fixed replies. The remaining moves here are 16 and 25.

### Unmatched triples are necessary at four sites

[The mixed case](matchedmix.md) rules out opposite signs in equal numbers on every triple, even allowing neutral degree-four rows. Once a row cannot finish at zero, only the extremes of magnitude four can matter for rows. The independent review and reruns checked the 69 smaller boards, with 1,336 distinct projected tests and 3,243,325 C++ cache misses. Next consider two opposite rows on different triples in addition to matched ones.

### Closing 78 on nineteen with two pending edges

[Two links](diamond19.md) suffice for the diamond. Keep 36 and 37 after the 24 withdrawal. If one goes blue before the diamond there is already a reduced corner. If Alice completes all six corner edges, Bob can use both links in different ways to reach the earlier ten-vertex test. This also handles a game on fourteen with three holes and gives a bound of four outside nonpositive pairs on fifteen with up to four initial reds, or five of maximum degree two to four, or six of maximum degree four.

Two independent reviews checked the strategy and the fifteen-vertex consequence. We clarified the exchange of 1 and 2 in the 04/05 case. Reruns checked the 66 prefixes and 21,824 histories on the four shapes, 4,374 further star states and a new ten-vertex test with 84,499,817 verified red choices. This closes both 78 and 89 in this branch of order nineteen. The next application to test is 46/12 67, using 24 before withdrawal with a score sum of minus six.

### Completing the 14 reply branch in 213

[The 25 branch](fork213.md) gave 741 ordinary and 1,052 flexible exits, 189 direct tests, 447,338 entries and 120,909 fixed replies. [The 16 branch](second213.md) gave 438 ordinary and 529 flexible exits, 36 direct tests, 42,174 entries and 74,870 fixed replies. Two red 18 positions remained.

For [late 18](late213.md) and [immediate 18](end213.md), the extra withdrawal uses the lower bound of minus ten at every vertex of the eleven. Independent review and new runs checked 199 and 494 ordinary exits respectively, seven stronger withdrawals in each case, 17,424 and 1,832,097 entries and 13,569 and 284,514 fixed replies. This completes 13/9A 14/15 including prior splits. Next test 17 as the second red in this line.

### Further restrictions on four possible sites

[One unmatched triple of each sign](oneunmatched.md) is impossible if all full rows are neutral. Independent review and reruns checked the reductions from 230 to 44 and from 60 to 34, with 8,009 tests and 39,050,077 cache misses. [The bound on positive full rows](fourbound.md) applies even with arbitrary triples. If positives are at least as numerous as negatives among the full rows, there can be at most two positives. Reruns after review gave 66 additional checks, 160 projected games and 2,455,952 misses. Next address the asymmetric case with more negative full rows.

### A reduction anywhere on ten

[One reduction](reduced10.md) suffices with five holes of maximum degree at most three. For a corner of the diamond split a diagonal with a spoke. For an outside vertex the direct test and a repeat on the new driver gave 210,005,385 verified red choices and 9,327,347 misses. The independent reviewer checked all corner maps, input slacks, board representation and dependencies. Next try to preserve such a reduction by delaying some spoke splits in the 67 branch.

### Positive full rows force at least eight unmatched triples

[The new projection](tripledeficit.md) discards a positive full row and a negative triple together. If positive full rows are at least as numerous as negative ones and some are positive, this excludes two, four and six unmatched triples. The independent review and a repeat checked the six groups and gave 1,384 projected tests and 10,902,965 misses. Next try to leave additional negative full rows in the test.

### Six red edges on fifteen

[The three-center proof](three15.md) handles up to six initial red edges of maximum degree at most four on fifteen, giving a bound of four outside disjoint pairs of nonpositive sum. For seven red edges of maximum degree two with Bob next, the three games partition 29 shapes into 17, 10 and 2, using 74,004, 108,744 and 966,518 states respectively. Two reviewers checked the arguments. New runs reproduced these counts and the eleven-vertex test with 379,351,872 verified red choices and 16,696,170 misses.

Consequently on seventeen with at most five initial red edges of maximum degree at most three we can take two untouched vertices after the next red move and apply the result. For 46/12 67/24 this works immediately if one of the other three links is answered with 26. The harder case has an additional red edge inside the seventeen. Next test three centers after one more fresh withdrawal, using the reduction at vertex 1.

### Completing the 46 branch on nineteen

[The answer 24](answer67.md) closes 46/12 67, including all 135 remaining moves after the double crossings. The first attempt to remove three centers immediately failed on the board with four links. Playing 25 in response to 26 permits a different withdrawal of 15, with one extra edge chosen according to the first red move. Eight tests cover this case in 205 states. On every other first move take 26. An early link then restores an occupied edge in a simulation. Delaying the link instead permits a choice of three centers after eight reds.

Two independent reviews checked the response order, virtual edge and reductions. A second enumerator counted 1,503,320 labeled continuations with three clique moves in the main case, against 16,413 histories in the reader with interchangeable unused labels. The five successful tests on the separate board were also checked independently in C++. The script reproduced 108,705, 1,410,528, 3,177,447, 270,083 and 55,209 states. Next combine the opening reductions on nineteen and isolate the remaining eleven-vertex game.

### Starting 13/9A 17/14 and 17/9A 13/14 together

[The transfer with an earlier split](spoke213.md) and [the continuation after 17](fresh17.md) leave 24, 27, 28, 47, 48 and 78. Independent review and reruns checked the exits and transfers. The first run gave 719 exits and eight direct checks, 651,423 entries and 341,319 fixed replies. The second gave 253 exits, 1,339,632 entries and 500,595 fixed replies. Next check red 24 against the strategy for the third stage.

### Allowing two more negative full rows

[The weaker test](fourbound.md) works even if the negative count exceeds the positive count by one or two. Augmenting to two more negatives throughout preserves the same surviving center vectors. The wider version passed independent review and gave 160 projected games and 22,006,080 misses on a repeat. The stronger lower bound of eight unmatched triples still uses the original comparison.

### Combining the strategy on nineteen

[The composition](reduce19.md) reduces order nineteen to **three positions on eleven** with Bob next. From the second star stage the exceptional orbits are 13, 17 and 9A with sizes 8, 8 and 6. The four spoke openings transfer to the completed third stage. This is a sufficient condition for the chosen strategy. No conclusion about a loss follows from a failure in one of these positions.

The independent reviewer checked the dependencies, turns, pending sums, return of the two extra fresh vertices and every table count. All five scripts passed on a new run. The nine stage totals were 167, 133, 165, 163, 161, 159, 157, 157 and 157. The 46/12 alternative has 149 exits and twelve instances of 67. The final 07/05 branch has 91 direct exits and 11 and 55 instances of 78 and 89. Next look for a different reply to 9A or 57 before the failure of the restricted policies at 38.

### Three more continuations after 13/9A 17/14

[The 24 answer](pair17.md) and the replies to [27](late27.md) and [47](late47.md) cover three of the six remaining moves with either orientation of earlier link splits. Independent reviews and reruns checked the direct withdrawals and the transfers. The counts of ordinary and stronger exits were 1,558 and 88, 309 and 15, and 455 and 44. There were 1,332,839, 657,165 and 727,154 open entries, with 279,982, 81,456 and 220,694 fixed replies. Next address the common continuations of 28, 48 and 78.

In the 9A branch a separate screen tried ten inequivalent blue replies, including 09 and 07, and a direct withdrawal after the next red. The bounded search did not cover all responses with any single initial move. Its failures give no negative conclusion. The split between the opening on a fresh endpoint and the opening on an endpoint of 9A matters when the following move is a spoke.

### Allowing light outcomes when starting in the core

[The first-player test](startcore.md) permits Bob to start in the unfinished core even if he cannot force a heavy outcome. The exterior strategy allows at most one doubly red positive row, except for two when the special pair is free and the initial shift and completed count vanish. The proof passed independent review. An arithmetic check through 100 negative rows verifies 199,871 combinations, including 49 needing four blue incidences. This is a sufficient condition and does not settle all core positions. Next try to extend the Hall classification to larger deficits.

### Four possible defects

[The last case with two unmatched triples](positivepair.md) also fails. The new proof handles a surplus negative full row and both unmatched triples positive. The adversarial review and a separate run of the final enumerator confirmed the 15 delayed tests, 15,071 distinct minimax queries and 248,232,178 cache misses. At least four unmatched triples are therefore necessary. The next cases include more than one surplus negative row.

### Converging paths at stage two

The responses [involving 8](among17.md) and [the last two paths](last17.md) settle 13/9A 17/14 with or without prior splits of rows 0 and 1. This covers the reverse order of the two red moves under the same conditions. The [triangle at the second stage](red23.md) also closes with optional prior splits on 0, 1 and 2. Adversarial review covered the transfers, and separate builds and reruns passed. There were 846, 388 and 819 ordinary exits respectively, with 27 and 8 strong exits in the first two readers and 36 direct tests in the third. Continue with the remaining moves after the 9A response and the late 38 in the other branch.

### One missing assignment with the opponent moving first

[The local incidence lemma](almosthall.md) meets all positive demands with a saving of one red move even if Bob moves first, when the maximum Hall deficiency is one and at most one vertex has zero slack, all others positive. Two proper tight sets separated by Bob's edge may leave no common internal reply. Splitting at the bridge and recursing on the side without a zero resolves that difficulty. The proof passed adversarial review. The separate minimax reader passed all 85 admissible boards on up to four vertices with at most one single at each vertex, in both starting orders. Next use an internal red opening followed by the lemma to treat deficiency two.

### Playing 49 in the remaining fresh-leaf case

The [reply 49](after49.md) to 38 works for every continuation outside a list of eighteen. This reduction uses a blue move on the eight other vertices, which was missing from an earlier restricted strategy. An independent review and rerun checked 41 stages and 1,511 immediate replies in the first part, rising to 84 stages and 2,948 replies with 104,330 fixed replies in total. The eighteen paths are sufficient cases and may coincide under further symmetries. Next target their common red choice at 5.

### Allowing only one exceptional row

[The sharper first-player test](startone.md) removes the two-row exception and permits at least b minus two protected rows, whenever that many are available. The improvement uses a same-column reply on the special pair and a separate ending with four permitted rows. The proof passed adversarial review. The small ending check gave 80, 80, 288 and 192. What remains is to arrange the core strategy with at most five specified open rows subject to the one-row test.

### Sharp bound with Alice first outside

[The matching obstruction](startsharp.md) gives the exact maximum number of protected rows for the exterior test with provisional zero core scores when Alice starts outside. It includes the free special pair and all possible shifts. This passed adversarial review. Further improvement in the full game may require using the actual core scores or a different interleaving.

### Two missing assignments

[The two-unit argument](twofailure.md) excludes maximum deficiency two at all sizes with positive slack at every vertex and more active vertices than rounds. Every maximum set contains any minimal positive set. Opening there reduces the maximum to at most one. Saving a second red move follows from the one-unit lemma or from the tight-set argument, except for a saturated four-clique ruled out by connectivity. Independent review confirmed the use of the earlier shape argument. With as many vertices as rounds, the same count needs a third saving or an extra positive score.

### Continuing the 24 branch

[The 24 branch](red24.md) and its [two endings](term24.md) reduce 13/9A 24/15 to five paths after 25/27 28/26, including the two possible extra prefixes. Independent review passed and the separate local builds confirmed 1,334 and 5,066 ordinary exits and 291 further tests. The recorded call total in the first reader was corrected to 3,695,153 from the rerun. Next check 67, 68 and 78 with the indicated splits.

[The reply 23](last24.md) settles the five remaining paths after 24/15. All routes to red 48 use the same seven-vertex ending after a relabeling. A separate review and replay confirmed the transfers, 629 ordinary exits and 27 strong withdrawals, with 89,775 open entries and 78,096 fixed replies. Continue with 27 at the second stage.

### Peeling after two red savings

[The six-vertex bound](thirdsaving.md) handles the borderline case of two missing assignments with as many active vertices as rounds and all scores at least minus one. The second red move can follow a shared endpoint of the blue reply. If it leaves no positive deficiency, assigning pairs at zero slack traces a single chain, apart from the isolated case. Two surviving eligible edges would then allow a third saving. This gives a weighted sum bound of five after two limited deletions. The proof passed independent adversarial review. Next investigate the geometry of the chain and the three moves left over from an assignment.

### A refutation on eleven vertices

[The losing continuation](fatal49.md) after 38/49 14/39 13/59 15 is a genuine win for Alice. The direct red reader independently passed on the Mac with six stages, 187 early commitments, 10,810,794 calls, 406,159 floor tests and 6,868,236 fixed replies. The proof and code passed adversarial review. This rules out that continuation, leaving 49 itself open. Next change the answer to 13 or to 14.

### Classification with two missing assignments

[The three unassigned moves](nopending.md) force at most two vertices with any remaining demand after the second saving. Every edge between them must go blue, and only one of the three unassigned edges goes red. The [intersection argument](borderhall.md) excludes the remaining case. Any two possible surviving pairs must meet. Alice chooses a first edge hitting all of them. Only a pair of universal vertices could survive. She can change her second red edge to meet that very pair, contradicting the necessary number of incident edges. The joint proof passed independent adversarial review, including the second choice after a fixed blue response. This finishes the classification for maximum deficiency at most two with all scores at least minus one. Next allow vertices of zero slack or larger deficiencies.

### Next response at 27

[The 27 reply](red27.md) and [the following table](other27.md) reduce this case to seven continuations of 24/25 and one of 47/24. Both passed adversarial review. The separate replay yielded 38 and 526 ordinary exits with 18 additional direct tests and 593,399 and 594,283 fixed replies. Continue with the remaining eight paths.

[The extended refutation](fatal49.md) also covers 69 after 14/39 13, with 16 in red. The reviewed extension retains the six earlier stages and adds nine stages with 281 direct commitments. The fresh local run confirmed 21,793,122 fixed replies in total. Neither 59 nor 69 is viable at this turn.

### Zero slack

[The zero-slack argument](zeroslack.md) excludes deficiency one with arbitrary nonnegative slacks and deficiency two with one zero slack and more vertices than rounds. The three-move argument also applies after just one red move with a saving. The same two vertices survive every qualifying opening, which forces universal adjacency. The proof passed independent review. Next investigate a negative slack of minus one with its vertex isolated from the other positive demands.

### Three missing assignments with positive slacks

[The intact links argument](intactpair.md) rules out even a single missing crossing from the two surviving vertices. The [three-unit extension](threefailure.md) uses maximal subsets whose deletion costs one unit of deficiency. If no opening crosses these subsets, the tasks separate and give three savings. Otherwise an appropriate crossing would have to be a surviving link, impossible. Independent adversarial review checked the two slack cases after the edge between centers, uniqueness of the pair and the cost-one argument. Next investigate maximum four.

### One missing assignment with no score bound

[The negative-slack case](allone.md) completes the classification through deficiency one with no restriction on the scores. When the unique vertex of score minus three is isolated from other positive demands, split its remaining incidences separately. The light coloring count gives enough edges for a saving elsewhere. At least one other demanded vertex survives and would need more available neighbors than exist. Adversarial review confirmed the timing even for arbitrary interleavings. Next isolate the two-unit obstructions involving zero or negative slack.

[The 47 path](edge27.md) and [two moves at 0](either27.md) also close. Independent review passed. The two replays yielded 426 and 284 ordinary exits, 26 strong and 36 direct tests, with 201,125 and 10,957 fixed replies. The remaining red moves in the 27 branch after 24/25 are 15, 26, 28, 57 and 58.

### Fourteen free edges

The [complete two-strategy check](twoactive.md) finished at fourteen moves. The enumeration reached fifteen active vertices with 2,327,669 graph representatives counting repeated types, 314,701,630 candidate arrays, 24,570,499 with both colors possible everywhere and 141,376 passing the strict second-player test. The sole case passing both tests was the expected complete bipartite graph with two centers and seven other vertices. Adversarial review checked the source and build against the recorded run, the integer bounds and the last row of the log. This extends the unconditional residual classification through fourteen moves. The run did not test sixteen moves.

### One more reply in position C

After C 08 18 13 [the red move 89 wins](after89.md#one-round-earlier). The separate replay with both red options enabled reached 625,286,931 visits and 2,294,213,394 blue replies. Independent review checked the source against the compiled variant and verified coverage of the 31 legal blue moves at the root. This leaves 14, 15 and 17 among the original 33 responses. The unconditional order-sixteen result avoids the position.

### The long path through 4A

On [the second long path](force6A.md), Bob wins after 5A by the unique reply 6A. All but 69 lose to a direct reply. After 69, play 0A to withdraw 6 and A. Adversarial review and a separate local build checked 34 victories for Alice, 33 for Bob and the last position in 2,082,959 calls. This closes the path, leaving the long path through 14 in need of a different blue response and sixteen shorter continuations to investigate.

### Exact obstruction in the local incidence game

[The smallest deficient set](tightpath.md) gives a complete test for meeting demands as the second player when the maximum deficiency is one and slacks are nonnegative. It is necessary and sufficient that this set contain a cycle. Looking only for paths between zero-slack vertices misses branching trees. Adversarial review confirmed both alternatives and the bridge induction. Direct minimax confirmed 638 boards with a cycle and 1,235 with an obstructing tree through order four, allowing up to two singles at each vertex. Next use the criterion to handle several zero slacks under deficiency two.

### Four missing assignments, first range

[The minimal board of deficiency two](secondboard.md) allows a saving against either starting order for positive slacks. [The resulting classification](fourabove.md) now covers maximum four when the number of active vertices is at least the number of rounds and all initial scores are at least minus one. The proof passed independent adversarial review. The case with one fewer vertex than rounds requires a stronger counting argument with one unassigned move.

[Replying 26 to 15](shift27.md) leaves only 17 and 68 in that line. Adversarial review and a local rerun covered 2,664 ordinary exits, 162 direct tests and 12 strong withdrawals with 69,812 fixed replies. The other immediate moves still under study are 26, 28, 57 and 58.

### Two trees in the remaining two-unit case

[The two-tree reduction](twotrees.md) requires no score bound. When there are more active vertices than rounds, any opening inside the smallest maximum set that meets all deficient sets would give a pairing. This forces the two-center case or contradicts the available degrees. The remaining set is a singleton or splits into two parts. A cyclic part would allow an extra saving unless paired with a singleton, where the singleton forces the defect instead. Adversarial review confirmed the projection and bridge steps. Next consider two tree components or a single vertex of slack minus two.

[The last two replies](round27.md) settle 15/26, including the earlier splits. The verified counts are 593 ordinary exits, 22 direct and two strong tests with 19,129 fixed replies. The proof passed adversarial review. This leaves 26, 28, 57 and 58 in the same branch.

### One unassigned edge

[The first chance at another saving](onefree.md) is incompatible with a Hall assignment after two savings with one fewer vertex than rounds. The proof uses the unassigned red choice from the three-move lemma after that chance, with the intact-links argument for a chance on the first turn. This passed independent review. Next handle a remaining local deficiency one instead of a pairing.

### Four missing assignments, last vertex count

[The small board argument](smallboard.md) excludes a minimal deficient set with at most one zero slack and exactly two unassigned moves elsewhere. [The remaining vertex count](fourbelow.md) completes the four-unit classification with positive slacks. It keeps track of initial exterior pairs so the earlier one-move proof still applies if Bob delays entering the designated board. Both proofs passed independent review including the order of the splits. The count also rules out a Hall assignment after any series of double credits leaving one more active vertex than remaining red moves. Next address the zero slacks in the corresponding two-unit case.

### Changing the losing policy at 14

[Play 13 in place of 39](change14.md) after 14 following 38/49. The withdrawal of 0 and 6 after 39/16 keeps a single at 2. Adversarial review and the new local run confirmed 25 stages, 837 immediate commitments and 8,226,603 calls on nine vertices with 788,387 fixed replies. Together with 4A this leaves five first red choices after 49 up to symmetry, all meeting 3 or 5. Continue from 13, 34, 37, 39 and 3A.

[The reply to 28](join27.md) also handles part of the 58 continuation. Review and a separate build checked 342 ordinary exits and 27 direct tests with 116,977 fixed replies. The remaining immediate moves after 24/25 are 26, 57 and 58. The last of these has a response covering all but 08, 26 and 57.

### Targeting a positive score

[Changing the red demands](upperhall.md) to aim for four at a chosen vertex and minus four elsewhere shows that maximum deficiency two forces every initial score to be at most two. If the minimum is at least minus three, the vertices of score two must be independent. Adversarial review also checked the sharper version for minimum minus three, where Alice can hit all dangerous sets with one edge. Next try to combine these upper bounds with a direct attack on the deficient trees.

### Cyclic boards with arbitrary zeros

[The cyclic board lemma](cyclicboard.md) extends the small board test by keeping a cyclic side of each bridge. At maximum deficiency two it reduces the case of equal numbers of active vertices and rounds to two trees if the slacks are nonnegative. With negative slack a sole vertex or a cycle accompanied by an isolated negative slack in the demanded graph still needs attention. Adversarial review confirmed the induction and the link from a singleton outside the cyclic part. Next try to exclude these alternatives or play directly on the two trees.

[The continuation at 58](piece27.md) and its [two endings](last58.md) close the entire branch. Review and separate builds confirmed 552 and 878 ordinary exits, 99 and 27 direct tests and six strong exits, with 138,056 and 13,032 fixed replies. Only 26 and 57 remain after 13/9A 27/14 24/25.

[The incidence guide](incidence.md) collects the exact hypotheses, dependencies, tests and remaining gaps. The index separates this residual problem from the unrestricted game on complete graphs. Local link checks found no missing files in either index.

### One blue choice left in B

[In position B after 17](extra34.md), red 06 wins. The verifier added 1,792,159,308 visits and 7,129,256,738 subsequent blue choices to the earlier B13 and B15 counts. Independent review confirmed the executable logic, the 33 immediate blue options, and the cumulative verification log. B19 is now the sole blue opening left in B. Keep checking B19 and X23, which have no verified result yet.

### Completing 27 after 13/9A

[The 26 continuation](corner26.md), [15 and 17](other26.md), [57](last26.md) and [the final 57](final27.md) finish the 27/14 branch. A separate review checked the transfers and strong withdrawals. Fresh builds gave 356, 369, 194 and 260 ordinary exits, with 119,052, 20,235, 58,827 and 88,821 fixed replies respectively. Next address the red moves 19, 29, 34, 37, 39, 45, 47, 49, 78 and 79.

[Negative pairs](negative213.md) and [links to 9 and A](links213.md) close five further representatives after 13/9A. Independent builds after review reproduced 2,540,593 and 1,528,999 fixed replies. The remaining five are 19, 29, 37, 47 and 78.

[Two successive withdrawals](double49.md) settle red 45 and 58 after 38/49 34/59 in the other eleven-vertex game. Two readers reproduced 22,205 and 372,843 states. The remaining representatives there are 15 and 5A.

### An obstruction to extending the incidence lemma

[Three families of local boards](limitboard.md) defeat a direct extension to deficiency two with a zero slack and to deficiency three with positive slacks. Review and a fresh minimax run checked the constructions through sixteen vertices, using separation for the joined examples. These do not settle the signed residual problem. The next local target is a positive result using the distribution of larger slacks.

### Two trees or a single vertex

[The isolated demand argument](lonelycycle.md) excludes the remaining cyclic configuration at maximum deficiency two. The adversarial reader checked the restoration of exterior pairs and pointed out who opens the last suppressed pairs, now specified. With arbitrary scores, only the two trees or a singleton of slack minus two remain at this deficiency. Next try to force a positive extreme along paths in the dual demands.

[Links to 7 and 8](outer213.md) leave exactly 19, 29 and 78 after 13/9A. [The 5A reply](nines49.md) covers both 13/59 and 34/59 after 38/49. After review, separate runs reproduced 411,558, 646,110 and 39,512 fixed replies. The 34/59 row has just 15 left.

### One zero with additional slack

[Cutting the tree obstructions](cuttrees.md) gives [a local strategy at deficiency two](secondzero.md) with one zero and at least two units of slack above one. The earlier examples show that neither smaller value suffices without more hypotheses. Both arguments received independent review. Next apply the cutting lemma directly to an opening at deficiency three.

[Three missing assignments with zero slacks](threezeros.md) gives the classification for maximum deficiency at most three and all scores at least minus two with up to two scores of minus two. Only the smallest maximizer needs the restriction on zeros. The proof includes three zeros there with two units of excess. Both connected and separated cases passed review. Next investigate deficiency four with one zero.

### Upper scores through deficiency eight

[Short paths](positivepaths.md) excludes scores of three or more and paths of up to three edges between scores of two through positive vertices, assuming positive slack and deficiency at most eight. Audited independently, including the case of six other vertices in which the extremal deficiency determines the first two rounds. Next test how far the argument extends with negative scores, or with more rounds before the final attack.

[Changing 34 to 34/69](line34.md) and [37 to 37/16](line37.md) finishes both rows after 38/49. Independent builds after adversarial review gave 33 immediate cases, three double and two single withdrawals in the first, and 2,491,635 exact states in the second. Continue with 13, 39 and 3A.

[Four missing assignments](fourzero.md) now permits nonnegative slacks with one zero in the smallest maximizer. The reviewed proof uses the isolated-demand argument after a bridge. Next try to extend the choice of opening to two zeros or a larger maximum.

### Two eleven-vertex positions suffice for nineteen

[The two fresh leaves case](line46.md) is complete. Replace 35 by 16 on 46 after 9A/56 57/36. This alone would miss two transpositions already committed to blue 35 after relabeling. Replace 45 by 78 on 67 or 68 after 9A/56 35/46. The three resulting games reduce to seven vertices. The direct exact reader after separate review reproduced 7,840,996 visits and twice 112,879. The earlier conditional reduction still covers all 48 red moves, with the six fresh pairs now proved. The [updated implication](reduce19.md) needs just 13 and 17. Next test new withdrawals before red can play at 3 after 17/56.

### New withdrawals after 17/56

[Two changes](two215.md) avoid 46/35. After 15/16 26/36 46 use 13, withdrawing 06. The alternate route 15/16 36/46 26 uses 14. After 58/36 46 use 16, withdrawing 06 and 58. Review confirmed the label changes and the fresh builds gave 490,776 fixed replies followed by 356 more. The 35/46 route still needs its own response. The search also attempted an opening of 17/9A with an early withdrawal of 9 and A. Some moves passed bounded searches but no general withdrawal resulted. Continue the 17/56 route.

[Withdrawing 35](row35.md) closes the whole 35/46 row independently, including 34/45 by permutation. The reviewed reader reproduced 44,262,148 recursive calls and 84,547 fixed replies. This also takes care of the indirect route to 58. From the seven prefixes the direct 15/36 was only needed for a transposition, and direct 58/36 and 15/16 26/36 have separate wins. The four remaining lines are 25/36, 57/36, 15/16 67/36 and 15/16 68/36 followed by 46. The transpositions within the 15/16 row must still be checked.

[Allowing a prior split in 314](allow314.md) and [splitting 19 with 1A](split19.md) reduce 13/9A to 29 and 78. Both are needed with either, both or neither of rows 0 and 1 already split. The reviews and independent executions give 30 strong tests and six ordinary withdrawals with 130,569 and 1,084,282 fixed replies respectively.

### Five missing assignments

[The local acyclic lemma](lowforest.md), [the first blue move](thirdboard.md) and [the pseudoforest proof](fiveforest.md) handle deficiency five for positive slacks when an opening suffices to leave at most one cycle per low component. [The local extension](lowcycle.md) yields [a stronger link test](fivetest.md) covering additional cases with two cycles. Adversarial review checked in particular the possible incidental red crossing at the end of the pendant chain. Next test a fourth unit on the local board under independence of the low vertices.

[Withdrawing 46](row46.md) after changing the answer on 25/36 and 57/36 leaves only the continuations involving 67 and 68 after 15/16. Independent review checked the two withdrawn scores, the singles and the cache. A separate local build reproduced 22,954,045 misses, 60,705,305 calls and 2,669,264 fixed replies. The alternative withdrawal of 06 after 57/36 46/16 produced no certificate in 50,015,611 calls. Next test 56 and 46 as withdrawals after 15/16, remembering the transpositions through 36/46.

[Counting several tasks](counttasks.md) and [the local board of deficiency four](fourthboard.md) give [a six-unit result](sixindependent.md) for scores at least minus one and independent negative vertices in the smallest maximizer, allowing deletion of the ends of one edge first. Review checked the restoration at two fewer vertices than rounds and the exceptional component. Return next to the two-tree question at deficiency two.

[Both orders of 67](row67.md) after 15/16 are covered. In the last two rows the disjoint links 14 and 26 join the two withdrawn pairs, so splitting them preserves both sums. The independent minimax reader for the five boards reproduced 16,949,893, 2,323,591, 15,903,025, 647,223 and 989,973 visits, with 33 direct replies checked separately. It passed adversarial review. The previous approach, insisting on withdrawing 46 immediately with an obligation to take a blue single, had no certificate after 500 million calls. Next test 68 and the transfer after 13/45 separately.

[Both orders of 68](row68.md) also close, including 39/67 and its symmetric 3A line. The eight withdrawals were audited separately along with all 68 direct replies. Two builds gave 1,084,585 open entries, 2,814,228 calls and 617,228 fixed replies. The shared reader in two215.cpp now has a guard on its main function only. A rerun of its original standalone checks gave identical numbers. The slower 39/08 withdrawal of 06 also returned a candidate after 59,880,237 calls, unused. Check the separate 17/56 13 transfer before claiming the whole 17 case.

[The new 13/16 answer](row13.md) completes [the second stage after 17](stage215.md) independently of the 13 hypothesis. Two reviewers checked the six transfers, including both orders of 46. Separate runs reproduced 37 and 42 direct tests with 2,278,326 fixed replies and [a check of the 46 choices and 17 orbits](audit215.py). [The reduction](reduce19.md) now needs one game on eleven. Use `sh check19.sh stage215` and `sh check19.sh fresh`. Also grouping the existing checks via `stage3` and `stage213`. Next verify the last lines of 13/9A with the two optional early splits.

[Red 29](red29.md) can be compared to 27 by splitting 27 with 2A. This reuses the earlier exits on nine. [After 26](after29.md) the [symmetric ending](box29.md) is reached in either order. The proof passed adversarial review. Separate builds reproduced the 54 exits, 363 withdrawals and nine direct tests, and 2,553 withdrawals, two strong withdrawals and 81 direct tests respectively. Only 78 is pending after 13/9A. Continue with 78/14, preserving the status and orientation of the optional earlier splits at 0 and 1.

[On each deficient tree](dualforest.md) Bob playing first can force a vertex of score minus four while keeping all scores at most two. The proof maintains disjoint lists and two untouched components. This puts a second necessary test on the complement, including the case of one common neighbor. Adversarial review checked the induction and the strategy on disjoint boards. Next investigate the reversed attack from vertices scoring two.

The [grouped checks for nineteen](check19.sh) now include the link, hole and earlier tables. All `tables` tests succeeded. During an initial run the file was extended between the last check of `stage215` and shell exit, so the shell then read a fragment of the new text as a command. Rerunning from a fixed copy.

[Reversing the attack](dualattack.md) at a tree of scores three minus internal degree forces a test after every cut. With minimum at least minus three and deficiency at most two, vertices scoring two in the positive subgraph have distance at least the girth minus two, doubled if the minimum is at least minus two. The proof passed independent review. This approach still has to handle short cycles and boards with only one high vertex.

The third-stage and fresh-leaf checks in `check19.sh` completed successfully. The [29 group](red29.md) goes through ordinary withdrawals at nine vertices, stronger withdrawals with a separate sum constraint and thresholds on eleven.

[After 78/14 and 24/25 the reply 15/16](close78.md) works, including the [symmetric ending](sym78.md) after 26/23. Both passed adversarial review. Rebuilding locally reproduced 308 and 474 ordinary withdrawals, 28 and 24 strong withdrawals, and 90,252 and 78,339 fixed replies respectively. Earlier splits at 0 and 1 are transported in all relabelings. Continue checking 47/07 after 78/14.

[The remaining 78](first78.md) after 13/9A is covered, including [68 at the end of 47/07](last59.md). Local builds with assertions gave 215 ordinary, 68 direct, five strong for the first file and 146 ordinary, three direct, three strong for the latter. Independent review checked all eleven transfers with all nine split patterns, and the two final tables. [The orbit check](audit19.py) also checks 18 split cases and 45 further transfers. [Expansion of the three continuations](audit78.py) checks 235 stages, 6,471 ordinary exits, 406 terminal cases and 457 transfers. The parser now joins adjacent C++ string literals after formatting. Group checks of `stage215`, `stage3`, `fresh` and `stage213` through 29 completed, and `stage213` is being repeated including 78. Next consolidate all implications for nineteen and finish the global audit.

## 23 December · Complete proof at nineteen

**[Bob wins on nineteen](win19.md)** against unrestricted Alice. This gives orders 4 through 19. The two independent global audits found no unresolved mathematical objection. They covered the high-center reductions, the two stages and their early splits, the pending games, the 153 plus 16 opening choices, the four branches off the opening table, and the hole and center tests. One auditor identified four missing invocations in the reproduction script, since added and rerun. [A second implementation](verifyfull19.py) checked all nine opening tables without dropping two untouched vertices, reproducing all counts. Both implementations use the same proposed move lists.

The grouped verification of the full 13 branch passed through 78, including the 99, 18 and 45 transfer checks. Each group in `sh check19.sh win` has had its individual components run successfully. A further grouped rerun of the older and ten-vertex tests continues. The independent alternative full search on eleven was stopped after reporting 51.6 billion calls without a certificate, since the table proof already suffices. That search supplies no evidence of a loss.

A fresh search of [the report](https://erdosproblemaday.com/report/778), the [formal statement](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/) and recent literature found no solution for all orders. We make no priority claim. Next check the public snapshot and the form intake limit for eighteen and nineteen, and look for a uniform transfer with variable scores.

At 08:16 UTC on 23 December [the submission of both complete finite proofs](SUBMISSION21.md) was accepted into the queue as [yajjvd](https://erdosproblemaday.com/submission/yajjvd). The confirmation email arrived. This is a receipt only. It supersedes the earlier draft rejected at intake. The proof snapshot is `848b3c2b1492401a83931fb0ee1c6e3602e3a2c3`. All 928 files in the anonymous archive matched the working copy. Running `sh check19.sh tables` on that archive succeeded. No further submission of these two proofs is needed. The next objective is a general argument, including an investigation of larger sets of centers in the two-copy comparison.

[Complementary plays](complement.md) show why a proposed path proof for orders congruent to two modulo four failed. An abstract search on six moves suggested a preference between two exterior moves, determined by whether Red has a double column. A cycle on the columns extends the obstruction to every even width. With the enlarged family the obstruction occurs exactly when a class has odd size. An adversarial reviewer checked the single-exchange inequality, cyclic construction, both parity directions and the need to preserve every exterior class individually, and suggested playing the special move on the very first column. This forces an entire red row in every complementary pair. The [small check](complement.py) uses no SAT library. The next question is how arbitrary simultaneous relabelings of the columns and their exterior vertices constrain complementary outcomes, since the current construction distinguishes two classes.

[An opening from a vertex of score two](pressure.md) to its unique neighbor in one deficient tree forces a blue response at a tight exterior set avoiding the high vertex. [The same conclusion](pressuremore.md) holds if the opening meets a singleton but the other tree is nontrivial. Both proofs survived review. A count of the capacity of two remaining demand lists replaced an earlier small enumeration. Next test how this interacts with paths of positive vertices and with the case of two singleton trees.

The `earlier` group of `check19.sh` has now passed, including all five degree tests on ten. The `other` group is running.

[Repeated withdrawals in the marked game](starprice.md) meet a second barrier. A run of red spokes in a winning position allows fewer than the square root of twice the order times its natural logarithm, plus eighteen, blue replies off the center. Pair guarantees also cost total signed score. In particular a bounded number of rounds per withdrawal with sublinear total on the survivors cannot continue through a linear run of spokes. The potential proof and the one-edge variant passed independent review. This suggests using unbounded waiting times or postponing the choice of pairs.

[The sequential column game](obstruction.md) gives a limit on extending the two-copy comparison to a fixed number of centers. Initially I tested two, three and four centers in each copy. In the model finishing both interiors first, four centers passed the center comparison for five columns but failed at six. Use `python3 -B centercolumns.py`. The proof uses an oriented induction on the number of labels and an auxiliary bound on the smallest sums. The initial argument did not control which class held the new extreme. The revised argument passed review and a separate run of `python3 -B obstruction.py` gave 720 vectors for the oriented lemma and 153 for the final test. Next determine whether actual opposite leaf colorings realize the obstruction.

[Only two complementary outcomes](pairsize.md) suffice on ten moves and on every even board of at least eighteen moves. An initial conjecture of a universal lower bound of four was false. A search for a terminal family with only one complementary pair found a witness on ten, then a cyclic search produced the 27 representatives in the proof. A direct minimax check of the 127 sets needs no search software. The extension replaces two opposite moves by a block and uses alternating paths in two matchings. Two reviewers checked the projection and independently reproduced all tests in `pairsize.py`. Six, seven and eight moves per player are outside this theorem. Next examine these small sizes and the actual leaf relabeling symmetry.

[Completing the leaf edges](matchedleaves.md) resolves the feasibility question in the sequential column game. For orders congruent to two or three modulo four with enough leaves, opposite leaf colorings really can give both strict red wins with the right edge counts. The model still permits schedules unavailable in the actual game. A different approach has its own cost. [An exact vector-sum lemma](vectorpairs.md) shows that even adaptive replies cannot allow an early commitment to vertex pairs with all pair sums nonpositive and both original endpoints capped at one. With $m$ other vertices divisible by four, at least $m-2$ moves after the opening are necessary and active resistance can require order $m^{3/2}$. The final proof accounts for one blue departure from the columns and passed adversarial review after this detail was added. The next test will use unlabeled degree sequences without committing to any pairs.

[Three cuts of a path](pathseven.md) now give conditions on the zero slacks that can prevent separation of two high vertices by more than seven edges. In the case of two trees the [exterior comparison](outsidepair.md) also shows that the exterior has at least six moves. Counting red incidences in a light outcome leaves too few red exterior edges to accommodate splitting the entire exterior. Project the strict strategy against a second player on that part, then vary the exterior play. [A dual deficiency](outsideblue.md) of at least two follows. All three arguments passed review. The next step is to exploit a score of two with two links to the trees in both demand systems.

[Exact deadlines in every residue](pairdeadline.md) allow up to three exceptional vertices chosen freely at the time of commitment, with prescribed targets that force equality in all parts. The lower bound against active resistance is at least half the order to the power three halves up to a linear term. The proof passed independent review. The next question is whether a small exceptional set helps if only the pair guarantees and the overall win are required.

[Peaks in the exterior](outsidepeaks.md) sharpen the previous test in the presence of two units of slack at every demanded or positive vertex of the exterior graph. The single peak of score two at slack two is ruled out by increasing the red and blue demands together there. This argument passed review.

[Guarantees on almost all vertices](adaptivecover.md) still require order $n^{3/2}$ moves for a fixed number of exceptions, even without imposing any bounds on those exceptions. Alice alternates between concentrating edges at a center and repairing low scores. Tracking the average over a growing set backwards in time gives a bound for the largest deficit. A cut count then controls the number of pairs. Independent adversarial review and exhaustive small checks passed. The next question is how much the leading constant can be improved by restricting the second endpoints of red edges.

[Bounding the second endpoint](adaptivecover.md) improves the lower bound to $(1/2-o(1))n^{3/2}$ moves even if the allowed number of uncovered vertices grows more slowly than $\sqrt{n/\log n}$. The bound no longer has a divisor depending on the exception count. The proof passed adversarial review. Next improve the count of red edges within the cut by choosing the next center from an average over all unused candidates.

[The grouped general results](general.md) collect the four sufficient restrictions on interruptions, the conditional three-vertex transfer and the limitations on comparison and early withdrawal. The short checks in `sh checkgeneral.sh` passed together. They are separate from the longer checks of small orders and the residual classification.

[The degree-list test](spectrum.md) identifies precisely when the complement off a red edge can preserve the entire degree list on a board of odd size. The forward implication uses the sum of squares. A switch realizing the exceptional pair in red proves the converse. On six vertices Bob can force a list of this kind and win. A first attempt wrongly included two lists that pass the exchange test but give Alice a win. The corrected test imposes both conditions. Enlarging by the full degree lists is essential here. A search using just genuine vertex permutations had allowed strict complementary outcomes. Two independent computations also show that Bob cannot force symmetry on four or eight vertices, but he can win and cover all high positive scores with distinct opposing scores through eight. The proofs, the independent enumeration and the sorted-list characterization passed adversarial review. The next test is coverage of high scores at order nine. Auxiliary searches asking for only one complementary pair on twelve or fourteen arbitrary moves were stopped without using their results.

[General strategies and the cost of pair commitments](SUBMISSION22.md) were submitted as a partial contribution to (iii). The site acknowledged receipt as [9mr3hg](https://erdosproblemaday.com/submission/9mr3hg) on 23 December. All 950 files at 775f425 matched the anonymous public archive. The grouped checks passed there. The only change in the submitted revision 2450911 was moving a variable out of a Markdown link in general.md. Its public copy also matched. Receipt is not a verdict.

**[Alice wins B](extra34.md#alice-wins-b)** in the old triangle approach to sixteen. The final representative 19 loses to 18. Verification added 1,268,862,910 visits and 5,026,255,436 subsequent blue choices. In total the 27 representatives account for 67,822,238,332 blue choices, including repeated visits. Two independent reviewers reconstructed the opening, all 35 legal moves and the symmetry exchanging 3 and 4, checked the verifier and the trace, and found no remaining objection. They did not repeat the long search. Run `python3 -B allB.py` for the separate coverage test. A new copy of the B28 computation is running to collect all four verifier logs together. The original proof on sixteen avoids this position. The five positions now have A and B won by Alice and E by Bob. The unresolved positions are C and D. The current searches examine 14, 15 and 17 after 08 18 in C, and the eight representatives left in D.

In [X](extra34.md), red 28 defeats blue 23 and, by the symmetry exchanging 3 and 4, blue 24. The run added 3,609,169,391 verification visits and 15,708,628,353 subsequent blue choices. Both reviewers checked the symmetry, counters and procedure. No uniqueness is claimed for this response. Ten blue moves have now been excluded. The next representative is 25.

[Adaptively choosing centres](coverconstant.md) raises the leading constant from one half to one in the superlinear lower bound. The proof uses a weighted choice of the next row and an estimate for the number of red contacts with previous centres. The [group version](covergroups.md) yields at least a quadratic number of moves when a positive fraction of the vertices form distinct groups of odd size. It also treats bounded groups of size two or three modulo four. The proof and rational-arithmetic checks passed review. Groups with sizes divisible by four are an obstruction to this approach since all blocks can be split evenly. Next consider the extra constraint imposed by winning the comparison on the individual vertices.

[The small-set strategy](smallset.md) improves the delay to quadratic for fixed $k$ uncovered vertices. Each pair missing the entire red support has at least one unit of deficit. Red can keep that support small and control its maximum degree by simulating a game on a regular graph, omitting proposals that hit the cap. A potential bounding the squared positive parts of the virtual blue excess controls the omitted moves. The two independent reviews and the [sample and small-board checks](smallset.py) passed. This gives a leading lower bound of $n^2/(16k)$ for $2\le k=o(n)$ without assuming that Bob wins. Next exploit the parity of interactions between untouched pairs to improve the coefficient.

[The induced tree lemma](treecharge.md) gives two units per pair outside the red support after charging deficits of adjacent pairs and blue incidences on uncovered vertices. In particular the necessary inequality becomes $n\le 2p+(d-1)k$ for $d\ge2$. The leading lower bound is now $n^2/(8k)$ for $4\le k=o(n)$ and $2n^2/(4+k)^2$ for the three smaller positive values of $k$. The proof and [finite checks](treecharge.py) passed independent review. Next investigate the analogue for groups with odd initial numbers of internal edges.

[Balanced crossing blocks](balblock.md) allow Alice to make one pair taller than every other and secure its internal edge. This still works [after a full star](balstar.md) or [through $n^2/54+O(n)$ rounds](baltime.md) on a different opening. These arguments assume no prescribed replies within the blocks. A separate [three-part obstruction](twoloops.md) applies when Bob specifies opposite pairs with an optional exceptional group in odd edge count. A reduced game on at most five moves leaves three survivors in sixteen cases. At most two internal edges can remain free, and a position on six realizes two. All four notes passed adversarial review. The next test is a partition into groups of four. All relevant block sizes are even, and a strategy splitting them equally could still try to win on the individual scores.

[Orders twenty and twenty-one](upto21.md) reduce to W, D and X on twelve and thirteen, respectively. All have Alice to play. W has two adjacent red edges. D and X have one red edge and a bonus of two respectively off and on that edge. On twelve one can replace X by R and a position on ten. The last reduction has 59 red continuations of which only one reaches the extra hypothesis. Two reviewers checked the reductions. The local run of `python3 -B upto21.py` reproduced all counts including the 2,145 red pairs. The nine-vertex verifier `u9.cpp` verified both checks with cumulative totals of 16,828,709 red choices and 901,877 cache misses. The next step is to remove hypotheses or solve the remaining positions. No win on twenty or twenty-one follows yet.

[Groups of arbitrary size](treegroups.md) admit the induced-tree argument. For groups outside the entire red support, those of size one modulo four cost one unit each and those of size two or three cost two each, up to a total error of two. This gives a quadratic delay with a fixed number of uncovered vertices whenever linearly many groups have size not divisible by four. The proof passed independent review. A separate [parity strategy](odddegrees.md) rules out even terminal symmetry at orders four modulo eight. With all groups of size divisible by four the parity argument allows a split in every block, so the open question for this method is control of the individual extremes.

[Groups of four](fourblocks.md) admit a new obstruction in all orders from twelve. Bob may leave up to three extras unrestricted. If he promises nonpositive sums on all declared groups of four from the start, every blue reply to an edge between grouped vertices must stay in the same block. A finite crossing argument raises the largest score while protecting the two lowest in each group. A first attempt using prescribed opposite pairs left ties at the maximum. The proof instead keeps sorted profiles, truncating the top scores for a check on 54 cases. The three-extra finish needs two further cases. The programs reproduced 10,914,847 and 50,275 distinct nonterminal positions summed over their tests. Two reviews found no outstanding objection, including after relaxing equality to nonpositive sums. The next question is how late Bob can choose the partition.

[Delaying the groups of four by one round](latefour.md) still fails for Bob when both endpoints of the first red edge belong to declared groups and there are at least four groups. The six checks give 18,862,077 nonterminal positions in total. The proof with an internal opening and its local tests were independently reviewed. A separate [single sufficient task](onesingle.md) combines W, D and X for orders twenty and twenty-one by adding one single incidence at the marked center and imposing one priority for Blue. The relabeling check handles the different orders in which the moves can be claimed, including the two failed assignments for the prohibited order. Both reductions are conditional.

[Adaptive commitments to groups of four](rectangles.md) also require a quadratic number of moves for fixed $k$. At a declaration many groups have no incident edges played. Alice uses the crossing lemma on them and then plays the links to the remaining vertices one group at a time. Two equal lists of weights let her protect the two lowest vertices while controlling losses elsewhere by a potential. A preliminary approach with fixed lower bounds on both of the other rows failed a crossing test. Allowing a bounded total loss there avoids this. The mathematical argument passed two independent reviews. The initial parameter samples at order 10,000 included a zero degree cap for large choices of $k$, outside the asymptotic range. Starting at 40,000 gives 2,122 valid samples. Next improve the coefficient by protecting the other rows as well.

[Giving priority to the largest column weights](topcolumns.md) and using the potential on the residual game reduce the requirement on the number of untouched fours to the largest individual deficit plus a sublinear term. Avoiding a double charge to the most negative vertex gives a delay of at least $(1-o(1))n^2/(64(k+3))$ moves. The [mixed-size proof](mixedseven.md) permits any groups of sizes one through seven, chosen together during play, giving at least $(1-o(1))n^2/(196k+672)$ moves. Two independent reviews checked both arguments. A second possible untouched even size, eight, is the next obstacle. See [the collected proofs](groups.md) and `sh checkgroups.sh`.

[The grouped commitment results](SUBMISSION23.md) were submitted as a partial contribution to (iii). The site acknowledged receipt as [vqh3bh](https://erdosproblemaday.com/submission/vqh3bh) on 23 December. All 986 files at a2ab4a6 matched the anonymous public archive. The grouped checks passed from that copy. The submission also records the resolution of position B in the former approach to sixteen and the conditional reductions for twenty and twenty-one. It does not report any of the running searches as wins. Receipt is not a verdict.

[In X](extra34.md) red 15 wins against blue 25. The verifying traversal added 458,659,734 visits and 1,825,968,827 blue choices, including repeats. The representative is fixed by the two available swaps, so eleven of the 35 first moves are now excluded. Independent review checked the trace and differences in the instrumented verifier, without rerunning the long search. The next representative is 27.

The whole separate rerun of [the order nineteen checks](check19.sh) has now passed, including the final group `other`. Its last five-hole calculation reached 6,934,146,340 verified choices and 317,903,540 misses. The [four logs for B](certificates/B) are now available after the B28 rerun confirmed 564,542,253 visits and 2,067,448,063 verified responses. Running `python3 -B allB.py certificates/B/*.txt` reproduces the 27 representatives and 67,822,238,332 aggregate choices. These logs are for reconciliation only. The full computational proof uses the traversals, as described in [the reproduction notes](extra34.md#reproduction).

[Charging the links at groups of six](chargefive.md) improves the mixed-size bound to $(1-o(1))n^2/(140k+672)$. The proof uses the induced star obstruction to control the charges paid by destinations. A separate [conditional reduction on twelve](twins12.md) shows that specified initial responses in W suffice for R and the third center interruption. The checker reproduced 183 paths with 16 uses of the waiting rule. Both developments passed adversarial review. The next step is to remove the diagonal hypothesis by solving the four-vertex clique position L directly.

[Game L on twelve](twelveL.md) and therefore [R](twins12.md) are now won by Bob. The two-red-edge game with a subtraction of two on ten also follows. In the hard branch the withdrawal of a fresh pair in [the final ten](tenL.md) failed in exploratory searches on eight. Switching to 05 and postponing the choice of a target for up to three rounds gives a certificate. An independent adversarial review reproduced the 410 early red choices and 3,589,497 later replies and checked its use at both exits of the waiting rule. The other eight degree tests ended with 7,225,669 replies and 391,514 cache misses. The scripts include the short regeneration so the certificate need not be stored. Next try to eliminate the remaining third interruption by answering with 16 and following 01 by 07. The difficult continuation is 67.

[Both replies to the third interruption](tenY.md) now work. On [16](y3.md) the move 67 after 01/07 resisted withdrawal using only vertices of low score. A different choice, 34, removes two positive vertices at once. The adaptive strategy on the ten survivors was found at depth six after shallower searches failed. The shorter [alternative 07](sevenY.md) uses a waiting rule, and four rounds suffice on the ten. The independent reader accepted both strategies and a separate reviewer checked the reductions and replay. Together with R this eliminates X as an assumption for twenty, leaving W and D. The next focus is the use of W in the interrupted marked game.

[The second interruption](y2.md) is settled. In both exceptional lines joining 3, 4 and withdrawing that pair gives [a ten-vertex finish](tenY2.md). Six rounds did not find the second policy, seven did. The isolated run verified 23,519,139 and 3,739,549 replies after commitment. An earlier run with different cache history gave another verified strategy for the first line. The proof uses the isolated run. [S and the path](other12.md) therefore hold without W, proving [P14, Z14, Q16, M18 and N16](marked14.md) with the earlier results. Adversarial review checked the two reductions, the two strategies and the larger-order dependencies. The combined script was updated to include all four new checks. Next try to extend the entire chain by two vertices or use the known openings and a diamond on twelve.

[Five red edges forming a diamond on twelve](diamond12.md) now give a ceiling of three off one covered pair when Bob moves next. Withdrawing immediately would fail the uniform degree test. A fixed pairing of the spokes failed on several assignments. Choosing the replies and the later withdrawal together, allowing a single remaining spoke into the pair to be split with a surviving spoke, led to 180 sufficient tasks. The scripts verified all 180 with 107,680,392 checked red choices. Independent review repeated both programs and checked the deductions for four edges and the two late lines on twenty. The 16/12 branch is covered. The outstanding opening is 46.

[Alternating two centers](doublecenter.md) settles the three residual games A, B and C on twelve arising from the higher interruptions. Directly withdrawing the two centers failed when the new leaf was at the wrong center. Passing the extra leaf to the other center increases the number of common leaves, leading to a finite family. Two independent reviews checked the reductions. Both invocations of the generation and verification script (2 and C together, then 3 through 8) passed, including 114,611,251 later replies in case 2. Next finish the ceiling of three with a center, one red edge and the free crossings after a withdrawal before using the marked sixteen.

[Bob wins on twenty](win20.md). A fresh spoke at the mark and a [new reduction on sixteen](mark16.md) reduce the proof to [two interruptions on fourteen](center14.md). The previous approach stalled on the fifth-round 46 branch. In the new approach fixing the two free links as one split loses information when the two red leaf edges meet. Instead, keep them playable and require no blue incidence at their common outside endpoint. This gives [seven tests](mobile.md) with 104,561,295 checked red choices. If neither endpoint of a link is touched, withdrawing 26 before consuming the links reaches the five-hole theorem. The [seven-spoke check](hseven.md) covers a later interruption. Independent adversarial review identified a count of five occupied spokes that should be six when Alice and Bob both move at 0. The leaves are then intact. The proof now applies the corresponding rule and the reviewer confirmed the correction. The proof groups and their earlier dependencies have passed in separate runs. Use `sh check20.sh`. The next unclassified order is 21. A general extension would need a way to control the survivors without relying on fixed degree ceilings.

[The commitment obstruction now applies to all bounded group sizes](growinglog.md). A weaker separation already [fails in groups of eight](eightgap.md). A [test on four retained vertices per group](fouractive.md), [internal finishes](eightfinish.md) and control of the [third margin](thirdmargin.md) give the extension to eight. [Discrete convexity](fixedblocks.md) controls every fixed multiple of four. [Setting pairs aside permanently](broadgroups.md) and a temporary pair reduce the tournament length to $O(b\log b)$ for group size $b$. With $s=o(\log n/\log\log n)$ and $k\le n^{1-\eta}$ this gives a delay of at least $n^{2-o(1)}/(k+1)$ moves for a winning strategy promising a nonpositive sum on each group of size at most $s$, leaving at most $k$ vertices outside. Two reviewers checked the arguments. The updated `sh checkgroups.sh` passed including the three crossings, the negative test and the illustrative retirement runs. A possible next improvement is to reduce the number of groups consumed in preparing a single winner. This restriction on strategies does not decide the unrestricted game.

[The proof for twenty and the general commitment obstruction](SUBMISSION24.md) were submitted together as partial results on (iii) on 23 December. Erdős Problem a Day acknowledged receipt under [wv5a5f](https://erdosproblemaday.com/submission/wv5a5f). This is a queue receipt. The public archive at edc5310 matched all 1,045 local files. The tables passed in that copy. The four subsequent Markdown changes in 2815037 clarified one sentence and fixed mathematical rendering. The corresponding anonymous downloads matched and the formulas in the new notes passed the GitHub rendering check.

[The individual peak guarantees agree at almost all orders](singlepeak.md). Removing both ends of the first edge transfers a first-player guarantee on $n$ to a second-player guarantee one higher on $n+2$. The potential estimate and a telescoping sum then bound the exceptional orders. [A late switch](latepeak.md) lets Bob force any hypothetically winning Alice strategy to leave the comparison threshold undecided through $r(n)=o(\sqrt{n/\log n})$ red moves at almost all orders. This uses one common history of that strategy. The even version removes the red support and the odd version needs only a cover with red degrees at most one outside it. Both arguments passed two independent reviews. The early idea to compare the two maxima solely via individual guarantees fails because a strict win could have different thresholds against different defensive choices. Next examine simultaneous upper and lower guarantees. The new order twenty table and limit groups also passed from the downloaded archive.

[The single-objective agreement extends to a bound on the loss](marginpeak.md). For margin one the high continuation in the corresponding two-play argument gives exactly a one-degree victory. A separate [convex terminal penalty](walkpeaks.md) based on Beck's variance method guarantees a positive fraction above any signed threshold $t\sqrt D$ for $0<t<t_*\simeq0.31591$ in sufficiently large regular degree $D$. An earlier attempt froze individual peaks, losing one point per previously protected vertex. [The quartic potential](quartic.md) instead controls large scores of both signs simultaneously, forcing linearly many pairs in any end-of-play cover above a small ceiling. Both proofs are analytic. The normal calculation and discrete recursions in `walkpeaks.py` serve as checks. Two reviews confirmed the random-walk penalty and its threshold within the stated class, including the treatment of unmatched moves. Separate reviews covered the quartic and the margin-one transfer. Neither result compares the two extreme scores without an allowed loss. The next issue is whether the separation of possible winning degrees persists whenever Alice delays choosing a threshold.

[Individual ceilings require slack](lasting.md), even if Bob need not bound other vertices. Combined with the induced tree method, this gives [a quadratic delay for declaring pairs and ceilings together](ceilingpairs.md). For ceiling three and all pair sums nonpositive the lower bound is $(1-o(1))n^2/32$ moves. Assigning a sublinear budget of positive margins only at the end gives the same leading coefficient. A first argument with just untouched pairs lost a factor. Attacking a tree from its leaves charges each departure to a positive pair even if Bob is allowed to move the margins. The two reviews included the additional local test when each pair can instead choose two ceiling bounds. That disjunction currently yields a per-position restriction only.

[The simultaneous lower bounds](bothpeaks.md) admit a transfer exchanging roles on adding two vertices. Exact splits matter because extra moves could decrease the other player's degree. The two-sided potential then bounds the number of exceptions. [After a triangle](neighborpeaks.md), the sum of two coupled score vectors is at most four at one vertex and nonpositive elsewhere. This forces two consecutive winning degrees for the same hypothetical Alice strategy. If both maxima remain at that vertex in the coupled plays, exchanging the last two moves in one of them supplies the missing degree. Two reviewers checked this exchange, including the case with only two edges left and a prescribed first reply. The [guide](peaks.md) separates these necessary conditions from the results on individual guarantees. Next try to force a contradiction by joining two plays with incompatible peak locations.

[In X](extra34.md), red 18 wins against blue 27 and by symmetry against 29. The separate traversal for 27 added 1,435,513,408 visits and 5,648,582,043 blue choices. A reviewer checked the completed trace, code and symmetry without rerunning the long verification. This leaves 22 of 35 initial choices in X. The next representative is 35. These are auxiliary branches of the earlier opening for sixteen.

[The results on attainable maximum degrees and threshold choices](SUBMISSION25.md) were submitted together on 23 December as partial results on (iii). The site acknowledged receipt as [xw4fd9](https://erdosproblemaday.com/submission/xw4fd9). The archive from 5b209dc matched all 1,057 tracked files and the supplementary `walkpeaks.py` checks passed in that copy. The form receipt puts the work in the review queue.

[The last high-center position on thirteen](sixlow.md) has a blue win. An immediate withdrawal of two negative leaves in $U_6$ only gives sum minus four, which need not cover the center's four. Bob first plays up to four rounds within those six leaves to reach a withdrawal at minus six. He tests the ceiling on the ten survivors before choosing the pair. Two independent reviews and a local rerun reproduced the 45,667,855 checked replies and 6,105,048 misses. The next step is to allow interruptions before the sixth pair of spokes, starting at $U_5$.

[The gap of five](gapfive.md) is forbidden after an Alice win at $m\equiv1\pmod4$, $m\ge5$. The strict core victory then supplies a signed score of at most minus four. This permits a ceiling of three at a lone exterior vertex. The earlier [odd-gap obstruction](gapodd.md) prevents this method with ceiling two. One exterior pair is split first, preserving one optional edge at the remaining vertex. A second pair can wait until two further active red moves are known. The two reviews checked all branches and the script verified 783, 4,355 and 14,399 placements at the first three orders. This excludes some pairs of Alice wins without changing the lower density three quarters. The next test is a gap of seven.

[The exterior peak argument](peaklinks.md) at deficiency two now uses a prescribed link in the common coloring and [local incidence games](fourlocal.md) with [separated low slacks](isolow.md). Under the additional exterior slack hypothesis, if the positive score sum is only three, all three units are on distinct vertices having one link to the deficient trees each. [Independence](peakfree.md) and [pairwise distance two](peaknear.md) are necessary. If a pair has [just one common neighbor](peakunique.md), two paths of length two must occur in a set tight for the original exterior assignment. The six arguments received separate adversarial review. This approach has not yet given an upper bound on the positive score sum. The two-tree case without extra slack and the single vertex of slack minus two remain open. Next test whether the graph of responses of the two second-player strategies can have a mutual reply in a smallest exception.

[In C after 08 18](after89.md), Alice wins against 15 by playing 89. The separate traversal verified 1,082,488,973 visits and 3,830,146,417 blue choices. Independent review reconstructed all 31 next blue choices and checked the trace and verifier settings. This leaves 14 and 17 of the 33 legal replies to 18. A proposed move for 14 without a completed verification does not count.

[The early excess bound](earlypeaks.md) removes high-incidence vertices from an exponential potential. It charges any uncounted blue move either to the eventual small set of removed vertices or to an immediate red reply. At the declaration we separate the crossing moves from the remaining dense board, reversing the sign of the convex penalty there to force blue peaks outside Bob's set. The parity choice preserves alternation on that board. Two independent reviews checked both this proof and the weighted version with distinct continuations. Bounding the loss on every outside vertex by the size of the set limits this approach to sets of order $\sqrt n$. The next step is to bound the total loss over the outside vertices and allow larger sets.

[The possible-maximizer obstruction now covers every set of size $o(n/\log n)$](crosspeaks.md) through the same deadline. Trying to cap both sides of the crossing graph vertex by vertex left too much loss. Instead combine a quadratic on the rows with a function of bounded derivative on the columns. The approximate choice of the largest active row controls each row separately by backward averaging. The combined potential bounds the sum of absolute changes in the columns. This suffices because the reversed penalty produces a positive fraction of blue peaks. Two independent reviews checked the estimates and exact scheduling on the three boards, including all parities. The next direction is an analogous estimate when the set of rows can grow during the early part of the game.

[The fifth spoke round](sixplus.md) in the high-center game on thirteen is reduced to one type of interruption, a red move from a positive to a negative. The separate reader checked 1,064 records, 3,002 red choices and 54,562,971 subsequent replies. [Protecting seven leaves](sevenbound.md) excludes any plan for the remaining thirty equivalent moves that concedes the last spoke and requires minus four at one of seven prescribed leaves. The direct recursion covered 792 sets. Both proofs were reviewed independently and both programs rerun locally. Next try keeping the last spoke available, or withdraw a different pair after lowering the center to two.

[The time-dependent upper bound](movingpeaks.md) uses two separate balances. The first places vertices into the high set and limits their excess from moves with at most one high endpoint. The second needed a correction for edges newly available between high vertices. Allow the red choice to touch a single high vertex too, charging the missing weight of a newly promoted endpoint to its initial unit. The original expression for the average bound on the top $j$ rows was too small for large $j$. Adding a constant term to every bound fixes the induction. Two reviewers checked the corrected proof including the change to $\log(4+t)$ and the version for either color. The rational checks passed on 1,890 paths and 36 examples.

[The lower estimate](clocklower.md) simulates play on a small clique. Red moves crossing the cut might reduce positive scores but also pay into the total excess. An initial proof using the linear fraction of large scores gave only a small asymptotic coefficient. The quartic estimate on the actual prefix gives $t^{1/4}/16$ for every prescribed time. Independent review checked the two small terminal cases and constants. It remains to compare the two maxima in the same play. The next step is a lower estimate holding simultaneously at all times.

[The gap of five cannot be iterated in the same form](markedodd.md). With an initial mark of two a matching opening prevents a commitment to nonpositive pairs, one unpaired exterior vertex and core adjustments at most one. Even keeping the special move playable with an initial mark of one cannot handle every target size. For an even number of remaining exterior pairs and ceiling three the parity obstruction still applies. Independent review checked the two counts and the possible extra neutral row. Next allow a delayed choice of pairs based on the play inside the core.

[A minimum exception to the residual classification](sparelength.md) has no mutual first reply. At least $(r-1)/5$ rounds must elapse before two prefixes in the opposed strategies have the same colors on the same edges. The estimate uses the contraction of untouched degree-two vertices and has a variant depending on deficiency. A separate reader checked the argument. Longer cycles of replies remain possible.

[A single strategy now gives a lower bound at every turn](allclock.md). Fixing the small clique in advance risked having red spoil a later stage. Instead choose each new group among the unused vertices with smallest deficits, doubling its size. Any attack on earlier peaks increases the sum of the new scores. After the last stage Bob can protect the sum on a fixed positive set. Independent review checked the two endgames, the group size inequalities, the simulation of missing edges and the constants. The four games in `allclock.py` each checked 12,488 turns. The result bounds one maximum at each time. Comparing it to the opposite maximum in the same game is still necessary.

[The time estimates, delayed declarations and transfer by five](SUBMISSION26.md) were submitted together as partial results on (iii) on 23 December. Erdős Problem a Day acknowledged receipt under [4xv7mx](https://erdosproblemaday.com/submission/4xv7mx). This is a queue receipt. The public archive at fe884c2 matched all 1,083 tracked files and all three illustrative programs passed there. The only change for 1840dab moved a formula outside a Markdown link. The corrected file matched the anonymous download and the formulas passed the rendering check. Next investigate whether one can force incompatible extreme vertices by coupling several continuations of a putative winning strategy.

[The compulsory sweeps](singlepressure.md) at a single vertex of score minus four give a universal obstruction to [an exterior test](singlefinish.md) when every other demanded vertex retains slack at least two after deleting the star. Counting immediate credits alone only bounded the number of demanded neighbors. The waiting rule also counts heads after a saving and works even when no demanded vertex touches the star. The proof includes the one deficient board splitting at a bridge. Independent review covered both notes. Next try to force the same contradiction when the test fails by following a red offensive strategy on the exterior.

[Keeping the last spoke playable](minseven.md) changes the answer for exactly one set of seven candidates after the mixed interruption. It consists of all six negative leaves and the fresh leaf. All 21 openings inside the set permit a final score at most minus four somewhere in it. The 45 other openings fail. Two reviewers checked the classification. Our rerun of `minseven.cpp` gave 975,754 blue choices in the floor tests and 2,838,765 visits in the forced descent. The next step is to bound the maximum simultaneously, since the low leaf alone need not suffice.

[Projecting the offensive strategy](singlepair.md) after the first red departure lets us use the failure of the exterior test. The difficulty at an endpoint of the omitted edge is resolved by synchronizing the next two spokes. In particular there must be a demand of at least two outside the star. [The distance argument](singledistance.md) gives sixteen as a lower bound for two scores of two in the positive graph after a sweep. Both notes received adversarial review. Next investigate exterior vertices of score one and large demand.

[The exact delay in the seven-leaf game](minclock.md) is six rounds after an opening at two untouched negatives, seven for the other three internal types. A model allowing unlimited red singles suffices for the upper bounds but could give spurious delaying strategies. Instead count all 66 choices by their true effects on the seven leaves. Two reviews and our rerun reproduced the 50,953 stored positions and 1,052,467 blue choices with replies in `minclock.cpp`. These are bounds after completed blue-red rounds. The other five leaf scores do not enter this objective.

[The intersection of attainable tight winning degrees](peakintersection.md) is nonempty for any two prescribed histories of winning strategies ending with red as long as each red graph is a matching or has at most two edges. Pairing one free move in each game resolves the case of different types of first blue reply. An adversarial reader checked the mirroring and the handling of the shorter history. Pairwise intersection gives a common threshold for the intervals, but it does not by itself give a degree in every set. The next step is to bound the range of degrees in the intersection using choices of the blue replies.

[Four neighbors of a score of minus four](singlelinks.md) must be positive under the exterior slack assumption. The proof projects a strict strategy after the sweep and plays it as first player while holding the negative score. Independent review covered the projection and the counts when the first move is prescribed. Next try to omit a linked score of two from the exterior test.

[The threshold for winning at the center of an initial star](starrace.md) has relative uncertainty tending to zero, measured using $D_n=2a_n-(n-1)$ from the one-maximum game. Keeping all leaves in a single simulation would pay twice the largest old blue degree off the center. Instead protect the center and one other vertex, set aside the other high-degree leaves and run the cap on the remaining clique. Two reviews checked the simulation with prior moves, the pair exception, parity and constants. The lower side only rules out a win at that center. The next step is to quantify the cost of switching centers.

[The intersection test through five moves](secondintersection.md) pairs unpaid moves on opposite boards to control the common degree. The remaining candidates for disjoint sets require a red star against a star or a triangle with two disjoint blue edges outside it. A reviewer and our independent run of `peakintersection.py` checked 2,523 alignments for linear forests and 130 pairs of other types. It remains to rule out or realize the exceptions.

[A shortest path through the exterior](singlegeo.md) rules out three unlinked vertices of score two in the single-vertex case. [The three-arm argument](singletripod.md) improves the necessary count to six. An enlarged set captures exterior charges which would otherwise obstruct Hall. Forcing a response at each sender works because the three arms are pairwise geodesic. Both proofs were reviewed. For larger trees the obstacle is that a short route through a neutral vertex need not support propagation without a third incoming arm. The next step is to treat more than one neutral vertex within a tree.

[The mixed branch after 57](mixedstart.md) now has a strategy for the comparison on 3,915 of 4,095 ordered red continuations of length two. The move 01 leaves 65 choices. With a fresh negative 2 and a choice of labels 0 and 1 depending on the reply, taking 02 leaves 63 choices. Only successive contacts at 1 then 0 still need an argument. The low-leaf attack alone gave no simultaneous ceiling. Two readers reviewed the replacement using a withdrawal of three vertices, and the 43 tests on the nine others passed locally with 10,602,859 verified replies. Next consider switching the second blue choice after the contact with 1.

[Projecting the comparison](peakprojection.md) gives an exact winner above the single-maximum threshold with error at most $2\lfloor\sqrt{2t}\rfloor+1$ after $t$ moves. Below that threshold by a comparable amount no small list suffices for a witness. One cannot read the winner from the two labeled degree vectors even at a very early stage. A [switch on four vertices](switchpeaks.md) proves this for all sufficiently large orders. Two readers checked the cap, splits, parities, switch and projected comparisons. The next test asks for the same two legal choices in both positions, with opposite compulsory moves.

[The flow argument for a star](sharpenstar.md) reduces the error in the sufficient threshold to $\sqrt{2k}+7$. [The same reservations](flowprojection.md) sharpen the general high-lead projection to error $(1+o(1))\sqrt t$ in the sublinear regime, with the asymptotic statement read for any fixed coefficient greater than one. [Below the threshold](lowprojection.md) one can use the local growth of the single-maximum value for almost every order. Reviews checked the minimization, capacities and exceptional-order estimate. A remaining loss comes from treating all edges across a cut as hostile at one end. Next seek simultaneous control on both sides.

[The compulsory switch](forcedswitch.md) leaves both winning candidates available on both boards but reverses which one is forced. The construction works for either player. A replay of `forcedswitch.py`, including the example on 16,384 vertices, and two independent reviews verified the offset test for ties, all first-move classes and the common label constraints. A policy based on a fixed ranking for each degree vector is insufficient for arbitrary subgames. The next question is how much information about the free graph is required.

[The third response](third03.md) in the order-21 mixed branch, the edge 03, leaves only 22 of 4,941 continuations in its nine-by-nine set of contacts. Both readers and our own replay of `third03.py` checked the cases. Continue with 77 and the next red at 7, and with 34 and the next red at 0.

[The two adjacent groups](singledouble.md) raise the necessary count in the single-vertex case to seven. The more direct [last four moves](noleaves.md) exclude leaves from every critical position of four or more edges, hence exclude this entire case under the additional slack assumption. Review checked the altered order and the existence of light outcomes following the very same strict strategy. Continue with the last six moves, and with an opposition of the two strategies when one holds a spare.

[The repeated red moves at 7](third7.md) are settled by following the red moves there until a departure. Two independent reviews and the local C++ rerun counted 33,919,881 verified replies to the fixed tests. In the mixed branch the only remaining type is 57/01 13/02 04/03 with a red move at 0. The untouched last spoke may still matter.

[Opposing last rounds](nobluezero.md) show that both $U_i$ and $W_i$ are positive at each active vertex when at least six edges remain. One must compare the last two red moves in the actual game with those in the simulation. The blue moves need not agree in order, even after recycling the first blue. Independent review confirmed the exchanges. This handles arbitrarily negative scores at the extreme of their possible range. The [six-edge check](lastsix.md) separately finds only 32 surviving histories in its range. Our rerun and independent review reproduced their structure. Next try extending the opposition argument to vertices with exactly one blue required for neutrality.

[The layered potential](layerpeaks.md) bounds every blue excess on a bipartite graph with $h$ rows and $q$ columns by $(2+8\sqrt{hH_h})(1+\lfloor\log_2 q\rfloor)$. Each layer can pay a row using an earlier column. This keeps the eligibility condition decreasing under promotions. [The resulting projection](layerprojection.md) gives cube-root errors up to logarithmic and retained-set terms at every order, avoiding the earlier exceptional set. Independent reviews checked the layers and the bound under addition of edges. [Guide](prefixes.md). Next check the public snapshot and investigate whether the cost linear in the number of retained vertices can be reduced.

At 13:11 UTC on 23 December [the submission on projections and compulsory moves](SUBMISSION27.md) was acknowledged as [yjdak6](https://erdosproblemaday.com/submission/yjdak6) by the form and by email, pending a verdict. The [working report](https://erdosproblemaday.com/report/778) and searches for later work on the maximum-degree game and discrepancy did not locate a general resolution. The public snapshot is `3c886a0c4ef493c3f20642f4eb7b28c7cd31b905`. All 1,120 files of the earlier archive `e020b4f` matched and all three submitted Python checks passed there, as did `third03.py`. The three rendering changes were compared with the public files and the equations checked again. The comparison for all orders is still the target. Next seek stronger comparisons between the last moves of opposing strategies and treat the last type in the order-21 mixed branch.

[The extended chase at 0](third0.md) covers 05, 07 and the four fresh choices in the last case 34 on the twelve leaves. Only 06 remains after 03. Both reviews and the local replay of `third0.cpp` checked the departures, including the cost of the last single. The local run recorded 18,383 departures, 78,104,200 replies and 7,651,560 cache misses. We are also testing a change before 06 is available, closing the blue triangle with 12 in place of 03. This forces a reply at 2 or gives a low leaf, but the ceiling must still be checked.

[With an extra blue](oppose6.md) and [with an extra red](oppred6.md), the last six moves in Bob's strict strategy contain either a complete bipartite graph with parts two and three or a diamond. This gives a four-cycle in every critical graph with at least six moves. The common moves argument must allow the extra to change during the last three rounds. Review and independent reruns gave 347 and 1,094 passing combinations, respectively, both with 57 distinct passing strict histories in the enumerators. Next extend the analysis one round back under the assumption that there is no triangle.

[In C after 08 18](after89.md), Alice wins against 14 by taking 89. The second verification traversal in the group C081813 C081814 added 989,121,033 visits and 3,551,020,020 blue choices to the earlier totals. An independent reader checked the source against the instrumented build, the five relevant edges, the new state and the cumulative difference. Two long runs that were repeating the verified cases 14 and 15 were stopped. The distinct search against 17 continues. This is now the sole remaining reply to 18.

[The two-board induction](linked.md) establishes the critical classification for all sizes. The conjecture for a single board did not itself propagate after two moves. Keeping track of an exchanged edge gives exactly two forms in the stronger assertion, one with an extra edge between noncenters. This second form disappears when the two boards agree. Two adversarial readers checked the projections and the small induction and the local run of `python3 -B linked.py` reproduced all counts including 2,551, 3,519, 2,372 and 26 distinct minimax inputs. This resolves [case II](twoactive.md#the-family-and-its-application) for the remaining parity. Next handle red $vy$ in [case III](thirdcore.md) when few ordinary rows remain fresh.

[The $vy$ transition](freshvy.md) now works with only two fresh rows left. Two open positive centers can be paired separately at each exterior vertex. With a single open negative [a finite calculation](oneopen.md) gives 36, 21 and 42 tests. The one exceptional position requires keeping the two columns when Alice answers inside the core. All ten new continuations pass. The independent review and local run agree. Next use a change of special row on $qz$ to keep the exterior sum at $p$ from falling too far.

[Bob wins the fifth spoke round](third07.md) in the marked fifteen via 04/07 instead of 04/03. The attempt to settle 06 after 03 led to five low vertices with a second high score still uncontrolled. The new move keeps 03 available. An independent enumerator found 48,561 labeled histories and all 6,423 required representatives. The independent reader and local replay both gave 61,726,691 replies and 6,819,338 misses. This closes $U_5$ for the reduction towards 21. The next interruptions are at $U_4$.

[Changing the special row](shiftgate.md) controls $J=t+a+b$ while rows remain untouched. At a red $qz$ with negative $t$, play $qy$ and exchange the names of $p,q$ and of $y,z$. The score at the new $p$ is $-1-t$. A direct split instead can allow a very negative $t$ followed by a run of red moves at $p$ that defeats the independent exterior test. [Nine crossing tests](threegate.md) and [the last two core edges](beforegate.md) cover the transitions needed to reach just one remaining position with no fresh row. Reviewed independently. Next compare the possible core graphs there by restoring two edges at a time.

[Induction at the final exterior position](lastgate.md) settles the last case. The first attempt to split both exceptional rows left two classes with no verified continuation. In a noncritical core a losing $T$ would instead have to begin with red play inside. Undoing this round restricts the larger graph to two explicit families. The same induction applies to $X,Y$, testing 352 extensions of twelve small cases for $X$ and changing the reply one move earlier on those cases. Three adversarial readers checked the induction. The tests visit 330 and 966 inputs in the two families, leaving ten and two for $X$ respectively. All twelve earlier positions pass, as do all the extensions. [The resulting theorem](gapall.md) rules out any two Alice wins less than four orders apart from three onward. It leaves the general winner open. Run `sh checkgap.sh`. Next verify the repository snapshot and test the possibility of a further gap using interleaving, in view of [the obstruction to an independent transfer](fourmax.md).

At 14:06 UTC on 23 December [the complete transfer by three and the fifth spoke round](SUBMISSION28.md) were submitted as partial results for 778(iii). The form and email confirmed [c7w2e4](https://erdosproblemaday.com/submission/c7w2e4). The public archive at `390c063d8bc1d932014dc1a7b676ba6dc81f2b27` matched all 1,147 files. Both `sh checkgap.sh` and the independent `third07.cpp` reader passed there. The latter again gave 61,726,691 replies and 6,819,338 misses. A fresh check of the [working report](https://erdosproblemaday.com/report/778) and related literature located no general solution. There is no verdict on this submission yet. Next compare two strict strategies in the same game with opposite colors on the opening edge. In the gap-four approach the outstanding difficulty is playing an extra core edge in time while also controlling the four exterior scores.

[In X after 35 or 45](extra34.md), red 18 wins. The completed verification at 35 added 1,816,514,417 visits and 6,976,675,896 blue choices. A separate review checked the source against the timed executable, the cumulative counts and both swaps preserving X. This excludes 15 of 35 initial moves. The new proposal 16 after 36 still needs its separate audit. These auxiliary questions about the triangle have no bearing on the proof for order sixteen.

[Two positive leaves in the fourth spoke round](fourPP.md) are settled, including [both remaining cases](finishPP.md). A direct third spoke at 0 is unnecessary with both other negatives touched. Play 12 instead, and choose the next negative target in response to Alice. In the repeated contact case Bob has to prevent 8 from exceeding four. Two adversarial checks and a clean local run confirmed 62,792,683 and 127,152,412 fixed responses in the respective readers, the latter with 2,157 decisions across 42,937 histories. This is a branch in the marked fifteen for order twenty-one. Next address the mixed interruption and try a reduction that moves one extra spoke before choosing the target.

A direct projection to the two endpoints of a blue edge after Alice's opening runs into a turn problem. Granting the singleton to the winning strategy lets it open the smaller clique, so its strict guarantee cannot simply be used as a second-player guarantee. We are testing two distinct opening types at a hypothetical least counterexample and tracking when a reorder of the red moves avoids this problem.

[Opposite signs at the fourth round](fourmix.md) and [the two final exceptions](finishmix.md) now give a complete strategy after red 48, including both orders of the third negative contact. For three unmatched crossings use one in a split with a core edge. Treating every such crossing as red at the surviving ends overspends the extra allowance. Independent reviews checked the relabelings, the splits and the exceptional histories. On rerunning the three readers, the numbers of fixed red choices were 77,645,246 in `fourmix.cpp`, 93,383,919 in `boostmix.cpp` and 56,991,692 in `finishmix.cpp`. The next cases at this stage are an interruption joining a fresh leaf to a positive leaf and one joining two fresh leaves. An initial search over 623 representative positions at the preceding stage gave 297 inconclusive tests with a small search budget. Those are not certified losses.

[Sequential play on a fixed exterior](columnheat.md) has a deterministic iteration. The sign of the first unbalanced magnitude gives eventual strict comparison after a bounded delay, but can change from blue to red. [A second array](columnexact.md) gives the precise comparison at every horizon. The local run of `python3 -B columncheck.py` agreed on 18,303 finite comparisons. The proofs were independently reviewed, including the boundary entries for nonzero total. This does not imply a defense if Alice can leave several rows open. [For interleaved rows](columnmix.md) an allocation of first moves in proportion to deficits yields an exact criterion for sufficiently many rows when the sum is nonnegative. It replaces a longer inductive approach in which the obstacle was a late change of response. A separate reader checked the case of one label with only one available link. Next test how far the criterion can be used without knowing the total and the parity of the scores at the start of these rows.

[In X after 36](extra34.md), red 16 passed the separate verification with 696,361,946 further visits and 2,688,259,664 blue choices. An independent reader checked the source, totals and swap giving 46. This excludes 17 of 35 initial choices. The next representative is 37.

[The exact exterior test](exactpairs.md) traces the obstruction for a balanced core to the parity of the free edge types. [Delaying the choice of pairs](latepairs.md) does not change it given enough fresh rows. [The same necessity](reserve.md) holds with more rows even if Bob only compares the two exterior extremes, or just needs to win the full game with a nonpositive contribution in each row for short histories. Early play in the core is covered by a simulated outside move. Rounding down the score at every label would lose the conclusion for a small positive total. Instead the eventual leader gets the first singleton and its allowance changes sign. Two independent readers checked this transition and the simulated play. The final potential estimate passed a further check.

The [shorter interleaving bound](columnbatch.md) uses all columns where the candidate was played in the first round, including columns opened in red there. The exact gap between the rules on $(1-k,1,\ldots,1)$ is permanent sequential protection against a loss in $k/2$ interleaved rows. Local tests gave 8,062 and 19,978 distinct positions in the two rules. [Arbitrary real scores](interlace.md) admit an eventual exact value by a separate argument that pays every demand but one before returning to the partially played rows. Both proofs were read adversarially.

[The incident reply](descent.md) suffices whenever the disjoint reply works and Bob wins four orders below. Reordering two reds gives two possible second moves at any least counterexample above three. [A simultaneous-strategy classification](polefour.md) identifies the first obstruction with two marked endpoints of a free edge. Both arguments passed independent checks. Next allow a row of score two in the exterior criterion and seek ways of connecting the two opening types without assuming row guarantees.

[All 69 choices in the fourth round](u4.md) are now covered. [The last two types](endfresh.md) use 18 boards on nine vertices and four further families of histories. On the repeated leaf in the case of two fresh vertices one must adapt the order of the last two threats. Two independent readings checked the transpositions, all 84 openings and the dependencies. My run of `sh checku4.sh fresh` gave 28,824,040 replies with 2,130,287 stored positions, followed by 170,956,773 replies with 12,637,385 misses. Next work on the four classes of interruptions at the third round.

[The residual test](forcedpairs.md) now applies to arbitrary color counts in the core. The first attempt was to answer every blue move in the reserve with the mate of its label. This lets Bob consume all the reserve before the comparison. Instead each such blue move is represented by a fictitious blue edge of the residual game. A displaced mark is transferred to a new edge at the same pair. When this is impossible, that pair's simulated sum is already final and even, so the first loss of a unit cannot spoil a positive sum. Two independent adversarial checks covered this step. [The strengthened threshold](forcedpairs.md#a-threshold-independent-of-the-number-of-unplayed-residual-links) counts departures via the exterior sum and bounds the remaining rows by twice the red excess in the core. A second reading checked the improvement. The [single-pair values](reserveneg.md) also have an elementary formula and [the argument for arbitrary real scores](interlace.md) now uses simultaneous openings in the last batch, reducing the bound to $6kM+k+4$.

[With a blue lead of one](oneexcess.md), allowing a total positive row score of two still fails for every history when the exterior size is a multiple of four and there are enough fresh rows. Under a matching of red edges, one exceptional path and a union of isolated fours characterize success for even exterior size. The proof passed an independent reading including the six-vertex example. Next classify the smaller test after cancelling parallel moves and see whether the positive allowance admits a reduction without the matching assumption.

[Reducing parallel moves](forcedpairs.md#bounding-the-remaining-game-in-terms-of-the-excess-alone) leaves at most $3w$ vertices and $2w^2+w$ moves per pairing. There is a direct test at $w=1$ and one round of lookahead suffices at $w=2$. An independent review and a rerun of `python3 -B pairkernel.py` found 49 wins for Bob among 69 representatives at $w=2$.

The [external review](https://erdosproblemaday.com/submission/vqh3bh) verified the three delay bounds as submitted, including the coefficient 196 for mixed groups. It did not cover the stronger 140 or position B. Four more reviews are partial. The [separation review](https://erdosproblemaday.com/submission/c7w2e4) states that Alejandro Perez-Valseca submitted his own proof at 07:11 UTC, earlier than our 14:06 submission. His [formal project](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/README.md) credits our earlier step for three residues. I found his stronger maximum-degree conclusion on checking the reviews. Next apply that result at the missing residue of the five-step transfer and test the possibility of seven.

[The transfer by five](gapfive.md) now holds at every odd starting order at least three. In the new residue it combines our earlier exterior strategy with [Perez-Valseca's strict-height theorem](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/Star/Sharp.lean#L36-L40). The inequality $2D\ge m+2$ at odd $m$ forces the even signed excess to be at least four. I checked the statement and referenced project, without rebuilding Lean locally. Two adversarial readings confirmed all opening cases and parity conditions. The expanded run of `python3 -B gapfive.py` verified 783, 2,024, 4,355, 8,280, 14,399 and 23,408 histories. At seven, a matching appears to force an isolated four in the outside board if Bob uses three pairs and one bounded vertex. Test whether Bob can ensure such a position even after the first two blue replies.

At the reviewer's suggestion [a standalone exposition](vqh3bh.md) now separates the three delay bounds from all material on finite orders. It includes the source of the crossing check. An independent reader checked the manuscript and I extracted, compiled and ran its own appendix. The output was `verified 54 10914847`. This is a new presentation of the results reviewed in [vqh3bh](https://erdosproblemaday.com/submission/vqh3bh).

[Review package](REVIEW29.md) for the extension by five and the fixed-pair reduction. The public archive at `a247dba` matched all 1,181 files. Reruns of `gapfive.py`, `pairkernel.py`, `columnbatch.py` and `columncheck.py` passed there. The fourth-round checks passed in the previous public snapshot at `9417ab4` with identical executable inputs. GitHub math checks passed, including 233 formulas in the standalone exposition. The form declined the submission because of its daily intake cap. There was no receipt. The offered alternate channel is email.

[The matching obstruction](gapmatching.md) covers every odd number $h\ge3$ of exterior pairs and one extra vertex capped at three. Early experiments with only three pairs suggested enumerating all $h+2$ rounds. In fact only the first four are needed, since a component with an early blue requires two early reds. An independent adversarial reading and a rerun of `python3 -B gapmatching.py` confirmed 6,912, 21,888, 72,576 and 114,048 candidate histories. No candidate survives. For [even $h$ at odd core orders](gapmatcheven.md), an independently reviewed construction completes the plan against any matching before commitment. The next test is a first interruption of the matching on adding nine vertices.

In the third spoke round on thirteen, the attempt to answer 39/01 19/02 09 with 12 can leave vertex 9 at five. Replying with 29 instead gives a short proposed strategy with 1,588 distinct endings in the preliminary search. The fixed-ceiling test left 39 inconclusive. Allowing all thirteen vertices in that test still failed its necessary inequalities on these endings. Next try changing a blue move just before the repeated contacts at the next high vertex.

[Two marks with their pending special moves](twomarked.md) rule out an independent continuation after fixing both initial pairs. For $r$ remaining pairs and $m\ge2r+6$, at most one red endpoint needs to be repeated relative to the original opening. The same counting rules out three or more marks and complements [the even case](markedodd.md#keeping-the-special-move-playable) for one mark. Two adversarial checks covered the opening strategy and the cases where marks might be assigned outside the core. Next allow one of the proposed pairs to change at the first repeated red endpoint.

[The first two interruptions at the third spoke round](threebase.md) reduce to repeated contacts and a move at 0 after 39/01 12/03. The two short tests on nine and ten vertices used 30,003,733 checked replies and 2,867,132 misses. The repeated positive leaf in the 9A branch used 12,450,835 replies and 1,382,149 misses.

[After 39/01 19/02 09](deflect.md) take 29. The first strategy failed its ceiling tests when Alice accumulated new red edges at 4 or A. Hitting a high vertex sooner and varying the order of the last two blue threats reduced the unsolved endings to two. At those prefixes switching to 24 and 2A earlier completed the search. An independent adversarial review checked the two-sum game. The final replay of all three programs passed, including 6,779 positions visited and 79,370,824 fixed responses for this last case. The new red move tests in the 12 branch are still inconclusive. Next test an extra blue move to a fresh leaf at 0 before joining the other negative leaves.

[The exact row-allowance theorem](fullbonus.md) now covers any number $b\ge0$ of extra blue edges in the core. It characterizes simultaneous protection of the exterior comparison and a total of at most $2b$ in positive row scores. A direct argument for $b=1$ needed several patterns of exceptional rows. Canceling pairs of links at each label across all the initially positive rows leaves at most one move per label. This gives a shorter general proof. A first bound used a fresh trial after each interruption and was exponential in $b$. The new proof stops the internal phase at exterior sum $k+2b$ and uses the still clean openings. An adversarial reading covered the compressed induction and the improved threshold $t\ge L+k(17D+27k+173b+25)$. This is a result about two simultaneous requirements on the outside board. Next classify all matching histories meeting this test, then investigate the first failure of disjointness.

[The component structure](bonustrees.md) allows a contribution from a tree only via blue pairs supported on red links to the core. Under a matching the whole played exterior graph must consist of $b$ paths of length three and $(k-2b)/4$ isolated fours. This passed an independent reading. In the comparison of two games, insisting on perfect splits at the leaves already fails by [the column obstruction](columnlimit.md). Next allow some positive combined leaf scores and test whether the same two-copy comparison can be defeated under that relaxation.

[The three-contact reader](trireader.md) certifies 39 of 41 triangle types. The direct withdrawals left some histories untreated. Keeping one or two sums as live coordinates instead gives 540 further finishes. An independent review and our local replay checked 15,015 visits, 7,436 finishes and 78,279,511 replies. Together with [the first reduction](threebase.md) this completes the interruption at 9A. For 39 the two exceptions are 999 and AAA. The former can be bypassed [before forming the triangle](deflect.md). Next check 3A after the three contacts at A and handle the separate branch with a red edge 12.

[One repeated endpoint against the matching defense](deflectgap.md) defeats the opening 01/02 34/35 67/14 when there are four proposed pairs, a singleton and an odd core of size at least thirteen. Repetition at 1 alone leaves 16 successful boards under a fresh continuation. Their first blue can only be 15 or 48. A second change of play gives at most three replies and one last change defeats all three. Independent review, a sharper bound on the number of touched vertices and a second compilation confirmed all counts. Next allow Bob to change his first three replies too.

[The obstruction with four pairs](gapnine.md) now applies from the empty board for every odd $m\ge13$. A matching can be defended, but one repeated endpoint suffices to prevent every commitment with those four pairs, a singleton at three and a blue opening in the core. The first tree checked only through round seven, which missed commitments on the eighth round. After allowing a change of red move along the way, testing through round ten leaves 1,139 red prefixes and no immediate commitments. Two independent readings checked the enumeration. Our rerun of the final code reproduced all nine rows including 12,496 passing residual tests among 1,725,574 candidates. These passing candidates are against the fresh continuation, which the records replace exactly where necessary. Next try to eliminate isolated four-vertex components for larger even numbers of pairs.

[Two strict wins in the prescribed schedule](dualspokes.md) now allow every possible interleaving and local blue reply from the first move, for $m\ge512$ leaves. Requiring a two-two split in each column was an artificial restriction. The replacement uses the terminal demands on the two minima. One positive column can supply the other board's missing peak, and two suffice for both peaks. Treating every column but the initial one sequentially left failures in the last moves. Allowing free play with the initial column and the final two fresh ones resolves them. The double blue in odd exterior parity seemed to let Blue destroy a critical positive. Delaying the last red spoke permits all exterior transfers before Blue can choose a spare. A degree adjustment lemma preserves the already colored edges. Two adversarial readers checked the argument and reproduced the 12 roots, including one run with different tuple storage. This rules out a contradiction from this particular protocol with joint red control. Next investigate earlier exterior blue choices and comparisons that require two copies to follow one strategy.

[The three contacts at A](trireader.md) now follow by taking 3A after the blue triangle. The difficult continuations at 03 and 9A are both included. The new reader recovers the center from the total score of four to allow later blue spokes. Two reviews and our rerun confirmed 40 roots, 59,949 visits, 31,237 finishes and 99,503,105 fixed replies. The omitted 999 is already avoided earlier. This completes the 39 interruption except for 39/01 12/03 with a red at 0. Next investigate repeated attacks there and the four representatives 02, 04, 09 and 0A.

[The two-copy threshold drops to 41 leaves](fewerspokes.md) with the same finite computation. Pairing remaining moves by label handles either turn at the second positive. The main improvement uses [Tutte's factor theorem](https://faculty.tru.ca/smcguinness/gf_factorfinal.pdf#page=3) on the free ordinary graph. Its deficit before the component correction is at least $39/4$ whenever either test set is nonempty. The component count is at most six. Independent review checked the two boundary cases and the degree bounds. Next investigate departures from exterior copying while local moves remain.

[All even numbers of at least four pairs](gapevenall.md) reduce to the same 1,138 records when $m$ is odd and $m\ge2h+4$. [The structural argument](onepath.md) leaves at most four exceptional pairs. Direct deletion of the other components can leave a retained history with colors out of turn. Carrying the removed excess into the count of eligible blue moves repairs the chronology. Two reviewers checked the projection and the counting proof. Running `gapnine --all-even` with the same records produced 1,427 projections and 17,104 passes among 997,470 additional residual tests. None gives a new blue option. The original mode returned its old table. One repeated endpoint now defeats this route to every odd gap of at least seven. Next consider a singleton allowed to reach five, and whether stronger information from the inner game would permit it.

## Automated reviews on 23 December

The site [verified the unconditional order-sixteen result](https://erdosproblemaday.com/submission/bqfyx6) including all groups of `check16.sh win` and negative controls. The earlier order-sixteen reductions remain separate. [Order seventeen](https://erdosproblemaday.com/submission/sdsahj) ran successfully but needs an independent implementation of the coverage check. [Orders eighteen and nineteen](https://erdosproblemaday.com/submission/yajjvd) are partial. Eight of the order-nineteen searches failed with GCC and libstdc++. We reproduced all eight failures locally on GCC 13.4. The auxiliary `redT.cpp` also has a Linux linking issue. The records of the other partial reviews now specify the limits of each verdict. Next address the linker and tied moves, supply a separate table audit, and record a timed complete run of the [order-twenty check](https://erdosproblemaday.com/submission/wv5a5f) on the submitted revision.

[Spare choices during local play](fewerspokes.md#allowing-early-exterior-choices) still allow two strict wins under the stated schedule when the graph of early exterior openings has maximum degree $D$ and $m\ge12D+61$. Letting the special peaks grow with the number of leaves had left no room for many such choices. The pairing guarantee yields a bounded peak of 24 or 25 instead. A reviewer checked the turn sequence, the degree budget for transfers and both endpoint inequalities. Next investigate when the early exterior choices can have very large degree at a few leaves.

[Auxiliary Linux link fix](SUBMISSION15.md). The inherited tables in `redT.cpp` used 2 GiB of static storage in addition to its own caches. Moved just those tables to zero-initialized dynamic arrays for this build. Corrected the formats of 64-bit counters on LP64 systems. With Zig 0.14.1 targeting x86-64 Linux GNU on the Mac, the previous revision failed with `R_X86_64_PC32` out of range. The new source linked with the default code model and `-Werror=format`. This was a link test only. On the Mac, GCC 13.4 and Apple Clang 21 both verified the small input `B4605244909192803070615351727130838393689042948` with red 59. An independent reviewer checked the cache initialization, typing and scope. Next compare the eight order-nineteen searches.

[Portability of the eight order-nineteen searches](SUBMISSION21.md). A priority-only ordering allowed the third and fourth candidates to change places across standard libraries. This changed which blue replies reached deeper search. All eight original programs aborted on GCC 13.4. In a separate diagnostic on close78 an extra candidate tied with the third sufficed. The fix keeps the same width of three and breaks ties by endpoint order, including in the fixed comparison. The legal red moves and acceptance criteria are unchanged. An adversarial reader checked the two orders and the cache separation. The [comparison script](checkorder19.sh) passed with byte-identical complete outputs in all eight cases on the Mac with GCC 13.4 using libstdc++ and Apple Clang 21 using libc++. The new local checks concern just these eight, with the original partial review still in force. Next supply the independent order-seventeen coverage audit.

[Inventory for order twenty](k20games.md). The submitted proof uses 18 score comparisons and 236 fixed degree requirements. Of these 254 inputs one has eight vertices, 15 have nine and 238 have ten. The largest has 44 moves free. Two readers checked the inventory and the counts for the diamond codes. A [clocked replay](time20.py) of the exact archive at `28150377b90b1e9ffbd2c059e3d1c9bf11091264` started on 23 December at 16:35:23 UTC on the Mac. The complete log will be added after the process returns. Separately tested the wrapper's propagation of failure and success.

[Independent audit of the order-seventeen tables](audit17.md). Start each row check by generating every legal red move from the free graph. Require a unique matching row under a score-preserving automorphism of the entire remaining graph. Evaluate all split charges simultaneously. This gives 2,895 legal moves at 27 opening nodes, 739 at ten auxiliary nodes and 225 interruptions of the marked eleven. Two readers checked the approach. The audit gave identical reports using the original five inputs at `4032ef18` and the current files. It rejected eight mutations on each set. Binary continuations still rely on the original readers. Next complete the order-twenty timed replay and investigate the remaining red-12 branch on thirteen.

### Separate review request on the gap of five

The [review of 4xv7mx](https://erdosproblemaday.com/submission/4xv7mx) suggested isolating this theorem. The form had reached its intake cap. A single email requesting review of [the extension to every odd starting order](gapfive.md) was sent on 23 December at 16:52 UTC via the channel offered by the form. See [the record](REVIEW29.md) for scope. Reran `python3 -B gapfive.py` with all six totals as stated. No external decision on this extension is inferred from sending.

### Checkpoint on 23 December 2026

[After 04 in D](extra34.md#after-04-in-d) red 89 wins. The verifying traversal checked 9,042,914,038 blue choices. A second reader checked the prefix, first blue layer, symmetry and correspondence of the logging build to the published source. Nine of the 35 opening moves in D remain in seven classes. X has seventeen exclusions. Its search after 37 proposed 18 but has no completed audit. C after 08 and 18 still needs 17. These are auxiliary lines and are not dependencies of the order-sixteen proof.

The long runs are paused. Resume with D05, X37 and C081817 using the [red verifier](redT.cpp) and the [settings for C](switchC.md). The optional ten-of-twelve and wide-nine searches have no final result. For order twenty the timed replay of `28150377` reached the earlier order-sixteen checks. For continuous timings rerun [the full command](k20games.md) without a pause.

In the third spoke round on thirteen after `39/01 12/03 0y/13` try y = 2, 4, 9 and A. In the first family, 34 and 3A still need play and the other subtrees need a combined check. With y = 9 or A, replying at 9 as soon as the score rises generated much larger trees. The trial with 02 instead of 13 also ran into repeated red contacts exhausting the edges at 0. Next test an adaptive choice at the earlier node, then replay all reachable cases with the [triangle reader](trireader.md) adjusted for these roots. None of these trials certifies the third round. For the proposed transfer by seven with a higher core peak, searches restricted to four repeated red incidences are inconclusive. An alternative is to allow a red edge in the core compatible with the assumed strict strategy. The unrestricted question (iii) remains open.
