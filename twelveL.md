# A four-clique of unit scores on twelve

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
for [Erdős 778(iii)](https://www.erdosproblems.com/778). The score
increases by one at both endpoints of each red edge of Alice and
decreases by one for blue edges of Bob. Bob needs a nonpositive sum of
the maximum and minimum final scores.

**Proposition.** Start on twelve vertices with exactly the six edges
among 0, 1, 2, 3 unavailable and scores one at these four vertices
and zero elsewhere. Bob plays next. He wins by taking 04.

This is game L in [the reduction for R](twins12.md). In particular
the proof of R no longer needs a hypothesis on a response in W.

To withdraw a pair split the two edges to every common free neighbor,
answering each red move on them with its mate. The free neighborhoods
outside the pair will coincide. The sum of the two scores is then
frozen once the internal edge has been played, giving the comparison
for a maximum on that pair if its sum is nonpositive. Scores on all
remaining vertices get zero from these splits. If the sum is minus
four, one score is at most minus three, since final scores are odd.
A bound of three on all remaining scores then suffices. Use the
[spare rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
throughout for interleaving and concessions.

## A red edge missing 0

Let $f$ be Alice's reply to 04. If $f$ misses 0 choose 1 among the
three other corners off $f$, renaming them if necessary. Take 14 and
withdraw 0 and 1 at sum zero. The only remaining occupied edges are
23 and $f$. Count them as red and give 4 an adjustment of minus two.
Alice plays next.

This position illustrates a more general rule. On ten vertices with
two red edges $e,f$ and a subtraction of two at $y$, Bob wins as
second player.

* If a red edge meets $y$, call that edge $yz$ and the other $e$.
  Regard the position as the marked ten with mark $z$, red $e$ and
  blue $yz$. Changing $yz$ from red to blue cancels the bonus of
  two at $z$ and gives exactly the desired subtraction at $y$.
  This is one of the [three verified replies](even14.md#1-three-replies-on-the-marked-ten).
* If both edges miss $y$ and Alice takes $yz$ next, use the same
  interpretation, now with the order $e/yz$ followed by red $f$.
  Bob is next as required.
* Otherwise the three red edges miss $y$. Take the edge from $y$ to
  an untouched vertex and withdraw the two at sum minus four. The
  remaining eight have three edges already red. By the fixed tests
  below Bob can obtain two blue edges at every vertex, giving the
  bound $7-4=3$.

This proves the rule and handles all moves missing 0.

## A red edge at 0

Name it 05 and take 06. Vertices 4 and 6 both have score minus one
and have used only the edge to 0. Denote by T the position on the
other ten. Its unavailable edges are the six edges of 0123 and 05.
The scores are one at 1, 2, 3, 5 and zero elsewhere. With Bob next
this is [the ten-vertex finish](tenL.md), naming 5 as 4 there.

If the next red edge is 46, withdraw the pair 46 with sum zero
before answering. This leaves T with Bob next. If the red edge is
on the ten take 46 in blue and withdraw its endpoints with sum minus
four. We now need a bound of three on T after that additional red
edge, **Alice next**.

In the remaining case Alice has taken $4z$ or $6z$. Answer with its
mate at $z$. Split all remaining crossings from this pair and wait
until Alice plays elsewhere. She may take 46, in which case the
withdrawn sum is zero and Bob plays next on T. Otherwise she plays
on the ten and Bob takes 46. Again we need the bound on T with one
additional red edge and Alice next.

## The bound on T

Take the position T after **any** additional red edge. At 0 there
are four or five free edges. Split two of them and concede the
others. The sum of the present score and free degree at 0 is five,
so this gives a score at most three. On the other nine vertices the
only unavailable edges are those of the triangle 123 and possibly
the additional red. At each of 1, 2, 3 the present score plus the
free degree **on the ten** is seven. At each other vertex of the
nine it is nine. Thus two blue incidences at each triangle vertex
and three at each other vertex on these nine suffice. Bob can achieve
these by the fixed tests below.

## Checks

Keep assertions enabled. Use the checks of the [marked ten replies](even14.md)
and [the ten-vertex finish](tenL.md) together with

```sh
python3 -B twelveL.py
work=$(mktemp -d)
c++ -O3 -std=c++17 twinsleaf.cpp -o "$work/check"
"$work/check"
```

The [enumerator](twelveL.py) uses [the transition helpers](upto21.py).
It checks the 52 red replies missing 0, with 10 immediate marked
positions. The next 1,806 choices give 378 more marked continuations
and 1,428 games on eight. The seven replies at 0 give seven direct
uses of T and 126 waits after one crossing split. Every wait tests
the internal move and all 38 red moves on T. Together with the moves
on T before the wait this gives 665, 2,394 and 1,995 nine-vertex
tests with respectively no extra unavailable edge, an extra one
touching the triangle and an extra one off it.

The [degree driver](twinsleaf.cpp) uses [the fixed recursion](tenof12.md#direct-verification)
with initial slack the free degree less twice the required blue
degree. The five three-edge graphs on eight, ignoring isolates, are
the star, triangle, path of three edges, path of two edges and a
disjoint edge, and matching. On nine the three graphs are as above.
All eight lines must say `verified`. The cumulative counts of checked
red choices and cache misses were 23,176 and 1,392 after the eight-
vertex boards and 7,225,669 and 391,514 at the end.
