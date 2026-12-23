# How early can Bob commit to controlling groups?

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

These partial results concern the third question of [Erdős 778](https://www.erdosproblems.com/778). The individual scores are red degree minus blue degree. Bob needs a nonpositive sum of the maximum and minimum final scores. A commitment fixes disjoint groups of vertices and promises a nonpositive final score sum on **each** group against every continuation. Choices of moves and thresholds may continue to change.

## Main results

For $k=o(n)$ vertices allowed to remain outside the groups, the following are asymptotic lower bounds in the worst case on the number of moves before Bob can commit, counting both colors. Each entry is to be multiplied by $1-o(1)$.

| Permitted group sizes | Must also win the degree game | Lower bound |
| --- | --- | --- |
| [Pairs](treecharge.md), $k=0$ | No | $n^2/8$ |
| [Pairs](treecharge.md), $1\le k\le3$ | No | $2n^2/(4+k)^2$ |
| [Pairs](treecharge.md), $4\le k=o(n)$ | No | $n^2/(8k)$ |
| [Fours](topcolumns.md) | Yes | $n^2/(64(k+3))$ |
| [Any mixture from one to seven](chargefive.md) | Yes | $n^2/(140k+672)$ |
| [Any mixture up to a fixed maximum](growinglog.md#mixtures) $s\ge8$ | Yes | $n^2/(4sA(k+s-1))$ |

Here $A$ is an [explicit constant](growinglog.md#mixtures) depending only on $s$. For growing $s=o(\log n/\log\log n)$ and $k\le n^{1-\eta}$ with fixed $\eta>0$, the same argument gives at least $n^{2-o(1)}/(k+1)$ moves.

The strategies and proofs for the rows can differ. The final row allows any mixture in the same game, chosen in response to Alice. In particular **every fixed number of exceptions still entails a quadratic delay**. This does not determine the winner with unrestricted play.

## Reading the proofs

1. Alice plays within [a small set](smallset.md) while limiting her maximum degree. For pairs an [induced tree](treecharge.md) shows that each pair outside this set costs two red incidences on the uncovered vertices after accounting for interactions. [A version for arbitrary sizes](treegroups.md) requires no upper bound but does not charge groups of size divisible by four.
2. In [groups of four](fourblocks.md) all crossing blocks and internal blocks can be split evenly, giving the group guarantee from the start. However, the guarantee lets Alice control where Bob plays. The local crossing lemma on sixteen edges lets her force a large maximum and protect the minimum. The proof also covers [declarations after one round](latefour.md) under a condition on the opening.
3. At a later declaration, many groups can still be completely untouched. The [rectangle strategy](rectangles.md) plays these groups first, then protects the two lowest vertices in each while controlling losses in the rest of the board. [Prioritizing the largest weights](topcolumns.md) improves the bound. [The mixed case](mixedseven.md) uses parity to leave at most one untouched odd group and to exclude untouched groups of sizes two and six.

4. For eight, a [tournament](fouractive.md) first singles out a high vertex in each winning group. A four-by-four game on the leader and the lowest three vertices maintains the necessary separation during the crossings. [Internal play](eightfinish.md) and [control of the third margin](thirdmargin.md) finish the proof. A [counterexample to a weaker separation](eightgap.md) illustrates the need to protect several low scores.
5. For larger multiples of four, [discrete convexity](fixedblocks.md) controls the effect of repeatedly changing which four vertices are retained. A second proof [sets pairs aside permanently](broadgroups.md) and gives a shorter tournament for large groups. [Uniform estimates](growinglog.md) allow the maximum group size to grow.

Separate obstructions concern [balanced crossings between pairs](balblock.md), [after a star](balstar.md) and [through a quadratic number of rounds](baltime.md). [Opposite scores](twoloops.md) can be required with one unspecified exception in odd edge count only if at most two free pair interiors remain. Even [terminal symmetry](spectrum.md) is [impossible in one residue](odddegrees.md).

## Checks and finite games

Run `sh checkgroups.sh` here with Python 3.10 or later, assertions enabled, and a C++17 compiler. The proofs use finite crossing tests and the internal games on eight. The `broadgroups.py` samples are illustrative. The tests of the mixed and pair bounds otherwise illustrate mathematical arguments. The script also checks the small degree lists, the [conditional reductions to smaller boards](upto21.md) for twenty and twenty-one, and their [single sufficient task](onesingle.md). There is now a separate [unconditional proof for twenty](win20.md).

The script checks the opening orbits of [position B](extra34.md#alice-wins-b) in the earlier triangle approach to sixteen. Its 27 representatives now have verified Alice replies against every subsequent blue choice. To reproduce the long game searches themselves, use the commands in that note. These games are independent of the commitment bounds and were not needed for the [unconditional proof at sixteen](win16.md).
