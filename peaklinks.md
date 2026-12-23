# Peaks touching the deficient trees

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) under both strategy
hypotheses at maximum deficiency two, with smallest maximizing set
$K$ on the demanded vertices consisting of two trees. Use
[the notation on the exterior](outsideblue.md), considering only
vertices incident with an edge wholly outside $K$. As in
[the peak bound](outsidepeaks.md), suppose
```math
  \Delta_i=t_i-\deg_K(i)\ge2
    \quad\text{if } b_i>0\text{ or }s_i>0.
```
Call a vertex of positive initial score a peak and write $h$ for
the sum of those positive scores. We know $h\ge3$.

**Theorem.** If $h=3$, there are three peaks, each of score one
with exactly one neighbor in $K$.

## A prescribed blue link

In [the comparison of two games](outsidepair.md#an-asymmetric-projection-test)
omit the whole exterior $S$. We can also make the following choice.
Give both players specified **second**-player strategies on $S$,
Alice in I and Bob in II. Prescribe **any single blue edge**
in the common coloring of the remaining moves $R$. The same
impossibility holds. Namely the choices cannot guarantee that a
heavy I implies a heavy II in every comparison with this prescribed
blue edge.

Indeed project Bob's strict second-player strategy in I onto
$R$, supplying Alice's responses in $S$. Project Alice's
second-player strategy preventing a heavy win in II onto $R$
using Bob's replies in $S$. As both parts are even these two
projections are second-player strategies and extend to the stated
outcomes. The first is necessarily heavy since exactly half the
exterior moves are red, as in the original comparison.
Oppose the two projections on $R$, starting Bob at the prescribed
edge by [the exact spare rule](criticaltime.md#a-prescribed-red-edge).
This realizes simultaneous plays of I and II with the prescribed
blue edge, giving the impossibility.

Suppose just one peak $v$ touches $K$. Prescribe one of its
links blue in $R$. On $S$ in I give Alice the usual assignment
for the demands $b_i$. In II it suffices to meet the blue demands
```math
 b_i+\max(0,s_i)-\mathbf1_{i=v}.
```
Indeed at $v$ the prescribed blue already saves two points.
This keeps every affected score in I at least minus two and
in II at most two, giving the forbidden implication.

The demand increase from the original Hall assignment totals
two, so the maximum deficiency in II is at most four. If $v$ has
two neighbors in $K$ then $s_v=2$ and $\Delta_v=2$, a case we
treat separately below. Otherwise $v$ has one such neighbor, so
$\Delta_v=1+s_v$. The remaining two units of increase either
fall at two vertices of slack one or at a single vertex of slack
zero. Indeed each unit at a distinct vertex gives slack one
since the original exterior slack there was three, while a
double increase is at an unlinked peak of score two and original
slack four. Every other slack at positive demand is at least two.
The [four-unit lemma](fourlocal.md) meets these demands as second
player, a contradiction.

## A peak with two links

Suppose now that some peak $v$ has two neighbors in $K$. Since
$s_i\le2$, it has score two and $\Delta_v=2$. There is just
one other peak $w$, of score one. Use the original comparison,
with Alice second in I and **Bob first** in II on the exterior,
without prescribing a common move.
In I increase $b_v$ by one. The new demands have maximum deficiency
at most two with just one zero of slack and every other slack
at least two on positive demands. Thus Alice can meet them.

In II ask for $b_i$ blue edges, increasing this requirement by
one at $v$ and by one at $w$. At $v$ this leaves at most
$b_v+1$ exterior reds, since there are $2b_v+2$ incident
exterior moves. Thus the score there cannot rise from I to II.
All other affected scores are at least minus two in I and at
most two in II. Once again the implication would follow.

To meet these demands, Bob can open at $w$ to reduce maximum
deficiency to at most two, by the
[second local choice](outsidepeaks.md#local-choices).
It applies since there are two unit increases and the original
exterior slack at $w$ is at least two. The only possible zero is
now at $v$ and the only possible vertex of slack one other than
$v$ is $w$. Thus the two-unit result cited there applies. This
contradiction excludes the two-link peak altogether. Combined
with [the earlier exclusion of no links](outsidepeaks.md#no-peaks-adjacent-to-the-trees)
and the first case above, this leaves at least two peaks
attached to $K$, each by one link.

## Exactly two linked peaks

Suppose there are exactly two such peaks. First suppose some two
peaks are adjacent. Have Bob open on their common edge in II,
asking throughout for $b_i+\max(0,s_i)$ blue incidences. Use the
original comparison with the standard red assignment in I.
The maximum deficiency in II after the opening is at most three.
Indeed the new demands initially exceed the red demands by three
units, so a subset containing both endpoints has lost three from
at most six. A subset missing one end started at most at four
and loses at least one if it meets the edge. A subset missing
both started at most at two. These bounds concern the remaining
positive demands.

The initial slacks for the blue demands at the peaks are
$-1,0$ if they have scores two and one, and $0,0,1$ if all
three have score one. In either list adding one at both ends
of the opening gives positive slacks with at most three ones,
or one zero and at most one vertex of slack one. Other slacks
at positive demands are at least two. The [four-unit lemma](fourlocal.md)
and [the three-unit result](thirdboard.md) therefore suffice
after the opening, a contradiction.

Finally suppose no two peaks are adjacent. Prescribe a common
blue link at the peak of score two if present, and otherwise
at either linked peak. As with just one linked peak this leaves
a total demand increase of two and maximum deficiency at most
four in II. The two remaining units of increase fall at the
other linked peak with initial exterior slack two, and at a
peak with initial exterior slack three. After increasing demands
the two slacks become zero and one. These vertices are nonadjacent,
so the [separated-slack lemma](isolow.md) applies. This rules
out the last case and proves the theorem.
