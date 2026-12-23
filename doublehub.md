# Interruptions meeting pairwise while playing at either center

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let Alice open $xy$ in red. Call the other $m=n-2$ vertices leaves and all remaining edges at $x,y$ spokes. A red edge between leaves played while **any** spoke remains free is an interruption.

**Theorem.** For $n\ge7$, Bob can win if any two interruptions intersect. The interruptions may form a star of arbitrary size with no center announced, or a triangle. Alice can play at either center $x,y$ throughout and is unrestricted after the last spoke.

Use the [two-center spoke rule](double.md). Write $p$ for an involution pairing the leaves with one fixed point if $m$ is odd and none otherwise. Denote $p(a)$ by $a'$. Pair the spokes at each center by leaf partners. At the possible fixed leaf pair its two spokes together. Bob opens a spoke pair in blue. On a red spoke in an intact pair answer with its mate. On the outstanding mate open another pair if possible. Respond to each interruption on the leaves, as specified below. Thus the last spoke is red and Bob starts the remaining game on the leaves.

Scores are red degrees minus blue degrees. The centers finish at $1,1$ if $m$ is even and $0,2$ in either order if $m$ is odd. The spoke contributions to the leaves cancel in each pair of partners and vanish at a fixed point.

## Interruptions

An edge fixed by $p$ is the edge joining two partners. Ordinary play answers every nonfixed edge with its image. We change the [star correction](coverodd.md) to delay prevention and allow one fixed point. Each exceptional configuration has a fixed edge and an unmatched nonfixed edge meeting it. The image of the unmatched edge stays free until a stated change. All other occupied orbits have opposite colors, except for one case with two blues described below.

Two intersecting red edges determine the hub $a$ of a star. If a red edge subsequently misses that hub, it must be the third edge and complete a triangle. No later interruption is possible then.

### While there is a hub

**Prevention.** If the first $m-2$ interruptions form a star of hub $a$ with $a\ne a'$ and none was fixed, answer the last of these by taking $aa'$ blue instead of the ordinary image. This is possible since the ordinary responses were nonfixed. That last red edge is unmatched. There are no further interruptions, since $m-2\ge3$ and every possible edge at the hub is taken.

**A later fixed edge.** Suppose $aa'$ is red after at least one previous interruption, with $a$ the hub. Until this moment all moves were ordinary. By prevention at most $m-3$ earlier red edges at $a$ have been played. Of the $m-2$ orbits joining this pair to the other leaves at least one is intact. Each such orbit contains exactly one edge $aw$. Take this edge in blue as the correction. Its image $a'w'$ misses the hub and stays free during the star. This also works for $w=w'$.

**A fixed first edge.** On $aa'$ choose an endpoint $a$ and take $aw$ in blue with $w$ in a different two-element pair, possible for $m\ge5$. If the hub is $a$, the image stays free during the star. If it is $a'$, use ordinary play except at its first contact with $w,w'$.

* On $a'w'$ the edge $aw$ becomes its paid image. Take $a'w$ blue as the new unmatched edge.
* On $a'w$ take $a'w'$ blue. The two blues $aw,a'w'$ form a whole orbit and the unmatched edge is now the red $a'w$.

Before contact the other three edges between these two pairs are free, since all other red moves had to be at $a'$ away from $w,w'$ and all responses were their images. In either case the free image after contact is $aw'$, which misses the hub. There are no further changes during a star.

### Closing a triangle

Prevention cannot have occurred before the third move. If the third edge is nonfixed and its image is free, answer with that image. If the third edge is fixed, all earlier moves were ordinary. If the third edge takes the free image of an unmatched **blue**, that blue is now its ordinary response. These last two cases leave just one fixed red edge $aa'$ without a response. In each case two nonfixed orbits have been used and $m-2\ge3$ orbits join the fixed pair to the outside. Take any $aw$ in an intact one as the new unmatched blue. No interruption remains.

For completeness the unmatched **red** case with a whole blue orbit cannot lead to a triangle. The only possible closing edge after $aa',a'w$ would be $aw$, already blue. The listed cases therefore exhaust the moves.

## Comparison

After the spokes let $c$ be the current leaf scores. For ordinary play $c+p(c)$ is zero. When there is one fixed red edge $aa'$ and an unmatched blue $aw$, the entries are one at both $a,a'$ and minus one at both $w,w'$, counting the latter twice if $w=w'$. For prevention the signs reverse. With a whole blue orbit between two pairs and one unmatched red cross edge the sum is the same as for one unmatched blue, as the whole orbit contributes minus two at all four vertices and the red cross edge adds one to each, on top of the fixed red edge.

Match the free boards in two plays by $p$, redirecting the free image of the unmatched edge to itself. For the two plays in opposite colors the final score sum, after relabeling one play, is the preceding vector plus or minus the difference between the incidences of the unmatched edge and its image. Thus it is zero or has one entry two and one minus two. This includes the fixed point, whose incidence cancels in the difference.

By the [comparison inequality and strategy stealing](two_even.md#a-comparison-up-to-one-edge), Bob moving first can force the maximum plus minimum on the leaves to be nonpositive. Otherwise two linked strict red wins would require the sum of the two largest entries of the linked vector to be at least four.

There are at most $m-1$ interruptions, leaving at least $(m-1)(m-4)/2\ge2$ moves. For even $m$ the final scores are odd, so some leaf has score at most minus one. For odd $m$ the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) excludes the all-zero outcome. Thus some even score is at most minus two. Either bound covers both centers, proving the theorem.

## Checks

Run `python3 -B doublehub.py`. The [enumeration](doublehub.py) checks every next permitted red interruption at each reachable state of this deterministic rule for $5\le m\le11$. It checks legality, free edges and both signs in the comparison. The state counts are 87, 276, 566, 1,437, 2,885, 6,926 and 13,928. Spoke choices do not enter these states since their contributions cancel in the comparison.
