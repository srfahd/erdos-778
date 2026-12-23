# Bob wins the maximum-degree game on twenty vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** On $K_{20}$ Alice and Bob alternately claim one free
edge until none remain. Alice starts in red and Bob plays in blue.
Bob can force his maximum degree to be at least Alice's.

This is a computer-assisted partial result on
[Erdős 778(iii)](https://www.erdosproblems.com/778). The
[previous proof through nineteen](win19.md) used a different
opening. Here we prove the stronger auxiliary statement that
**Bob wins the marked game on sixteen**.

## Proof

Write $d_i$ for the red degree less the blue degree at vertex $i$.
The two maximum degrees on twenty are $(19+\max d_i)/2$ and
$(19-\min d_i)/2$. Hence Bob needs
$\max d_i+\min d_i\le0$. Use this comparison on smaller boards
too, incorporating indicated bonuses in the scores. The marked
game starts with a bonus of two at a specified vertex, Alice first.

On the first red edge $ux$ take $uv$ with $v$ fresh. Split the two
edges to $u,v$ at each other vertex except $x$, answering the first
move in any split by its mate. The sum on $u,v$ stays nonpositive
even counting $vx$ as red. The [four-vertex transfer](adaptive.md#2-two-and-four-extra-vertices)
handles the next red outside these splits, according as it is $vx$,
a new edge at $x$, or an edge missing $x$. It covers another pair,
leaving an untouched sixteen with at most one bonus of two and Alice
next. The [interleaving rule](adaptive.md#1-a-stronger-game) allows
the remaining splits and subgames to be played independently.

On the sixteen use a fresh spoke from the mark, whether Alice's
first edge touches it or not. [The marked reduction](mark16.md)
proves that it suffices to win the following two positions on
fourteen with Bob next. Missing edges already include their
contributions in the scores. Unlisted scores are zero.

| Game | Missing edges | Scores starting at 0 | Bob takes |
| --- | --- | --- | --- |
| $Y_2$ | 02 03 04 12 | $3,-1,0,1,1$ | 01 |
| $Y_3$ | 02 03 04 05 06 12 | $3,-1,0,1,1,1,-1$ | 07 |

The reduction includes both high-center families, with all orders
of the two preplayed red edges in its auxiliary game H. It uses
[the marked twelve](win16.md), [the one-edge fourteen](even14.md#3-the-one-edge-openings)
and [the four-hole bound on twelve](diamond12.md#four-and-three-red-edges).
The last of these includes the diamond formed after one further
red move. In that case Bob plays the remaining diagonal before
deciding which pair of vertices to withdraw.

[The two interruptions](center14.md) prove both required wins.
Two kinds of positions arise after a withdrawal.

1. With sum at most minus four on a withdrawn pair, at least
   one member scores at most minus three by parity. A maximum
   on that pair is covered by its partner. Elsewhere it suffices
   to stay at most three outside further covered pairs. The
   proof gives degree requirements for this, including the
   [seven-spoke case](hseven.md). In one line Bob keeps
   [two playable crossings](mobile.md) until he knows how
   two red edges among the leaves intersect.
2. To supplement earlier wins on twelve when no such negative
   score is guaranteed, three further comparisons arise. [Alternating a leaf between
   two centers](doublecenter.md) settles all three. Every
   repetition increases the number of common leaves. The last
   ten vertices admit finite strategies that may choose their
   final single or joint target in response to Alice.

Thus both positions on fourteen, the marked sixteen and the
ordinary twenty are won by Bob. The result uses neither the
unresolved triangle lines on sixteen nor a hypothesis on W or
D in [the earlier route to twenty](upto21.md).

## Reproduction

[The list of finite games](k20games.md) specifies all 254 terminal inputs and their sizes.

Run `sh check20.sh` in this directory with Python 3.10 or later,
a C++17 compiler supporting unsigned 128-bit integers and assertions
enabled. The [script](check20.sh) also accepts one group per run.

| Group | Contents |
| --- | --- |
| `tables` | One round at sixteen, the two high-center families, both interruptions, the three games on twelve and the diamond table |
| `limits` | Eight nine-vertex and four ten-vertex degree tests in the interruptions |
| `links` | Seven tests on nine with two links, six seven-spoke tests, the two ordinary nine-vertex tests and the 180 diamond tasks |
| `centers` | Regeneration and replay of the eight adaptive strategies on ten |
| `earlier` | Previously established checks for the marked twelve, the opening tables and the degree bounds on smaller boards |

The earlier tests include long searches, in particular the
[five-hole theorem](fiveholes.md#reproduction). The separate
proof notes specify the inputs and expected results. Each
[fixed degree check](tenof12.md#direct-verification) requires
a successful answer to every red choice. For the adaptive
strategies, only the [reader](tenY.md#verification) is used
for certification. Its decisions before the final choice of
target are supplied by the generated file. Missing or illegal
replies fail verification. Search budgets only affect generation.
