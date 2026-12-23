# A fresh spoke in the last center interruption on twelve

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In $Y_3$ of [the marked reduction](upto21.md), the unavailable edges
are 02, 03, 04, 05, 06, 12. The scores are $3,-1,0,1,1,1,-1$
at 0 through 6 and zero elsewhere. Bob plays next. We use
[the signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** Bob wins $Y_3$ by taking 07.

Vertices 6 and 7 now have score minus one each, with only their
edges to 0 occupied. To withdraw a pair split the two crossings to
every common free neighbor. An exception for two unmatched crossings
is specified below.

## Waiting on 67

If Alice takes 16 or 17 take the other. The sum at 6 and 7 is
unchanged. Split their remaining crossings, leaving 67 free. Wait
until the first move off the splits. In this way we reach the same
two cases as if Alice had played directly on 67 or on the ten other
vertices after 07.

* On red 67 withdraw the pair at sum zero and take 01. This leaves
  the ten with 01 through 05 and 12 unavailable, scores
  $1,-2,0,1,1,1$ at 0 through 5, zero elsewhere, Alice next.
  Use [the ten-vertex finish](tenY.md).
* On a red edge $f$ among the other ten take 67 and withdraw the
  pair at sum minus four. Use the bound below.

The only remaining moves immediately after 07 are $qt$ for
$`\{q,w\}=\{6,7\}`$ and $t$ outside 0, 1, 6, 7. Take $1w$.
Withdraw 1 and $w$ at sum minus four, splitting 01 with $2w$
in addition to the common-neighbor splits. Charge one point
each at 0 and 2, covering both orientations.

## The bound when the pair sums to minus four

One score of the pair is at most minus three by odd parity.
Their sum covers a maximum there. To handle any other maximum
it suffices to bound the scores on the other ten by three.
Split the remaining free spokes at 0 in pairs, conceding the
last if necessary.

After blue 67 the score of 0 is two and five spokes remain, or
three and four remain if $f$ is a spoke. On the other nine
there is one hole 12, and also $f$ if not a spoke. At each leaf
the current score plus free degree on the ten is nine, except
for 1 and 2 where it is seven. Thus three blue edges per leaf
on the nine suffice, with two sufficient at 1 and 2.

After blue $1w$ the score bound at 0 is three, including 01,
and four spokes remain. On the nine only $qt$ is missing. Each
leaf's score bound plus free degree, including any remaining
spoke, is at most nine. Again three blue edges everywhere on
the nine suffice. This applies also to $t=2$.

With just one hole use the [first nine-vertex test](u9.cpp).
With two holes use the [two tests](sevenY.cpp) below. This
proves the proposition.

## Checks

Keep assertions enabled and use the checks of
[the ten-vertex finish](tenY.md) and [the nine-vertex test](upto21.md#checks),
together with

```sh
python3 -B sevenY.py
work=$(mktemp -d)
c++ -O3 -std=c++17 sevenY.cpp -o "$work/check"
"$work/check"
```

The [enumerator](sevenY.py) checks all 59 replies and the 41
continuations outside the splits after each choice of 16 or 17.
It checks three arrivals at the ten-vertex finish, 31 one-hole
tests and 42 and 63 cases with adjacent and disjoint holes
respectively.

In the [degree driver](sevenY.cpp) give labels 0 and 1 to the
endpoints of 12, choosing 0 for the common endpoint if the holes
meet. The holes are then 01 and either 02 or 23. Use
[the fixed recursion](tenof12.md#direct-verification) with slack
equal to the free degree less twice the demand on these 34 moves.
Both lines must say `verified`. The cumulative counts of checked
red choices and cache misses were 5,423,853 and 281,822 after the
first, then 6,408,556 and 330,644.
