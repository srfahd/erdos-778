# Alice can force Bob to leave the sixteen links

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [eleven-vertex stars](lowstar.md) and [the strategy with a pending row](pendingrow.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Start in $R_k$, for $k=2,3$, with Alice next. Let her take an edge $f$ between leaves in one of the classes left open by the immediate withdrawals in the first note. Bob takes $uv$ in blue for any two negative leaves untouched by $f$.

**Theorem.** Suppose Bob answers every red link to $u,v$ with any remaining link to $u,v$ until these links are exhausted. Then Alice wins, even allowing Bob unrestricted play thereafter. She takes a link on each of her first eight turns after $uv$. For the strategy that always answers a row by its mate this forces a win in the case of exact balance and no outside move.

In particular it does not suffice to change how the sixteen links are paired, even allowing dynamic changes throughout. The result is conditional on Bob's initial choice and on his remaining within these links. He can also interrupt the link play by taking an edge on the other nine vertices.

## Positions

The core has center 0 and leaves 1 through 8. The center has score two. Spokes to the first $k$ leaves are red, to the next $k$ leaves blue, and the rest free. The first leaves have score one and the next leaves minus one before counting the two red edges 12 and $f$. Name a case by $k$ followed by $f$. Interchange 1 and 2, permute negative leaves or fresh leaves to obtain exactly

```text
213 215 256
313 314 317 334 337 378
```

Both $u,v$ start at minus two. After the links, let $4+b$ be the number of red links at $u$. The number at $v$ is $4-b$, so the two scores are $-2+2b,-2-2b$. At each core leaf add two for every red link there, then subtract two. Before the links the number of holes in the core clique is $2k+2$. Hence after the links an even number of core moves remains, Alice next.

## Red objectives

The [verifier](rowlimit.cpp) rejects $|b|>1$. For $b=0$ it allows $t=4,6$, and for $|b|=1$ it uses $t=6$. Thus both exterior scores are at least $2-t$. All final scores are even. After one of her core moves Alice can commit to either objective.

* Achieve score at least $t$ at a chosen vertex and at least $2-t$ everywhere else.
* Achieve sum at least $2t-2$ at a chosen pair and at least $2-t$ elsewhere. One of the pair must reach $t$. If the minimum occurs in the pair its sum suffices.

Either objective gives maximum plus minimum at least two on all eleven vertices. For a single target use the [fixed bound recursion](replay15.cpp) with margins given by the current scores minus their lower bounds. Bob now tries to break the margins, so each blue incidence decreases them and each red incidence increases them. For two targets merge the two coordinates, charging their free common edge to blue if present and splitting any duplicate links. In particular removing a duplicate pair leaves both the target sum and the other endpoint's score unchanged. Concessions are implemented by the usual [spare move rule](adaptive.md#1-a-stronger-game) with colors interchanged.

## Recursion and reproduction

Until the sixteen links are exhausted, the state consists of the two bit masks of red and blue links. At equal counts the recursion requires some legal red choice to succeed. Otherwise it requires success against every blue choice. At exhaustion it evaluates the nine core scores and the two exterior bounds above.

From the resulting Alice turn the checker tries each red edge and the stopping objectives. It also permits one extra unrestricted round before committing in 256 and 317, and up to two extra rounds in 378. These rounds use the same existential test for red and universal test for blue in the core. A failed test in any search branch gives no claim about that position. Success at each of the nine starting states proves the theorem.

Use a 64-bit C++17 compiler supporting 128-bit integers with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 rowlimit.cpp -o "$work/check"
"$work/check"
```

The nine verified searches reached respectively 4,024, 3,978, 5,105, 8,975, 4,029, 9,021, 5,075, 9,949 and 10,383 assignments of the sixteen links. These include unsuccessful branches visited while selecting the strategy. The second player may make any blue choice in the core once the links fill.
