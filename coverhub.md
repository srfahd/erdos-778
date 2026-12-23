# Two unrestricted leaves and a star with a disjoint matching

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) suppose $n$ is odd and $n\ge7$. After the first red edge $xy$, Bob chooses any third vertex $t$ and takes $yt$ in blue. Put $`U=V\setminus\{x,y,t\}`$.

**Theorem.** Bob wins if among the red edges **inside $U$** played while a spoke at $x$ is still free, at most one vertex appears more than once. Its degree and identity are unrestricted. Moves at $y,t$ are completely unrestricted, and once the star fills every move is unrestricted.

In particular this includes all interruptions covered by two leaves if one covering leaf is announced before Bob's first move. He makes it $t$ unless it is already $y$. It also allows a disjoint matching away from that cover.

## Separating the two leaves

Treat each $yu,tu$ for $u\in U$ as a pair, always answering one by the other. The remaining game consists of the spokes and the edges inside $U$. If that game runs out and Bob has to open a pair, keep its mate pending, answer any other pair as usual and open a new pair each time Alice takes the pending mate, until none remain. Every pair splits, regardless of which player first has to open one. Removing these moves leaves the turn order of the remaining game unchanged.

We will ensure that $xt$ is red and the spokes to $U$ split equally. Thus the score at $x$ is two. The two positive spokes to $y,t$ cancel their common blue edge and their other incident edges give them opposite final scores. Their incident pairs contribute zero to each member of $U$. It therefore suffices to obtain a nonpositive maximum plus minimum in $U$ and a minimum there at most minus two.

## Assignments and timing

From here on an interruption means a red move inside $U$ while any spoke remains. A touched vertex is one used by a previous such move. No interruption can join two touched vertices, and as soon as the repeated vertex, the hub, is known, no other touched vertex can be used again.

