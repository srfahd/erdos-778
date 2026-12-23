# Keeping two crossings available until the second red edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
and the [fourteen-vertex interruptions](mark16.md). A withdrawn
pair of sum at most minus four at the end covers a maximum there
and has a member scoring at most minus three by odd parity.
On the other vertices Bob seeks a ceiling of three off disjoint pairs
of nonpositive sum.

## A reply before withdrawing

In $Y_2$ on fourteen consider
```text
01  05/16  06/07  1z/17
```
where the first blue move is 01, followed by three red/blue rounds.
Here $z$ is one of 3, 4, 5 or a fresh leaf. The scores are
$3,-3,0,1,1,1,0,-2$ through 7, with one more at $z$ and all
other scores zero. The sum on 17 is minus five. Its crossings
to the other vertices can be split except 27, 67 and $z7$.
Here and below any completed splits from 17 to its common free
neighbors can be ignored.

Suppose Alice plays an edge $f$ between leaves of the surviving
star, avoiding both 2 and 6. **Take 26.** This pair now has sum
minus two. Split 27 with 67 and split all remaining pairs of
crossings from 26 to common free neighbors. Choose a fresh $x$
outside $f$ and split $z7$ with $zx$. This gives at most minus
four on 17, leaves the score of $z$ unchanged by the split and
costs at most one at $x$.

Ten vertices remain. The only unavailable edges are 03, 04,
05, $f$ and $zx$. Maximum degree in these holes is at most
three. They cannot form a diamond because $x$ has degree one.
At each vertex the current score bound plus free degree is at
most nine. In particular at $z$ the loss of the free edge $zx$
pays for the unit from $1z$. Thus three blue incidences at each
vertex suffice by the [five-hole theorem](fiveholes.md).

## When the red edge touches 2 or 6

Instead let $f$ meet 2 or 6 and take $z7$. This cancels the
extra point at $z$. Even if Alice gets both free links 27, 67
the withdrawn sum on 17 ends at most minus four. We keep both
links available.

Here is the precise sufficient condition. On twelve vertices 0
scores three, with five occupied spokes including those to 2
and 6. The only other occupied edge is a red edge $f$ between
leaves meeting at least one of 2 and 6. There are two additional
playable links, one at 2 and one at 6, with no bound needed at
the outer endpoint. Alice moves next. In an external score count
every free spoke and both links as red and exclude $f$. Every
leaf has external score at most one. A leaf of external score at
most minus one is called reduced. The same result holds for seven
occupied spokes and at least one reduced leaf with occupied spoke
other than 2 and 6.

While a red move is at 0, answer there. Each such round adds
a reduction on a new occupied spoke. At two reductions simply
concede the links, using the [two-reduction rule](mark16.md#bounds-on-twelve).
If Alice takes either link before playing a second edge among leaves,
take the other link. This gives external score at most minus one
at its endpoint. Use the same two-reduction rule, or
[the five-spoke rule](center14.md#the-ceiling-on-twelve) if still
at five occupied spokes.

Otherwise Alice plays another edge $g$ between leaves. Let $D$
consist of the three or four ends of $f,g$. With five occupied
spokes there are six free ones. Join two leaves off $D$ with
free spokes and withdraw them at sum at most zero. Split their
spokes together. With seven occupied spokes instead use two
leaves with occupied spokes outside $D$ and different from
2 and 6. They exist since at least one of 2 and 6 is in $D$.
Again join and withdraw them at sum at most zero. In either
case split their remaining crossings to common neighbors
and split the remaining spokes at 0 in pairs.

Nine leaves remain, with $f,g$ unavailable. The two links
are still playable, and at least one touches $D$. Three blue
incidences at each leaf, including the links, give the desired
bound since $1+8-2\cdot3=3$. The following check proves this
simultaneously for all the leaves.

## Verification

Run the [degree checker](mobile.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 mobile.cpp -o "$work/check"
"$work/check"
```

Label the leaves 0 through 8 and give a new vertex 9 demand zero
and just the two playable links. The [direct recursion](tenof12.md#direct-verification)
uses slack equal to free degree minus twice the remaining demand.
For the path 01, 02 the link ends can be 13 or 03 (one outside),
12 or 01 (both inside), up to symmetry. For disjoint 01, 23
they can be 01, 02 or 04, according as they meet one edge twice,
both edges or exactly one vertex on the edges. All seven lines
must say `verified`. One run gave 104,561,295 checked red choices
and 5,168,527 cache misses.
