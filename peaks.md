# Guaranteed degrees and the choice of a threshold

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) Alice
starts on a complete graph. She and Bob alternately take one
unused edge until none remain. Write $R,B$ for the final maximum
degrees in their respective graphs. Alice needs $R>B$. The results
below give necessary conditions for winning strategies and bounds
on individual degrees. The comparison for all orders remains open.

## One maximum at a time

Let $a_n,b_n$ denote the greatest maximum degree that a player
can guarantee for their own color against unrestricted play on
$K_n$, moving first and second respectively.

* [The two values coincide](singlepeak.md) outside
  $O(\sqrt{N\log N})$ orders through $N$. The key transfer is
  $b_{n+2}\ge a_n+1$.
* [The same estimate holds](marginpeak.md) with the added
  requirement of losing by at most one, or at most any fixed
  positive number of degrees. A [different transfer](bothpeaks.md)
  works for utilities nondecreasing in both maxima. It exchanges
  the two roles.
* [For almost all orders](latepeak.md), a hypothetically winning
  Alice strategy has two plays with a common history through her
  $r(n)$-th move, for any $1\le r(n)=o(\sqrt{n/\log n})$.
  One has $B<R\le a_n$ and the other $a_n\le B<R$. No
  threshold separating the degrees can be fixed by that time.
* [After a triangle](neighborpeaks.md) a winning Alice strategy
  would admit two wins by one with consecutive values of $R$,
  even with the three moves fixed. This last assertion holds
  for every $n\ge4$ and allows prescribing Bob's next edge in
  one of the plays.

## Many vertices at once

At a vertex write $d$ for the specified player's degree minus
the other player's degree. These results allow either move order.

* [A convex penalty and a random walk](walkpeaks.md) give at least
  $N/1000$ vertices with $d\ge 3\sqrt D/10$ on every simple
  $D$-regular graph of sufficiently large degree on $N$ vertices.
  The random walk defines a deterministic strategy. The argument
  extends [Beck's variance method](https://doi.org/10.1017/CBO9780511735202.008).
* [A quartic potential](quartic.md) gives simultaneous bounds
  for both signs starting at $N=2048$. In particular even pairs
  chosen after the last move must be numerous to cover all large
  scores with nonpositive pair sums.
* [A ceiling for individual vertices](lasting.md) together with
  [a bound on sums over pairs](ceilingpairs.md) leads to a lower
  bound on the time needed to declare both. For a common fixed
  signed ceiling $C\ge1$ and nonpositive pair sums, Alice can
  delay such a commitment by Bob for at least
  $(1-o(1))n^2/(2(C+1)^2)$ moves, counting both colors. This
  allows any number of unpaired vertices subject to the ceiling.

All arguments here are analytic. Run `python3 -B walkpeaks.py`
for numerical checks of the integral and sample checks of the
finite identities, with assertions enabled.
