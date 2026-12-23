# Using two replies in the core

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Take any of the nine first red edges $f$ in the [sixteen-link analysis](rowlimit.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778). We give Bob a policy handling the attack in which Alice plays only on links until they are exhausted. In fact she need only stay on the links through her first two moves in certain rows, and some early moves in the core are allowed too.

**Proposition.** Choose the two leaves $u,v$ and the active rows $q,r$ as below. After Bob takes $uv$ in blue, if Alice stays on links up to and including her second move in the union of those two rows, Bob can win with no subsequent restriction. In particular she can take both links of the same active row.

## Labels

Use [the stars](lowstar.md) $R_k$. Take two fresh leaves off $f$ in every case except $317,337,378$, where we take two negative leaves off $f$ as in the earlier obstruction. There are enough fresh leaves in the other cases because four are fresh at stage two and $f$ misses both fresh leaves in the three relevant cases at stage three. In 313 we can use either two fresh or two negative leaves. The latter is exactly the position in the [one-move obstruction](singleexit.md). The new labels on the nine remaining vertices are the center 0, the $k$ positives with 12 red, then all remaining negatives and then all remaining fresh leaves. The center has score two. The core has precisely the corresponding spokes occupied, together with 12 and $f$ in red.

The first column uses the earlier labels while the second uses the new ones. Write $a,c,d$ for the three lowest-numbered negative leaves missing $f$. A row is the pair of links from a core vertex to $u,v$. Include the row at the center when both removed leaves are fresh. There are nine rows then, eight otherwise.

| Case | New $kij$, with $f=ij$ | $acd$ | $qr$ | Zero | One | Two |
| --- | --- | --- | --- | ---: | ---: | ---: |
| 213 | 213 | 456 | 78 | 48 | 32 | 4 |
| 215 | 217 | 345 | 78 | 48 | 32 | 4 |
| 256 | 278 | 345 | 78 | 76 | 40 | 4 |
| 313 fresh | 313 | 456 | 78 | 10 | 24 | 4 |
| 313 negative | 313 | 456 | 78 | 34 | 32 | 4 |
| 314 | 314 | 567 | 48 | 18 | 24 | 4 |
| 317 | 317 | 456 | 78 | 42 | 32 | 4 |
| 334 | 334 | 567 | 48 | 22 | 32 | 4 |
| 337 | 337 | 456 | 78 | 54 | 40 | 4 |
| 378 | 378 | 456 | 78 | 76 | 40 | 4 |

## Strategy and extension

Split each row other than $q,r$ by answering either link with its mate. Ignore all such splits when counting turns below. Call Alice's moves on the two active rows and her moves inside the core the counted moves. Bob answers her first two counted moves with $ac$ and $ad$, in that order. For the extension we allow a counted move in the core provided it misses all three of $a,c,d$. The following tests on the two moves together specify the rest of the extension.

After the two responses let $p$ count how many of the two red moves used active rows. Treat the two rows as follows.

* For $p=0$, split each row. Neither row changes core scores.
* For $p=1$, split the untouched row. In the other row add one for its red link and retain its mate as a free single move on that core vertex.
* For $p=2$, if the two red links were in the same row add two at that vertex and split the untouched row. Otherwise pair the two remaining links with each other, answering one by the other. Charge both as red in the core, hence add two at each of $q,r$. This is an upper bound on the actual scores of the core vertices.

The sum on $u,v$ starts at minus two or minus four after their internal blue move. Every split costs zero in that sum. All the remaining link contributions together cost at most two, even with the single move taken in red. Thus the outside pair has nonpositive final sum, so it suffices to win on the core. The usual [interleaving rule](adaptive.md#1-a-stronger-game) applies to all reserved pairs.

For the extension require all current core scores at most three after the indicated accounting. If $p=0$ also require that no two vertices of score three have a free edge between them. The case $p=2$ always passes. The three count columns give the numbers of ordered histories passing these tests for $p=0,1,2$ respectively. Each red link is named only by its row.

The three negative leaves now have scores $-3,-2,-2$ respectively. On the next red move of the reduced core, including a possible single, Bob changes his target as follows.

* If the move meets $a$, take $cd$ blue and keep the sum on $c,d$ at most minus six. Final scores are even, so at least one of the two finishes at most minus four.
* Otherwise take an available edge at $a$ in blue and keep its score at most minus four.

In both branches require all other core scores at most four, giving the desired nonpositive maximum plus minimum. In the first branch a maximum in the chosen pair is covered by its partner.

## Verification

The [checker](tworows.cpp) tests the two moves and then every red move in the reduced core. In the second branch it tries all blue edges at $a$ until one passes. It uses [the fixed-margin recursion](replay15.cpp) and the [joint criterion](joint.md#3-operations-used-in-the-certificate), contracting $c,d$ after their blue edge in the first branch and splitting duplicate links. Slacks equal four minus the score off the target. At the single target use minus four minus its score. At the merged target use minus six minus its score sum. In every case the free single if present is encoded by opposite parity of the ordinary degree and the slack. Run with assertions enabled in the repository root.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 tworows.cpp -o "$work/check"
"$work/check"
```

The check covers 796 positions, 19,556 third red choices and 1,836 replies in the fixed recursion. It does not settle histories failing the early tests.
