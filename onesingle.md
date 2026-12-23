# A single sufficient incidence game for orders twenty and twenty-one

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win19.md#1-the-comparison) for
[Erdős 778(iii)](https://www.erdosproblems.com/778). Fix $m=12$ or $13$.
On $m$ vertices choose $x,a,b$ distinct and play the following game.

* Only $xa,xb$ are unavailable. The scores are **three** at $x$,
  **one** at $a,b$ and zero elsewhere.
* There is also one single move $s$ at $x$. This move adds one at
  $x$ if red and subtracts one there if blue. Other moves have the
  usual two incidences.
* Alice opens in red. Bob plays blue and must leave $ab$ alone while
  $s$ is free. Alice may take either move at any time.

**Conditional theorem.** If Bob can guarantee a nonpositive sum of the
largest and smallest final scores in this game, he wins the ordinary
game on $K_{m+8}$. The task has 65 moves for $m=12$ and 77 moves for
$m=13$. It is a sufficient condition. No win in this task is assumed
to be known.

We derive all three hypotheses W, D and X of
[the marked reductions](upto21.md). A useful convention is to book
only two points at $x$ at the start, then book **two** on red $s$
and zero on blue $s$. Final scores are unchanged by this convention,
which we use throughout. In each simulation both players take the
same ordinary edges except where specified. The comparisons below
are coordinatewise and therefore work with every continuation.

## W and X

W has $xa,xb$ red, exactly the initial scores in the new convention.
Simulate the single in addition to the real board. If Bob plays the
single in the simulation, play a spare real blue edge and keep it
free in the simulation. Whenever the simulation asks for a real blue
edge already taken, play another spare in the same way. All actual
red moves are still available there. Finish the simulation
hypothetically after real play ends. Every simulated ordinary blue
move is blue in reality. A possible red single can only increase
the virtual score.

For X take $xa$ red with an extra two at $x$. Represent the real
edge $xb$ by the virtual single. These boards now have the same size.
If $xb$ is red the resulting scores agree. If it is blue the real
scores are smaller by two at $b$ and otherwise equal.

## D

Take $ab$ red with an extra two at $x$. All initial scores agree
under the convention. The two real edges $xa,xb$ must represent
the virtual moves $ab,s$. Do not assign them in advance. Use common
labels on every other move throughout the game.

If Alice enters these two moves first, name her real edge $xa$,
exchanging the roles of the letters $a,b$ in the following calculation
if necessary. Feed $ab$ to the simulation in red and use $xb$ for $s$.
If Bob enters first, his virtual move has to be $s$. Play $xa$ in
blue and use $xb$ for $ab$. No exchange of labels on earlier moves
is needed. No matter how long the two moves are separated, each
player's choice has a free counterpart at every stage.

Here are the real and virtual contributions on $x,a,b$, with the
moves written in order of play on these two slots alone.

| Real | Virtual | Real contributions | Virtual contributions |
| --- | --- | --- | --- |
| red $xa$, red $xb$ | red $ab$, red $s$ | $(2,1,1)$ | $(2,1,1)$ |
| red $xa$, blue $xb$ | red $ab$, blue $s$ | $(0,1,-1)$ | $(0,1,1)$ |
| blue $xa$, red $xb$ | blue $s$, red $ab$ | $(0,-1,1)$ | $(0,1,1)$ |
| blue $xa$, blue $xb$ | blue $s$, blue $ab$ | $(-2,-1,-1)$ | $(0,-1,-1)$ |

In all four cases the real scores are bounded above by their virtual
counterparts. This proves D and hence the theorem.

## Scope of the restriction

For the D simulation it actually suffices that the two virtual moves
never occur in the order **blue** $ab$ and then **red** $s$.
If both are blue in that order the last row still applies to the
contributions. Use the same assignment as in the last row with the
two real edges exchanged. This equivalent outcome requirement for
the proof can be less convenient to check. Indeed an earlier blue
$ab$ with $s$ still free always allows Alice to take $s$ next.

If the prohibited order occurs, neither choice of real spoke for
the blue $ab$ can yield the same coordinatewise guarantee. For example
taking $xa$ blue and then $xb$ red gives $(0,-1,1)$ against $(2,-1,-1)$.
Only this direct representation is at issue here.

The [check](onesingle.py) runs with `python3 -B onesingle.py`. It
compares the ordinary move sets and the local changes, including
both orders, all choices for Alice's first spoke and either choice
for Bob in the D simulation. It also checks the failure of both
assignments for the prohibited order. It does not search for a win
in the incidence game.
