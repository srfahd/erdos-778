# One reduction suffices anywhere on ten

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [five-hole game](fiveholes.md) on ten vertices with Alice next. Bob requires three blue incidences at each vertex except one specified vertex $C$ where he requires two.

**Proposition.** If the five unavailable edges have maximum degree at most three, Bob succeeds for every choice of $C$.

By the five-hole theorem the only remaining case is a diamond. Write its edges as 01, 02, 03, 12, 13. When $C$ is a corner, take $W$ in 2,3 distinct from $C$. Split 23 with the edge from $W$ to 4, getting one incidence at $W$. Apply [the last test in R](early18.md#the-last-choice-in-r) on the other 38 moves. Its two reductions are at $W$ and $C$ after permuting the four corners, with the extra missing edge at $W$. Interleave the games by replying where Alice plays.

If $C$ lies outside the diamond choose the name 4 for it. The [direct reader](reduced10.cpp) verifies this case on the 40 remaining moves. It uses [the alternating recursion](tenof12.md#direct-verification) with full position keys and fixed storage, starting with slack equal to free degree minus twice the required number of blue incidences.

## Reproduction

In addition to [the five-hole checks](fiveholes.md#reproduction), run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
for name in early18 reduced10
do
    c++ -O3 -std=c++17 "$name.cpp" -o "$work/check"
    "$work/check"
done
```
For the outside vertex one run gave `1 210005385 9327347`, counting one test, verified red choices and cache misses.
