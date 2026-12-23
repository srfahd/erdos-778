# The same four-cycle test with a red opening

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the same conditions](oppose6.md), this time prescribing
an extra red move in Alice's second-player strategy $\tau$
and playing against Bob's strict second-player strategy
$\sigma$. For every prescribed red and every sequence of
renewals the same conclusion holds. In the last six moves of
$\sigma$, the vertex ending at minus two has degree three
and at least one incident blue edge. Those six moves form
a $K_{2,3}$ or include a diamond with that vertex of degree
three in it.

Indeed write the actual last six moves as $r,b,s,c,t,d$
with $r,s,t$ red. Just after $r$, let $p$ be the extra
edge still free in the simulation. Either $p=r$ or $p$ is
a different edge outside these six moves. The final six
moves in $\tau$ are
```math
                 b,u,c,v,d,w,
      \qquad \{u,v,w\}=\{s,t,p\},\qquad u\in\{s,p\}.
```
If the first simulated response is $p$ then $s$ is the
renewal, and otherwise that response is $s$.

When at most one of $b,c,d$ touches the vertex ending at
minus two, at most one red among $u,v,w$ touches it by
[the three-round exchange](lastcouple.md#alices-last-three-rounds).
Thus at most two of $r,s,t$ touch it. These are the only
initial restrictions needed before the two minimax tests.

Run the [checker](oppred6.py) with assertions enabled.

```sh
python3 -B oppred6.py
```

Use the same [enumeration](oppose6.md#verification) of
the actual histories for $\sigma$, with the modified
restrictions just given. The strict test retains 4,114.
For each, run through the choices of $p$ and the four
orders of $u,v,w$, still enforcing the three-round exchange.
Only 2,192 combinations require testing in the second game.
We obtain 1,094 passing combinations from 57 first histories.
Each passing case satisfies the conclusion. Here are the
counts by number of red incidences at the negative vertex
in the actual six moves.

| Red count | Complete bipartite | Diamond |
| --- | --- | --- |
| 0 | 64 | 0 |
| 1 | 172 | 398 |
| 2 | 48 | 412 |
