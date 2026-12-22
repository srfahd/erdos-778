# Twelve rounds do not suffice to pair with a fixed target

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In the marked game $P_{10}$, Alice takes free edges of $K_{10}$ in red and Bob answers in blue. The score $D_i$ is red degree minus blue degree plus two at vertex zero. A round comprises one move by each player. Write $f_i$ for the current free degree.

**Theorem.** Bob cannot ensure that by the end of round twelve he can choose a vertex $v$ and a pairing of the free edges, with one singleton, guaranteeing final scores at most three everywhere and at most minus three at $v$. Both choices may depend on the opening play. The rule is to take the mate on paired moves. A singleton may be treated as red with a pass implemented by the [interleaving rule](adaptive.md#1-a-stronger-game). The conclusion concerns these simultaneous bounds with a nominated vertex. It leaves the winner open.

**Counting.** Put $b_v=-3$ and $b_i=3$ elsewhere. For each vertex $i$ let $c_i$ count pairs whose two edges both touch $i$. Over all choices of one red edge per pair and a red singleton, the largest final score at $i$ is $D_i+f_i-2c_i$. Indeed Alice can take the edge touching $i$ whenever just one edge of a pair does. She can realize these choices against the pairing by opening each pair in turn and leaving the singleton for last.

Consequently $c_i\ge (D_i+f_i-b_i)/2$. Each right side is integral because $D_i+f_i$ is odd. After $r$ rounds the sum of these lower bounds is
```math
\frac{2+2(45-2r)-24}{2}=34-2r.
```
Each pair contributes to at most one $c_i$, and only $22-r$ pairs are available. Thus $r\ge12$. At round twelve equality is necessary throughout. In particular $D_i+f_i\ge b_i$ for every $i$.

**Tests before the deadline.** The ceiling $D_i+f_i$ never increases. Any vertex whose ceiling is below three must be the eventual target. Two such vertices, or any ceiling below minus three, rule out success. With a forced target we can already test its simultaneous bounds. Without one we can still test the common bound three.

For any proposed bounds $b_i$, put $s_i=b_i-D_i$ and $`Z=\{i:s_i=0\}`$. To guarantee the bounds at an Alice turn, Bob needs
```math
s_i\ge |N(i)\cap Z|
```
at each vertex, where $N(i)$ consists of its free neighbors. With negative slack Alice can keep taking incident edges and finish above the bound. A free edge within $Z$ also suffices since Bob cannot immediately restore both bounds. Otherwise Alice can take the edges from $i$ to $Z$ in succession. Bob must reply at the tight neighbor just touched to avoid negative slack. This reply cannot touch $i$ or another tight neighbor. Each such round therefore uses one unit of slack at $i$. This proves the test, even when the attack would continue beyond the deadline.

Suppose every score is at least minus two. If a vertex at three has at least twice as many free edges as rounds still needed to reach twelve and at most one free neighbor at minus two, Alice can spend those rounds on its star. She takes the edge to that neighbor first if present. Bob must reply in the same star to avoid a breach of three, and each other neighbor can lose at most one point. Thus either a breach can be forced or all scores still exceed minus three at the deadline.

Another shortcut applies after eleven rounds with all scores at least minus two. If there are at most two vertices at minus two, adjacent by a free edge when there are two, Alice can hit all of them at once. A lone vertex at minus two has odd free degree, hence a free incident edge. With none, any edge suffices. Bob's reply then leaves every score above minus three. No target can pass the slack test.

**Finite verification.** The [certificate](certificates/degree/P10.hall.gz) records one legal red edge $ij$ as the byte $10i+j$, with $0\le j<i<10$, at each new unresolved position. The [verifier](replay_hall.cpp) starts at $(2,0,\ldots,0)$ and explores every blue reply in increasing byte order. It accepts a leaf only by the preceding tests or, at round twelve, by checking that every remaining choice of target fails the slack test. Reuse requires equality of all scores and all free adjacencies under a single relabeling, and only fully checked positions can be reused. Induction on the remaining rounds proves the claim independently of the [search](make_hall.cpp).

Run `sh check_hall.sh` with a C++17 compiler and gzip. Replay checked 13,070,210 red choices and 322,815,632 blue replies. It accepted 42,048,119 leaves by the common bound, 80,482,072 by the ceiling and forced target tests, 93,574,504 by the star argument, 70,108,984 by the one-round shortcut and 2,736 by the remaining deadline test.

Run `sh check_hall.sh` with a C++17 compiler and gzip. Replay accepted 13,070,210 red choices and 322,815,632 blue replies. Leaves counted with repetition comprised 42,048,119 common-bound failures, 80,482,072 failures from ceilings below three, 93,574,504 star leaves, 70,108,984 one-round leaves and 2,736 remaining deadline leaves.

To regenerate and replay with GCC or Clang, use

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 make_hall.cpp -o "$work/generate"
c++ -O3 -std=c++17 replay_hall.cpp -o "$work/check"
"$work/generate" "$work/data"
"$work/check" "$work/data"
```

In contrast, on [one specific branch](repair.md) a pairing already works at round ten if the vertex attaining the negative score can depend on later play.
