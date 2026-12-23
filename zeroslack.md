# Allowing a score of minus two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md) with $2r$ edges. Assume Bob can force a strict win as second player but cannot force a heavy win as first player. Let $D$ denote the maximum deficiency over subsets of the positive demands $Y$.

**Theorem.** Neither of the following is possible.

1. $D=1$ and every initial score is at least minus two.
2. $D=2$, there are more than $r$ active vertices, and every initial score is at least minus one except possibly one vertex of score minus two.

## An opening and three moves left unassigned

[The finite classification](twoactive.md) lets us take $r\ge7$. Let $n$ count the active vertices. We have $d(V)=2r+2-2n$, so in both cases $n\ge r+1$. The sum of the demands is $2r+1-n\le r$.

Write $K$ for the intersection of the subsets of $Y$ attaining the maximum. By supermodularity it also attains the maximum. All slacks $t_i=s_i+2$ are nonnegative. Thus $K$ contains an edge, and in the second case it has at least four vertices since $e(K)\ge |K|+1$.

Open at **any** edge within $Y$ meeting $K$. This is a saving of one red move. The maximum remaining deficiency is at most $D-1$, since all sets of maximum deficiency met this move. Drop satisfied vertices as in [the incidence lemma](almosthall.md). A remaining maximum of one can only occur in the second case, and the lemma applies with at most one zero slack. It saves a second move, contradicting [the timing restriction](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). Thus the remaining demands admit a pairing. If $n>r+1$ even the first saving suffices for the timing contradiction, so $n=r+1$.

There are $2r-1$ moves still free, Bob next, with $r-2$ units of demand. The proof of [the three unassigned moves lemma](nopending.md) applies without change. Indeed there are exactly three unassigned moves, all opening red incidences reduced demands, and a further saving at any time during the pairing would reach all demands by red move $r-2$. These are the only counts used in that argument. Hence at most two vertices still have positive demand, meeting at least $2r-2$ free edges if there are two.

## The same two vertices survive every opening

One vertex could have at most $\lfloor r/2\rfloor$ remaining demand by the pairing. Thus exactly two remain, and each has demand at least
```math
 r-2-\lfloor r/2\rfloor\ge2.
```
Call them $A,B$. They therefore survive **every** permitted opening since each such move decreases a demand by at most one.

Each has original degree at least $r-1$ since at most $r-1$ edges can meet its partner alone. In particular $A$ misses at most one other vertex. An opening touching $A$ and meeting $K$ exists. Indeed if $A$ is outside $K$ it has a neighbor inside since $|K|\ge2$. If inside, it has an internal neighbor by minimality of $K$ and nonnegative slack.

After this opening the pair still meets at least $2r-2$ edges. Thus originally it met $2r-1$, giving all possible edges incident to the pair. Both vertices are universal. There is only one further edge $cd$ outside the pair. Its ends have degree three, so both have odd, nonnegative slack. No set outside the pair can be deficient. In particular $K$ meets the pair.

## Playing first in blue

Now open red on $AB$. The same argument leaves only $A,B$ demanded. As this move met no other vertex, they were the only original positive demands. This excludes the second case. In the first case the two demands sum to $r$, each at most $r/2$ by nonnegative slack and degree $r$. Both initial scores must therefore equal minus two.

Instead play Bob first, taking $AB$ in blue. Split the two links to each other active vertex and leave $cd$ red. To ensure the splits if Alice takes $cd$ early, Bob opens a pair, answers fresh openings by their mates and opens a new pair on each capture until done. The centers finish with sum minus six, so one is at most minus four and covers the other strictly. Every other active vertex has $W_i=1$ and has received one red link, plus possibly $cd$. Thus these scores are at most two and are also covered strictly. This forces a heavy win with Bob first, a contradiction.
