# Quadratic delay for commitments to small groups in the maximum-degree game

Fahd AfwAllah

**Abstract.** In the maximum-degree game on a complete graph, how
soon can the second player specify disjoint groups covering almost
all vertices and guarantee a nonpositive final score sum on each?
We give three lower bounds on the time needed in the worst case.
For pairs we use an obstruction on induced trees. For groups of
four, and for mixtures of sizes up to seven, we also require a win
in the degree game. These two bounds use a calculation on sixteen
edges, reproduced in the appendix.

## 1. Game and theorem

In [Erdős problem 778(iii)](https://www.erdosproblems.com/778),
Alice and Bob alternately claim one free edge of $K_n$ until none
remain. Alice starts and plays red. Bob plays blue. Write
$d_v=\deg_R(v)-\deg_B(v)$. Bob wins if his maximum degree is at
least Alice's, equivalently if $\max d+\min d\le0$ at the end,
since the two degrees at a vertex then sum to $n-1$.

A **commitment** specifies disjoint vertex groups leaving at most
$k$ vertices uncovered. Bob must have a strategy ensuring that
each specified group finishes with score sum at most zero against
every continuation. He may use the entire history to decide when
and how to group the vertices, and his subsequent moves can still
depend on Alice's play.

**Theorem.** Let $0\le k=o(n)$ be integral. In each setting below
Alice can prevent such a commitment for at least $1-o(1)$ times
the stated number of moves, counting both colors.

| Allowed groups | Additional requirement for Bob | Moves |
| --- | --- | ---: |
| Pairs, $k=0$ | None | $n^2/8$ |
| Pairs, $1\le k\le3$ | None | $2n^2/(4+k)^2$ |
| Pairs, $k\ge4$ | None | $n^2/(8k)$ |
| Groups of four | Win the degree game | $n^2/(64(k+3))$ |
| Any mixture of sizes 1 through 7 | Win the degree game | $n^2/(196k+672)$ |

In particular the delay is quadratic for fixed $k$. The theorem
does not determine the winner under unrestricted play.

It suffices to test commitments at the end of full rounds, including
the initial position. A commitment with Bob next would survive his
prescribed reply. At each subsequent Alice turn every promised group
must have nonpositive current sum. Indeed Alice can preserve the sum
on any chosen set by always taking a free edge with as many endpoints
as possible in it. The next blue move costs at most that gain.

## 2. A common opening

For positive integers with $2D\le p-1$ and $p<n/2$, Alice can
keep all red edges in a fixed set $P$ of $p$ vertices and all red degrees at most $D$ for
at least
```math
                         pD-p\sqrt{2D}-2
```
moves. To see this, run a virtual game on the $pD$ edges joining
each vertex of a cyclic ordering of $`P`$ to the nearest $`D`$ vertices
in each direction. For virtual blue minus red degrees $`x_i`$ use
$`\Phi=\sum_i(x_i)_+^2`$, with $`x_+=\max(x,0)`$. Take a free virtual
red edge maximizing the sum of endpoint weights $`(x_i)_+`$.
Each round increases $`\Phi`$ by at most four, since
$`(x+s)_+^2-x_+^2\le2s x_++1`$ for $`s=\pm1`$ and the red move
cannot raise a weight. A final red move alone cannot increase
$`\Phi`$.

Play a proposed red edge in reality whenever both endpoints have
real red degree below $`D`$. Record Bob's actual reply virtually if
available, otherwise any free virtual reply. If skipping the red
edge in reality, advance only the virtual game, with arbitrary
blue reply. Omit a virtual reply if no edge remains. Every real
move in the chosen graph has been recorded as occupied before
the next proposal, so proposed edges are free. The real board
has room for all replies.

At completion $`\Phi\le2pD`$ and $`\sum x_i\in\{0,-2\}`$. By
Cauchy–Schwarz,
$`\sum(-x_i)_+\le2+\sum(x_i)_+\le2+p\sqrt{2D}`$.
Charge each skipped red to a saturated endpoint. If $`R_i`$
is its final virtual red degree, at most $`(R_i-D)_+`$ skips
are charged there. By regularity $`2R_i=2D-x_i`$, so the total number
of skips is at most $`\tfrac12\sum(-x_i)_+`$. There are
$`\lceil pD/2\rceil`$ virtual reds. Counting a real reply for
each actual red proves the opening bound.

## 3. Pairs

At a proposed commitment let $U$ be the uncovered set. For
each specified pair $i$ let $D_i$ be minus its current score
sum and $l_i$ the indicator that its internal edge is free.
Its slack $s_i=D_i-l_i$ must be nonnegative at every Alice
turn. If the internal edge is free Alice can take it, gaining
two against a reply worth at most one, then preserve the sum.

Join two pairs in an auxiliary graph if the number of free
edges between them is odd. No subset can induce a tree $T$
on at least two vertices with $s_i\le\deg_T(i)-1$ throughout.
Indeed at a leaf $u$ the slack is zero. Alice plays between
$u$ and its neighbor $v$, forcing a reply at $u$. If Bob
answers between them, the tree and slacks persist. Otherwise
$v$ loses one slack, so it must have had degree at least two.
If Bob used the interior of $u$ or went outside the tree,
delete $u$. The degree and slack of $v$ both dropped by one.
If Bob went to another tree vertex $w$, the leaf changes
neighbors from $v$ to $w$ by inducedness and parity. Both the
degree and slack of $w$ rise by one, and $u$ stays at zero
slack. This would continue indefinitely on a finite board.

Consider the $r$ pairs disjoint from $P$. Form a multigraph
on them from the already played edges, including internal
edges as loops. All are blue. For a component with $t$ nodes,
$e$ edges and $b$ played edges leaving it, the deficits sum
to $2e+b$. This is at least $2t$ except possibly for a tree
with $b\le1$. In a tree all pair interiors are free and the
tree is induced in the auxiliary graph, since each two pairs
originally had four crossings. If $b=0$, the slacks equal the
degrees minus one, impossible even for an isolated node.

Each remaining shortfall is one unit, with one outgoing blue
edge. Charge it to its endpoint's blue degree if uncovered.
For a specified pair $Y$ meeting $P$ that receives $a>0$
such edges, the union of the $a$ trees and $Y$ induces a tree.
Every node except $Y$ has slack equal to its degree minus one,
so $s_Y\ge a$. Thus these shortfalls can be paid from the other
pair deficits. As the total score after a full round is zero,
```math
  2r\le\sum_iD_i+\sum_{u\in U}\deg_B(u)
             =\sum_{u\in U}\deg_R(u).
```
With $j=|U|$ and $i=|U\cap P|$ we have
$r\ge(n-j)/2-p+i$, while the right side is at most $iD$.
Consequently for $D\ge2$,
```math
                 n\le2p+j+i(D-2)\le2p+(D-1)k.
```

For $k\ge4$ choose $p=\lfloor n/4\rfloor$ and
$D=\lfloor n/(2k)\rfloor-1$. For $1\le k\le3$ choose
$p=\lfloor2n/(4+k)\rfloor$ and $D=\lfloor n/(4+k)\rfloor-1$.
These violate the necessary inequality and meet the opening
conditions for large $n$, with $D\to\infty$. Substitution gives
the stated bounds. For $k=0$ take $p=\lfloor(n-1)/2\rfloor$
and simply play inside $P$ whenever possible. There is a free
edge there before each of the first $\lceil\binom p2/2\rceil$
red moves, giving the remaining bound.

## 4. Untouched groups of four

Suppose at an Alice turn there are $h$ promised groups of
four with no incident edge played. Let $Q$ be the other
$q=n-4h$ vertices and $B=-\min_v d_v$. We show that
```math
                         h\ge B+n^{3/4}
```
precludes a simultaneous Bob win for all sufficiently large $n$.
First play all blocks between two of these groups, then each
group's internal block. Bob must answer inside the same block,
since the sums start at zero and he must cancel every incidence
on the groups just touched. Each block has even size.

### Crossing two groups

During the crossings measure scores in units of two, so all
scores are integral after each block. Write a group's sorted
scores as $d,c,b,a$, summing to zero. Call $a$ its height.
Maintain $a+d\ge0$ and, for $a>0$, $a+c\ge1$. Call the group
good if $a+d\ge1$ or $a+c\ge2$.

**Crossing lemma.** Alice can maintain the inequalities on
both groups without decreasing either height, raising their
sum by at least one, or two if both started at zero. If the
larger height increases to at least two, some group at the
new maximum is good. The same holds if that maximum stays
unchanged at a value at least two and already had a good
witness.

Here is the finite proof. Reduce the height to $x=\min(a,2)$,
using these sorted profiles.
```math
 (0,0,0,0),\quad(-1,0,0,1),\quad
 (-2,-1,1,2),\quad(-2,0,0,2),\quad(-1,-1,0,2).
```
Heights zero and one are exact. At height at least two a group
that is not good has scores $(-a,1-a,a-1,a)$ and uses the third
profile. A good group with $a+d=0$ uses the fourth, and any
other good group the fifth. In the two good cases the three
margins $a+d,a+c,a+b$ dominate the corresponding reduced
ones. For the fifth profile this uses that all three are at
least one and sum to $2a\ge4$.

Order the two groups by original heights, larger first. Let
$x,y$ be their reduced heights and $g$ their original height
difference capped at three. A move colors a cell of a four by
four array. At completion add the number of red entries minus
two to each corresponding row or column score. For each profile
let $A$ be the new maximum unless initially good, in which
case use the new score of its original last vertex. Require
the two maintained inequalities with $A$ and the two smallest
new scores. Require nonnegative gains $t=A-x$ and $u=A'-y$
for the two groups, summing to at least one, or two for $x=0$.
Put $v=\max(t,u-g)$. If $x+v\ge2$ and either $v>0$ or some
group originally at the greater height was good, require at
least one group attaining this rise to pass the goodness test
with its provisional height. Each test uses all sixteen edges,
one per turn, with Alice first.

The appendix checks this terminal predicate by backward
induction, with an existential red move and a universal blue
move. It uses all ordered profiles with $x\ge y$, testing
$g=x-y$ for $x<2$ and every $g$ from $x-y$ to three otherwise.
All 54 tests succeed. Gains are at most two, so capping the
gap preserves both the rise and its witnesses.

To lift the result, take $a+t$ as the provisional new height
of the first group, and likewise for the other. In the third
profile neither low entry can finish above one. Thus the
reduced maximum, at least two, occurs at a high entry.
Returning to the original scores raises the two high entries
by $a-2$ and lowers the others by that amount. Each score
plus the provisional height therefore dominates its reduced
counterpart. In the good cases the same follows from the
margin bounds, tracking the original last vertex. These
inequalities persist after sorting. Any actual maximum above
the provisional one automatically gives goodness by integrality.
This proves the lemma.

### Internal blocks

Play crossings between $\lfloor h/2\rfloor$ disjoint pairs
of groups first, then all other crossings. The sum of heights
reaches at least $\binom h2+\lfloor h/2\rfloor$. Hence the
greatest height $H$ satisfies $2H\ge h$. Once it reaches two,
a good group at that maximum persists by the lemma. Choose
such a group $L$ after the crossings.

Return to ordinary scores and fix the current order in each
group. Mark its two lowest vertices. They score at least $-2H$ and $-2H+2$, respectively.
The third scores at least $-2H/3$, since the greatest is at
most $2H$ and the group sums to zero. In each group other
than $L$ take the edge between the marked vertices and then a
second incidence at the lowest, which is still available.
Play the third red arbitrarily. The marked scores are now at
least $1-2H$ and the unmarked ones at least $-2H/3-3$.

In $L$ open on the highest and lowest vertices. If the lowest
had score $-2H$, the second lowest had at least $-2H+4$ by
goodness. Take another incidence at each endpoint of the
opening. Each has two remaining edges and the sets are
disjoint, so first use the set touched by Bob, or either if
he missed both. Otherwise the lowest started at least at
$-2H+2$. Take the edge from the highest to the second lowest.
If blocked, take the remaining incidence at the highest and
then one at the second lowest, which had two left. Thus all
scores in $L$ reach at least $1-2H$, one at least $1+2H$.

### Links to the remaining vertices

For $q=0$ the comparison is strict already. Otherwise each
group has a rectangle of four rows and $q$ columns of links
to $Q$. Bob must still reply in the same rectangle. Write
$\epsilon=q\bmod2$ and $m=q-\epsilon$. A partition into pairs
of moves can be split by Alice as first player. Open one pair,
answer each blue opening by its mate and start a new pair
whenever Bob takes the outstanding mate.

In $L$ pair entries within each row on the first $m$ columns.
If $q$ is odd, pair the last column vertically and start
on the designated high vertex there. This raises that
score by $\epsilon$, costs at most $\epsilon$ on any other
row and at most four on a column.

In any other rectangle fix positive column weights $w_i$ and
sort in decreasing order. Pair the last column vertically if
$q$ is odd. On the first $m$ columns the two marked rows give
identical lists of weights. Set
$\ell=\min(m,2\lceil\sqrt n\rceil)$. Pair the unmarked
entries vertically in the first $\ell$ columns, and pair
consecutive entries in each unmarked row through the rest of
the first $m$ columns.

Alice can split the pairs and each marked list evenly while
taking red weight at least the sum of one list on the two
lists together. Start in the first list, always choosing a
largest remaining weight in the chosen list. Answer blue
moves in pairs by their mates and blue moves in lists in
the same list if possible. Before each blue turn in this
phase the first list has odd size and the second even. When
Bob empties the first, pair the rest of the second in decreasing
order and split all remaining pairs. If $m=0$ just split pairs.
Alice's $j$-th weight in the first list is at least the
$(2j-1)$-st largest original weight. In the second it is at
least the $2j$-th largest during greedy play. After $b$ such
choices, the $i$-th sorted pair there supplies a red weight
at least the $(2b+2i)$-th largest. This proves the claim.

Marked vertices lose at most $\epsilon$, and unmarked vertices
at most $\ell+\epsilon$, leaving all at least $1-2H-\epsilon$
for large $n$ since $2H\ge n^{3/4}$. Let $a_i$ be the column
changes. Vertical pairs cancel. The alternating weight differences
on the horizontal pairs of one row sum to at most
$w_{\ell+1}\le\sum w_i/(\ell+1)$ if $\ell<m$, and vanish
otherwise. Thus $|a_i|\le4$ and
$\sum w_i a_i\ge-\sum w_i/\sqrt n$.

Let $z_i$ accumulate these changes outside $L$, starting at
zero. Use $w_i=e^{-\lambda z_i}$ before each rectangle, with
$\lambda=\sqrt{(\log n)/n}$. Convexity on $[-4,4]$ yields
```math
 \sum_i w_i e^{-\lambda a_i}
 \le\sum_i w_i\left(\cosh(4\lambda)-\tfrac14a_i\sinh(4\lambda)\right)
 \le e^{8\lambda^2+\lambda/\sqrt n}\sum_i w_i,
```
using $\tanh t\le t$ and $\log\cosh t\le t^2/2$ for $t\ge0$.
There are at most $n$ rectangles, so
$z_i\ge-(\log q)/\lambda-8n\lambda-\sqrt n$.

On the remaining free edges inside $Q$, let $x_i$ be the
additional blue minus red degree and $t_i$ the additional
incidences. Use weights $e^{\lambda x_i}/(\cosh\lambda)^{t_i}$.
Alice takes an edge of largest endpoint weight sum. Red and
blue multiply their endpoint weights by $1-\tanh\lambda$
and $1+\tanh\lambda$ respectively, so the total never
increases over a round or last red move. Thus
$x_i\le(\log q)/\lambda+n\lambda/2$. Every vertex of $Q$
finishes at least at
```math
   -B-4-\tfrac{21}{2}\sqrt{n\log n}-\sqrt n
                       \ge1-h\ge1-2H
```
for large $n$. The designated vertex reaches $1+2H+\epsilon$
while the minimum is at least $1-2H-\epsilon$. This proves
the assertion about untouched groups.

## 5. Counting the untouched groups

Apply the opening of Section 2. At a proposed commitment the
total deficit of the groups equals the uncovered score sum,
at most $kD$. Every touched group without red incidences has
deficit at least one. At most $p$ groups touch red.

Every union of untouched groups must have an even number of
internal edges. Alice could play those edges to exhaustion,
each red gain of two requiring an internal reply since a
positive sum on the union cannot be allowed. Thus among sizes
one to seven only one, four and five are possible for untouched
groups. At most one is odd, by applying the same test to two
odd groups.

Use $s=4$ or $7$ for the maximum permitted size, and $e=0$
or $5$ respectively for the maximum number of vertices in
untouched odd groups. With $q,B$ as in Section 4,
```math
 q+4B\le sp+[sk+4(s-1)]D+k+s+e .
```
Indeed if a vertex at $-B$ belongs to a group of deficit $c$,
then $B\le c+(s-1)D$. Apart from that group at most $kD-c$
groups without red have been touched. Thus
$q\le s(p+kD-c+1)+k+e$, giving the inequality since $s\ge4$.
If the vertex is uncovered, the group deficit is at most
$kD-B$ and the same bound follows.

Take $N=\lfloor n-k-s-e-4n^{3/4}\rfloor$ and
```math
 p=\left\lfloor\frac{N}{2s}\right\rfloor,\qquad
 D=\left\lfloor\frac{N}{2[sk+4(s-1)]}\right\rfloor .
```
Then $q+4B\le n-4n^{3/4}$, giving $h\ge B+n^{3/4}$.
We have $N\sim n$, $D\to\infty$ and $2D\le p-1$ for large
$n$. The opening therefore lasts at least
$(1-o(1))n^2/(4s[sk+4(s-1)])$ moves. Substituting $s=4,7$
gives the last two bounds and proves the theorem.

**Disclosure.** OpenAI Codex (GPT-6) and its agents developed
these proofs and computations. No human or formal verification
is claimed.

## Appendix. Complete crossing check

Save the following as `crossing.cpp` and run

~~~sh
c++ -O3 -std=c++17 crossing.cpp -o crossing
./crossing
~~~

The output is `verified 54 10914847`. Each edge has one ternary
digit for free, red or blue. The table is cleared between tests.
The second count totals distinct nonterminal states evaluated
across the tests.

~~~cpp
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

using Row = std::array<int, 4>;
constexpr Row rows[] = {
    {0, 0, 0, 0}, {-1, 0, 0, 1}, {-2, -1, 1, 2}, {-2, 0, 0, 2}, {-1, -1, 0, 2}};

bool good(const Row &r, int a) { return r[0] + a >= 1 || r[1] + a >= 2; }

struct Result {
  int gain;
  bool valid, strong;
};

Result next(const Row &old, Row after) {
  int nominated = after[3];
  std::sort(after.begin(), after.end());
  int a = good(old, old[3]) ? nominated : after[3];
  return {a - old[3], after[0] + a >= 0 && (!a || after[1] + a >= 1),
          good(after, a)};
}

Row x, y;
int gap;
bool terminal(int red) {
  Row p = x, q = y;
  for (int i = 0; i < 4; ++i) {
    p[i] -= 2;
    q[i] -= 2;
  }
  for (int i = 0; i < 16; ++i)
    if (red & (1 << i)) {
      ++p[i / 4];
      ++q[i % 4];
    }
  Result a = next(x, p), b = next(y, q);
  if (!a.valid || !b.valid || a.gain < 0 || b.gain < 0 ||
      a.gain + b.gain < (x[3] == 0 ? 2 : 1))
    return false;
  int rise = std::max(a.gain, b.gain - gap);
  bool keep = good(x, x[3]) || (gap == 0 && good(y, y[3]));
  if (x[3] + rise >= 2 && (rise > 0 || keep))
    return (a.gain == rise && a.strong) || (b.gain - gap == rise && b.strong);
  return true;
}

constexpr int size3 = 43046721; // 3^16
unsigned char memo[size3];
int power[16];
long long states;

bool solve(int red, int blue, int key, bool alice) {
  if ((red | blue) == 65535)
    return terminal(red);
  if (memo[key])
    return memo[key] == 2;
  ++states;
  for (int i = 15; i >= 0; --i) {
    int move = 1 << i;
    if ((red | blue) & move)
      continue;
    bool value = alice ? solve(red | move, blue, key + power[i], false)
                       : solve(red, blue | move, key + 2 * power[i], true);
    if (value == alice) {
      memo[key] = 1 + alice;
      return alice;
    }
  }
  memo[key] = 2 - alice;
  return !alice;
}

int main() {
  power[0] = 1;
  for (int i = 1; i < 16; ++i)
    power[i] = 3 * power[i - 1];
  int cases = 0;
  for (Row p : rows)
    for (Row q : rows) {
      x = p;
      y = q;
      if (x[3] < y[3])
        continue;
      int low = x[3] - y[3], high = x[3] == 2 ? 3 : low;
      for (gap = low; gap <= high; ++gap) {
        std::memset(memo, 0, sizeof memo);
        if (!solve(0, 0, 0, true))
          return 1;
        ++cases;
      }
    }
  std::printf("verified %d %lld\n", cases, states);
}
~~~
