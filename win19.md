# Bob wins the maximum-degree game on nineteen vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_{19}$ the second player, Bob, has a winning strategy.

This computer-assisted proof extends the range [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md), [16](win16.md), [17](win17.md) and [18](win18.md) through **19**. The question for arbitrary orders in [Cambie and Provoost, Conjecture 7](https://arxiv.org/abs/2505.03497) remains open.

## 1. The comparison

Alice takes one free edge in red and Bob one in blue, alternating until the 171 edges are taken. Let $d_i$ be red minus blue degree at vertex $i$. The final red and blue degrees are $(18+d_i)/2$ and $(18-d_i)/2$. Bob wins ties, so his condition is
```math
 \max_i d_i+\min_i d_i\le 0.
```

Decreasing scores preserves this comparison. It is enough to partition the vertices into parts passing the comparison on their full final scores. Indeed the part containing a global maximum supplies a witness. In particular a pair can be set aside if its sum is guaranteed nonpositive. Another useful test is to enforce a ceiling $t$ everywhere and reach $-t$ or lower somewhere. Bob can choose between such tests after seeing some of Alice's moves.

A **split** on two free edges answers a red move on either by taking its mate. Answer in the part of the move set in which Alice played. If a simulated strategy passes or requests an edge already taken in blue, take an extra free edge but keep it free in the simulation. Each real red move is available there. Finish the simulation hypothetically if necessary. Its blue edges are real blue edges, so the real scores can only be smaller. This justifies interleaving, including a concession that treats a move as red in advance.

Write `ab/cd` for a red move and a blue answer, using A for vertex ten. A position consists of the scores, free edges and player to move. A change of labels or an exchange in the order of earlier moves is used only to compare resulting positions.

## 2. What is required on eleven

Start `01/02`. Use the [opening reduction](reduce19.md). The second red moves of types 03, 12, 23 and 34 account for 153 choices. For the other sixteen use `13/14`. The nine rows of [the opening table](reduce19.md#the-opening) leave the following exceptional branches besides the stated smaller games.

* After `01/02 13/14 03/23 15/45` use [the linked withdrawals](linked19.md) on 26 and 46, answering both by 12. On 46/12 and red 67 use [24 and the three-center argument](answer67.md).
* On the 16/12 branch the last two exits after `06/56 07/05` are 78 and 89. Take 24 against each, using [two pending edges](diamond19.md) and [the four-hole argument](holes19.md), respectively.

Thus [the one-round reduction](oneround.md) and [the high-center argument](high17.md) suffice if Bob wins the following two games $R_k$ for $k=2,3$. In each case Bob has just taken a fresh blue spoke following a red interruption between positive leaves. **Alice moves next.** The vertices are 0 through A. Only the spokes from 0 to the indicated positive and negative leaves and edge 12 are occupied. Scores include the red edge 12.

| Game | Positive leaves | Negative leaves | Fresh leaves | Scores in vertex order |
| --- | --- | --- | --- | --- |
| $R_2$ | 1, 2 | 3 through 6 | 7 through A | `2 2 2 -1 -1 -1 -1 0 0 0 0` |
| $R_3$ | 1 through 3 | 4 through 8 | 9, A | `2 2 2 1 -1 -1 -1 -1 -1 0 0` |

The implications go from these games to the center of score four, then to the marked thirteen, the one-red-edge fifteen, the marked seventeen with a blue edge and its pending game on fifteen. The smaller games already available are specified in [the reduction](reduce19.md).

## 3. The two star games

Use [the initial star rules](lowstar.md) in both games. A red spoke receives a fresh blue spoke. Two negative endpoints, or a negative and a fresh endpoint, lead to the verified nine-vertex game $G_k$.

* In $R_3$ these rules cover 20 choices going to $G_3$ and two spokes going to [K401](split17.md). The other 24 are 13, 14, 19, 34, 39 and 9A with multiplicities 2, 10, 4, 5, 2 and 1. Use [the complete third-stage proof](cross378.md) and its five cited branches.
* In $R_2$ they cover 22 choices going to $G_2$ and four spokes going to $R_3$. The remaining moves are 13, 17 and 9A with multiplicities eight, eight and six. On 9A take 56 and use [the fresh-leaf table](leaves256.md) with [three changes](line46.md). On 17 take 56 and use [the final 17 policy](stage215.md). In particular when 13 follows 17/56, take 16. This avoids dependence on an earlier unresolved position with 13/56.

On **13 take 9A**. For 0 and 1 independently, split the two links to 9 and A whenever opened before entering another line. Keep the orientation of any such split. Use [the split-row strategy](split19.md) for all moves except 29 and 78 up to relabeling. Here is the full list at this point, before any split.

| Red representatives | Rule |
| --- | --- |
| 09, 19 | Split and stay in the table |
| 07 | [Transfer to the third stage](allow314.md) |
| 14, 17, 23, 24, 27 | [The five earlier continuations](split19.md) |
| 34, 45, 37, 47, 39, 49, 79 | [Withdrawals including the split extension](split19.md) |
| 29 | [Take 14 and compare with red 27](red29.md) |
| 78 | [Take 14 and change the withdrawal when necessary](first78.md) |

Here 4 through 6 can be permuted, and 7 and 8 or 9 and A can be exchanged. Transport earlier splits under these permutations. The [orbit check](audit19.py) verifies the 46 choices, including the 42 outside the two rows. A split removes a double link, preserving the sum on 9 and A and the score of its other endpoint. This is why the ordinary withdrawals of 9 and A remain valid whenever the prescribed moves avoid the two links. In other withdrawals the earlier splits can matter and the tables retain them.

In particular, after `13/9A 78/14`, 44 moves have 21 representatives. Two are splits, six allow ordinary withdrawal and eleven transfer to earlier lines by commuting red moves. The other two are `24/25` and `47/07`. Use [the six stages and two endings](first78.md), with [the 15 continuation](close78.md), [its symmetric subcase](sym78.md) and [the last 68](last59.md). Thus every red choice in both games has a winning reply. By Section 2 this proves the theorem.

## 4. Checking the proof

In the repository root use Python 3.10 or later, gzip, and a 64-bit C++17 compiler supporting unsigned 128-bit integers. Keep assertions enabled in both languages. Reserve several GB of memory and allow a long run for the fixed degree tests on ten vertices.
```sh
sh check19.sh win
```

The [driver](check19.sh) runs these groups in sequence. To run just one, replace `win` by its name.

| Group | What is checked |
| --- | --- |
| `tables` | [Opening](reduce19.py), [independent withdrawal check](verifyfull19.py), linked games, one-round reduction, center and hole tables |
| `earlier` | The order-seventeen dependencies, nine- and ten-vertex certificates, and five fixed degree tests |
| `other` | The [K401 transitions](pendingstar.md), pending edges, five holes, reduced demands and links |
| `stage3` | Both $G_k$ certificates and the remaining third-stage strategies |
| `fresh` | The 9A strategy in the second stage |
| `stage215` | The 17 strategy and its transfers |
| `stage213` | The 13 strategy including the late cases 29 and 78 |

The two opening checks use the same proposed move lists. The second keeps all nineteen labels and searches for pairings among the remaining incidence types directly. It does not import the first check's rules for reducing withdrawals. The [eleven-vertex checks](freshrow.md#verification) use ordinary moves and sometimes single incidences. They either prove a terminal bound, verify a sufficient fixed objective, or enumerate every red choice and find a successful blue answer. The [stronger withdrawal](late213.md#stronger-withdrawal) requires each withdrawn score to be at most four and certifies a four and minus-four bound on the survivors. The [independent transfer checks](audit78.py) supplement these recursions. The proof uses the verified moves and inequalities. Counts of search calls in individual notes are for reproduction only.
