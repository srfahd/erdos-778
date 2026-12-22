# Two models for each number of protected vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [blue degree problem on twelve](outside18.md) in the approach to [Erdős 778(iii)](https://www.erdosproblems.com/778). The missing edges are 01, 03, 13, 14, 45, 16. Call the six vertices in these edges special and the other six ordinary. The required blue degree is three at 1 and four everywhere else. Alice moves first.

**Lemma.** To protect any prescribed $k$ vertices, $6\le k\le11$, it is sufficient and necessary to protect each of the following two model sets in separate games.

1. All six special vertices and $k-6$ ordinary vertices.
2. All special vertices except 1 and $k-5$ ordinary vertices.

At $k=10$ it suffices to omit A and B in the first game, and 1 and 2 in the second, where A and B are ten and eleven.

## Proof

Necessity is immediate. Given a real target set $T$, use the model containing 1 precisely when $T$ contains 1. By permuting ordinary labels suppose that every ordinary model target is in $T$. Pair each special vertex $u$ protected in the model but absent in $T$ with an ordinary replacement $z(u)$ in $T$ outside the model. The number of such replacements is exactly right. Map the protected vertices by these replacements, fixing the rest. The demands agree under this map because 1 never moves.

In both games ignore edges with no protected endpoint and call edges with one protected endpoint singles. Embed every relevant model move by a distinct real edge, preserving all its protected incidences. First use the indicated map on edges between protected vertices. No present edge becomes missing, since each replacement is ordinary.

At each fixed target $i$, keep all singles to vertices omitted in both games. For each new omission $u$, the model has a single $i z(u)$. Use $iu$ if present in reality. If it is absent, use $i z(u)$ itself. This latter real edge between targets has not yet been used, exactly because $iu$ was absent in the model. Count only its incidence at $i$. Finally each $z(u)$ has $12-k$ real singles, none used so far. These suffice for all singles of its model vertex $u$, which number at most $12-k$. This constructs the injection.

Bob follows the model strategy. He treats extra real red moves as passes and takes spare blue edges, leaving them free in the simulation. If a simulated blue move is already blue, he takes a spare again. At the end he can complete the model game hypothetically, since every edge still free there has a blue image. Each model blue incidence is realized on the corresponding real vertex, and extra blue incidences only help. Thus every requested lower bound holds.

Run `python3 -B embed12.py` to [check the injections](embed12.py) on all 2,509 target sets in the stated range.
