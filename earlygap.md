# Arbitrary early row moves in the missing residue

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Let $m\ge7$ be three modulo four. Suppose Alice wins [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_m$. On $K_{m+3}$ take the [two-round opening](lightcore.md#opening-and-restriction). It covers every first and second red edge and fixes exterior vertices $v,p,q$, a core of order $m$ and two special core vertices $x,y$. The other $m-2$ rows are ordinary. Each consists of the edges from a core vertex $z$ to $v,p,q$.

**Theorem.** Bob wins if at most $(m-3)/2$ further red moves in ordinary rows occur before the core fills. These moves can be arbitrary. The exterior triangle, special rows, all core moves and all later play are unrestricted.

More precisely a win against this policy would require at least one of the following.

1. Before the core fills Alice takes at least $(m-1)/2$ ordinary spokes $vz$.
2. In case III, before the core fills and before the first further red $qy$, $vy$ or ordinary spoke, Alice takes an edge at $p$ or $q$ in at least $m-3$ different ordinary rows.

**Proof.** In II apply [the last-spoke theorem](lastv.md). Before any exception Bob pairs the ordinary spokes, so taking the last one requires $(m-1)/2$ red choices among the $m-2$ spokes.

In III apply [the first-spoke reduction](thirdcore.md). If the second condition above fails, at least two ordinary rows are fresh just before that first event or when the core fills, whichever comes first. This excludes every exceptional terminal comparison there.

On $qy$ or any ordinary spoke the indicated response wins. If the event is $vy$, Bob takes $qy$. Apply [case II with earlier splits](lastvx.md). No ordinary spoke has been played yet, so the count for the last ordinary spoke is unchanged. This proves both assertions.

## Checking the finite steps

Run the following with assertions enabled in the repository root.

```sh
python3 -B lastv.py
python3 -B lastvx.py
python3 -B thirdcore.py
```

The first two check 152 comparisons each. The third checks 72, including six exceptions. Each exception requires fewer than two fresh rows.

The theorem is conditional on a win on the smaller board and still restricts the play on the larger one. In particular it does not change the [unconditional lower density](degree.md) of three quarters proved for Bob.