Use the [even pool](matching_odd.md#invariants) initially consisting of all of $U$, with every sign undecided. Promise $xt$ positive. Maintain pairs of vertices with opposite spoke signs, writing $a'$ for the partner of $a$. The corresponding involution is $p$. Two undecided partners form a split. The pool always has evenly many undecided signs and equal counts of the two decided signs, counting promises as positive.

For each new endpoint still in the pool assign a partner outside the interrupting edge, with the opposite decided sign or with both signs undecided. If the two endpoints exhaust a pool of size two, pair them with each other. In either of the two ordinary shortages, two new endpoints exhaust one positive and one negative or exhaust the two undecided vertices. Form a block with two undecided vertices and two oppositely signed vertices as in the matching rule. **Resolve it immediately** by taking one undecided spoke in blue and promising the other positive. The two endpoints now have partners outside the interruption. Carry the blue image of this interruption as a debt. Thus no ambiguous correspondence survives a turn.

Use the [hub targets](hub.md#what-changes-in-the-one-repeat-proof) within $U$. An ordinary interruption gets its blue image. If Alice takes an unpaid image, replace the two targets for that doubly red orbit by the other two cross edges between its two partner pairs. Those edges cannot be red, since that would repeat two vertices, and their orbit uniquely determines the repair. A repair uses both ends of each pair in red and hence cannot involve a pair with a fixed interruption, meaning a red edge $aa'$. Earlier blue payments stay valid. The exceptions below specify immediate blue plays in place of ordinary targets.

On an ordinary interruption with no new block pay any outstanding target. When Alice opens a split take its mate. On an undecided pool spoke answer with another such spoke and keep both in the pool. When Alice takes a promised spoke pay a debt if possible, otherwise open a split or use two undecided pool spokes, taking one blue and promising the other positive. On Alice's turn, with $D$ outstanding targets, the actual red minus blue spoke count is $1-D$. The intended count is two, so precisely $1+D$ promised spokes remain, in addition to the undecided signs. Thus the last spoke is red and Bob starts the remaining game in $U$ with all payments made.

## Choosing an auxiliary pair

Every assigned pair has a touched end. A fixed interruption on an already assigned pair has one previously touched end $a$, now necessarily the hub. Its mate $a'$ cannot occur again. Only one such fixed interruption is possible. There may also be one **pool fixed interruption** when Alice takes both last pool vertices.

Until the first fixed interruption, watch for the hub $a$ completing both $au,au'$ in red while $a'$ remains untouched. The pair $u,u'$ is already assigned since one of those edges has been played. Call the second edge $az$ and its predecessor $az'$. **Prevent** the future fixed red edge by taking $aa'$ blue instead of the ordinary image $a'z'$ of $az$. The image stays free since its end $z'$ cannot occur again. Neither this orbit nor that of $az'$ can require a repair. In particular $a'$ is not allowed to repeat or even appear for the first time on an edge to an already touched nonhub. If the pool later gives a fixed interruption $bb'$, take $bz'$ blue. Its image $b'z$ stays free since the pool pair cannot be reused.

Without prevention there are two possible first fixed interruptions.

* On an assigned pair $aa'$ let $a$ be the hub and let $au$ be its first earlier interruption. Take $g=au'$ in blue. Indeed $au'$ has not been red by prevention, and $a'u$ has not been red because $a'$ was untouched. No repair could meet this pair. Thus both links are available and $a'u$ stays free since $a'$ cannot be used again.
* On a pool pair $aa'$ choose **any** already assigned pair $z,z'$ with $z$ touched and take $g=az$ blue. There is such a pair since $|U|\ge4$. If Alice plays $a'z'$, count $az$ as its paid ordinary image and take $a'z$ blue as the new correction. Its image $az'$ stays free. Indeed $a'$ has become the hub, so $a$ could not have been used again, and the edge $a'z$ was never red since $z$ was already touched. No other interruption can have required either link as an image. No later fixed edge is possible after this capture.

If there is a second fixed interruption $bb'$ without prevention or capture, keep the first correction $g=as$, with $s=u'$ or $z$ as above. If $bb'$ is the auxiliary pair $ss'$, take $a's'$ blue. This completes the blue orbit of $g$. Otherwise take $a'b$ blue, with free image $ab'$. In either order one of the two fixed pairs came from the pool and the hub is on the other. Thus neither member of the pool pair can have been used in any other interruption, nor can either be reused. All stated links are available and any required free image remains free. In particular the second fixed edge on the auxiliary pair is possible only when the pool pair came first.

In every case there is one blue target for each interruption. The special payments use no new block. Unmatched links have their free images protected, except at the explicit capture or the completion of a blue orbit. A repair cannot take such a link, since a fixed red pair cannot occur in a repair and in the preventive case a repair of $a'z'$ would require red $a'z$ after or before $az,az'$, impossible with $a'$ initially untouched and $z$ subsequently unavailable.

## Terminal comparison

Complete $p$ on the pool by opposite signs. The signed scores $c$ in $U$ have even final parity, since their omitted crossings to $y,t$ cancel. The only possible contributions to $c+p(c)$ come from the exceptions. With no exception or a completed blue orbit between two fixed pairs this vector vanishes and the free graph is invariant.

With a single correction the fixed red pair has entries one and the auxiliary pair has entries minus one. For prevention alone these signs are reversed. Use the [single redirection](one_repeat.md#comparison) on the free image of the unmatched link. Either sign gives a sum at most two for the largest two entries of the linked score vector. With two corrections and distinct auxiliary and second pairs use the [two redirections](odd_free.md) or, after prevention, the [preventive comparison](hub.md#timing-and-comparison). Only the two free images and the affected pair sums are needed there. They are unchanged when the auxiliary pair consists of ordinary opposite spokes. This gives Bob a nonpositive maximum plus minimum in $U$.

There are at most $|U|-1$ interruptions. For $|U|\ge6$ at least five free moves remain in $U$. For $|U|=4$ three interruptions would form a full red star. Its hub cannot take its fixed edge last by prevention. If it takes it earlier the correction blocks the last neighbor, since the first interruption always assigns all four and is nonfixed. Hence at least two moves remain also in this case. The [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) excludes all zeros, giving a minimum at most minus two. This proves the claim.

## Checks

Run `python3 -B coverhub.py` with [one_repeat.py](one_repeat.py) and [matching_star.py](matching_star.py) in the same directory. With the crossing pairs omitted, the test exhausts 831 distinct nonterminal states and 540 transitions to the comparison at order seven. The 1,500 sampled plays at orders nine through 27 include 25 completions of the blue orbit, 12 captures of the first pool correction and 11 preventions followed by a pool fixed interruption. The argument does not depend on these checks.
