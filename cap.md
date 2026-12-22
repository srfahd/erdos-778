# A restricted scoreline at order fourteen

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{14}$, Bob has a strategy such that if Alice wins, the red and blue maximum degrees are eight and seven respectively. In any loss by this strategy the red degree counts are

| Red degree | Number of vertices |
| --- | ---: |
| 8 | $k$ |
| 7 | $8-2k$ |
| 6 | $6+k$ |

Here $1\le k\le3$. This is a restriction on losses against a specific strategy. A [later strategy](joint.md) avoids all of them.

**Proof.** Write $D_i$ for red degree minus blue degree. Use the [four-vertex opening and interleaving argument](adaptive.md#2-two-and-four-extra-vertices) with a core of order ten. The first pair of exterior vertices has signed sum at most zero. The second pair has signed sum exactly zero in all three rows of that opening. The core is initially untouched inside, with Alice to play. The crossing edges contribute at most zero at each core vertex except possibly one with a contribution at most two.

Use the certificate below on that core, marking the possible exception and choosing any mark if none is needed. This bounds every core score by three including the crossing edges. Interleaving preserves these conclusions on the full board. In fact the simulated board consists of the same four opening moves, split pairs and the complete 45-edge core. The core ends with a red move, so the simulation has exactly 45 blue edges, just as on the real board. Its blue edges are real blue edges by the spare-move argument, hence the completed colorings agree.

If Alice wins, her maximum score must be in the core because either exterior vertex pair passes the comparison by itself. The blue graph has degree sum 90, so the largest blue degree is at least seven. The core bound gives red degree at most eight there. A strict win therefore requires precisely the stated maxima. All red degrees then lie between six and eight. Their sum is 92, giving the displayed counts. Since the second exterior pair has sum zero and all scores are odd and at least $-1$, one member has score one, hence red degree seven. Thus $8-2k\ge1$ and $k\le3$.

## A score bound in the marked game of order ten

In $P_{10}$ Bob can hold every modified red signed score to at most three. In ordinary degrees this asks him to obtain at least four blue edges at the marked vertex and three at each other vertex. The calculation does not force any blue score to reach three, so this bound alone does not determine the winner. On the full board the sum of the modified scores is four, and each is odd. The only possible red win against this bound has a vertex at three and none below $-1$.

The following certificate verifies the bound. A position consists of a set of active vertices with positive demands, a graph of remaining edges and some remaining moves incident only to one active vertex. Call these latter moves singles. Each player claims one move at a time, Alice first. A blue move reduces the demands of its active endpoints by one. Demands at most zero are satisfied.

At every Alice node the verifier first simplifies as follows.

* Two singles incident to the same vertex can be set aside as a pair, and its demand reduced by one. Bob takes the mate whenever Alice plays in the pair.
* Remove satisfied vertices. A remaining edge with just one active endpoint becomes a single. Ignore moves without active endpoints.
* Repeat to stability. If no demand remains, accept this leaf.

These rules preserve the sufficiency of the reduced strategy by interleaving. On an ignored move Bob passes in the simulation. A spare real blue move implements each pass. If a simulated reply is already blue, again play a spare when one exists. If the board fills, the simulation may be completed hypothetically. Every simulated blue move is blue in reality. A pair set aside while a vertex was active continues to count for that demand if the vertex is later removed.

With the original labels $0$ through $9$, write a graph move as $ij$ with $0\le j<i<10$, and a single as $ii$. At every new nonempty reduced node the verifier tries all red moves in increasing order of $i$, then $j$. For each it reads one byte naming the blue reply, checks legality and recurses before the next red move. Missing or extra bytes cause rejection. Already verified nodes can be reused only when every remaining demand, single count and graph edge agrees under one relabeling. The verifier compares strings containing all of these data, independently of any search cache.

A byte below 100 codes the move $ij$ as $10i+j$. A byte $100+r$ names the move with zero-based rank $r$ in the list of maximum-weight moves in the same endpoint order. After the red move let $d_i$ count remaining graph edges at $i$, $s_i$ count singles and $b_i$ denote the remaining blue demand. The weight of a move is the sum over its distinct active endpoints of

```math
\left\lfloor\frac{10000}{2+d_i+s_i-2b_i}\right\rfloor-150b_i+d_i.
```

A nonpositive denominator causes rejection of a ranked reply. These weights serve only to compress the file. The verifier still checks every decoded move.

The check visited 5,323,461 distinct non-leaves, 135,882,656 blue replies and 43,159,082 leaves.

Replay the [compressed strategy](certificates/degree/P10.cap.gz) with `sh check_cap.sh` from the repository root, using a C++17 compiler and gzip. The [verifier](replay_cap.cpp) does not call the [search program](make_cap.cpp). To search afresh with GCC or Clang, use

```sh
mkdir cap-example
c++ -O3 -std=c++17 make_cap.cpp -o cap-example/generate
c++ -O3 -std=c++17 replay_cap.cpp -o cap-example/check
cap-example/generate cap-example/new
cap-example/check cap-example/new
```

Different sorting of equally ranked replies can give different valid files.

## What the bound alone leaves open

The [example program](cap_examples.py) constructs terminal colorings satisfying the opening pairs and the cap for all three rows of counts. In the first branch of the four-vertex opening, give each core vertex two red crossing edges. Use internal red degrees four, five and six with multiplicities $4+k,6-2k,k$, respectively, marking a vertex of degree four. The program realizes each internal graph and checks all resulting degrees and exterior pairs. Run `python3 -B cap_examples.py` to reproduce the check.

Thus the numerical bound and the exterior pairs alone cannot eliminate any of the three patterns. These examples do not show reachability against the actual responses in the certificate.
