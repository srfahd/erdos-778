# A single late exception to the unrestricted star at even order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep the notation and opening $xy,yt$ of [the even-order argument](covereven.md), with $m=n-3\ge7$. Separate the pairs $yu,tu$ as there. An interruption is a red move inside $U$ while a spoke at $x$ is free.

**Theorem.** Allow a star of arbitrary size with no common endpoint specified, or a triangle. Bob has a strategy for which the only possible defeat under that condition requires all the following events.

1. The first interruption occurs when $xt$ is the only free spoke.
2. On the preceding turn after omitting the separated pairs $yu,tu$, Bob has chosen a blue edge $vw$ in $U$ joining opposite spoke signs with $w$ negative. Every interruption is at $w$.
3. Alice makes exactly $(m-1)/2$ interruptions, occupying, together with Bob's replies and the blue $vw$, all edges at $w$ in $U$. The first red neighbor of $w$ in $U$ had a negative spoke.
4. The final scores are three at $x$ and $\pm1$ everywhere else.

Thus in particular any first interruption **before the last two spokes have been reduced to one** allows arbitrary continuation of the star. The stated exception is a gap in the sufficient strategy, with no assertion of an Alice win.

## Before the first interruption

Promise $xt$ positive. Keep all leaves in $U$ unassigned, with the [odd pool signs](matching_star.md) and promise convention. Answer a red unsettled spoke by another unsettled spoke. On a promised red spoke take an unsettled spoke blue and promise another positive. Promise the last undecided sign once it is alone. A promise need not be at $t$ after $xt$ has been taken. Continue until an interruption or until Alice leaves just one spoke after taking a spoke. The actual spoke imbalance on each Alice turn is one.

If no interruption has occurred and the one remaining spoke $xu$ has $u\in U$, then $xt$ is red and the other spoke signs in $U$ are balanced. If taking $xu$ blue wins the remaining game on $U$ with Alice first and $F\le0$, do so. The center has score one. Otherwise reverse colors and pair the balanced signs, fixing $u$. This gives Bob first a strategy for $F\le-2$ with $xu$ red. Start this game immediately and concede $xu$, using the [spare move simulation](starinterrupt.md#odd-order) for a red move there. Since the final scores in $U$ are odd and their sum in the simulated game is $1$ or $-1$, a maximum of at least one exists. Thus a minimum at most minus three covers $x$, whose score is at most three.

## A first interruption with at least two free spokes

Target a final center score of three, with $xt$ positive and one excess positive among the signs on $U$. In addition to $yt$ and one blue target for each interruption, reserve **one further blue edge** in $U$. Do not choose this edge yet.

Assign the ends of the first interruption to ordinary pairs with opposite signs outside the edge, using four vertices as in [the matching construction](matching_star.md). A four-leaf block in a shortage is settled immediately with a blue spoke and a positive promise. Every subsequent interruption adds at most one new vertex, so no further ambiguity arises. For a new endpoint in the pool use an ordinary partner while its size exceeds three. At size three retain the last three vertices individually fixed under the partner involution $p$. Their signs are two positives and a negative, either already determined or obtained with a positive promise and a split.

The ordinary target is the image of the red edge. All these targets are protected. For a star with at least two edges the hub $a$ belongs to the first interruption and hence has an ordinary partner $a'$. Every ordinary image misses $a$. The first image avoids both first endpoints. Thus the images are distinct and safe while spokes are free. The first interruption is nonfixed. In a triangle without a pair of partners, all ordinary images miss the triangle's edges too. At most one triangle vertex could be among the final three, since the first edge assigned four vertices.

**If the hub takes $aa'$**, choose three auxiliary vertices from the pool if not already chosen. Take one positive and one opposite pair, using promises and splits when necessary. In particular with undecided leaves choose one undecided vertex as positive, and then choose a decided opposite pair or a pair for a split. The remainder is an even balanced pool. From the three choose $q$ with $aq$ free and take $aq$ blue immediately. Reserve the edge between the other two auxiliary vertices as the extra blue. The ordinary assigned pairs avoid the pool, and any previous contacts with the three were ordinary red $az$ and blue targets $a'z$. Thus both $aq,a'q$ are free before the correction. The image $a'q$ stays free. No further fixed interruption is possible on a star, and later new endpoints get ordinary partners in the even pool.

A triangle with a fixed edge has all three vertices in two ordinary pairs. Indeed the first interruption assigned its endpoints to different ordinary pairs. If the third vertex forms a pair with one of them, no vertex belongs to the auxiliary three. The same correction works on the second or third interruption, with either endpoint usable if the fixed edge closes the triangle.

**Timing.** Until all signs are decided, on a red opening of a split take the mate. On a red undecided pool spoke answer with another such spoke. At every other turn apart from the immediate fixed correction, settle two undecided signs by taking one blue spoke and promising the other positive. Resolve any new block first. Record all ordinary images as debts. If a promised spoke is taken with all signs already settled, stop below. If a fixed correction was needed, it is the only move diverting play from this schedule.

Before any fixed interruption the first four assignments and at most two per further interruption imply that touching all final three in red needs at least
```math
 1+(m-7)/2+3=(m+1)/2
```
interruptions. Here the last three contacts must be separate, since the hub was assigned on the first move. But $(m-1)/2$ earlier interruptions suffice to settle every sign. Each settles two while two remain, and the last undecided member of an odd pool is promised positive. Thus when play is still continuing and the fixed edge occurs, some $q$ in the three is still unused at the hub. Even if the next red move after settling all signs is the third contact, the stopping rule applies immediately, before any subsequent interruption.

**Stopping.** Stop on Bob's turn as soon as all signs are decided, including any new red move just played. Make an immediate fixed correction first if needed and in that case stop on the following Bob turn, processing the intervening red move. If no correction was needed, finish pairing the pool and choose three fixed auxiliary leaves with signs $+,+,-$ as above. Reserve the additional blue edge between two opposite signs of that triple.

Let $D$ be the number of debts, including the extra blue edge. On Bob's turn the actual spoke imbalance is $3-D$ by counting turns. Exactly $D$ promised red spokes remain. All debts avoid the hub. If only one interruption has occurred, all debts avoid both its endpoints. In a possible triangle the first two ordinary images avoid the possible closing edge. Indeed the only way an image of one edge of a triangle could be another of its edges is for their common vertex to be fixed and their other ends to be partners. The first red edge has ordinary endpoints in distinct pairs, excluding this configuration. Any reserved auxiliary edge also avoids the triangle.

Use the [virtual completion](even_free.md#if-hb-becomes-red), with all debts counted blue and all promises red. Bob starts on the remaining board in $U$ now. Pay a debt for each red promise. If that board runs out, pay a debt first if necessary and take any extra spoke in blue. The latter only decreases scores.

In the linked sum the ordinary contributions cancel. With no fixed correction the three auxiliary leaves give one minus four and one two as in [the comparison covering three](covereven.md#a-comparison-covering-three). With the fixed correction, **each** auxiliary leaf has acquired one extra blue incidence. Thus the two positive leaves give zeros and the negative gives minus four, even if $q$ itself is negative. The pair $aa'$ gives one on each member before redirecting the free image $a'q$ to itself. Either sign then gives a single two. This proves the required comparison.

## Only $xt$ remains when no interruption has occurred

The signs in $U$ are now decided, with one more positive than negative. Choose $vw$ as in the theorem and take it blue. Keep $v,w$ individually fixed by $p$. If Alice plays $xt$, use [the comparison covering three](covereven.md#a-comparison-covering-three) immediately with ordinary opposite pairs elsewhere and a single positive fixed point.

Otherwise assign ordinary partners to the endpoints of the first interruption outside $v,w$, choosing oppositely signed leaves outside the edge. There are at least five leaves outside $v,w$, with at least two of each sign and one more positive. If neither endpoint is auxiliary, start virtual play immediately counting its disjoint image blue, to be paid when $xt$ is taken. Complete the other pairs with one excess positive fixed point. The image is disjoint from the first edge, so protected even for a triangle.

First handle one extra case. If the first interruption is $wu$ with $u$ positive, choose one unused positive and one unused negative outside $v,w,u$ and reserve their common edge blue. Number these five vertices $0,1,2,3,4$ in the order $v,w,u$, positive, negative. The debt $34$ avoids both endpoints of the first red edge. Start a virtual game counting $xt$ red and $34$ blue. The scores on the five are $(0,-1,2,0,-2)$ and the occupied edges are $01,12,34$. Swap $1,2$, fix the other three and pair opposite signs elsewhere. In the relabeled first free board redirect $01$ to $02$. The linked sum before the redirection is $(0,1,1,0,-4)$, so either sign suffices.

Otherwise if the interruption is $vu$ or $wu$, take its image immediately. Should the hub be the ordinary leaf $u$ on the second move, the rest is again a virtual start with one debt. For a fixed red $uu'$ pay $uq$ immediately, using a fresh positive fixed point $q$ from the pool. In the latter case wait for the next move and use a virtual start on any new interruption. Future ordinary images avoid the hub. A possible triangle with an auxiliary vertex cannot involve an ordinary partner pair, since the corresponding image has already been paid. If the second edge closes contact with both auxiliary vertices at $u$, the edge $vw$ is already blue, so no triangle occurs. These cases use the same linked sums as before.

If the hub is $v$ or $w$, answer each red interruption by its ordinary image, assigning each new neighbor a partner of opposite sign while possible. If a triangle closes, the last edge between two ordinary leaves is nonfixed since the mapped edges at the hub were already paid. Take its image. If $xt$ is taken before the pool runs out, the usual comparison applies. The only possible difficulty occurs when the hub takes the very last neighbor $q$, necessarily positive. This needs $(m-1)/2$ interruptions since $vw$ was already blue.

If the saturated hub is $v$, it now has score one. All other edges in $U$ are free. The scores are minus two at $w$, two at $q$, and opposite pairs of zeros or $2,-2$ elsewhere. Ignore the isolated $v$ in the comparison. If a zero pair exists, play blue from $q$ to one of these zeros and swap these two endpoints. Their scores are opposite. Fix $w$, pair the other opposite scores and fix any remaining zero. If all ordinary pairs have scores $2,-2$, choose one such pair $i,j$ respectively and play $qi$ blue. The scores on $q,i,j$ become $1,1,-2$. Cycle them in that order. Their linked sums are $-1,2,-1$ before the single redirection between $qi$ and $ij$, and $0,2,-2$ or $-2,2,0$ afterwards. In both cases $w$ gives minus four and no coordinate exceeds two. These versions with possibly additional negative entries or no two satisfy the same comparison, since the two largest entries sum to at most two. The next move in this part is necessarily $xt$, so Bob starts the comparison.

At saturation at $w$ the hub is isolated in $U$ with score minus one. The scores at $v,q$ are zero and two. Take $vq$ blue. The next move in this part is again necessarily $xt$, so Bob starts with an invariant graph and scores reversing under exchange of $v,q$ and the ordinary pairing elsewhere. He can therefore force $F\le0$ on this board. He may choose a strategy forcing both that and a minimum at most minus three whenever one exists. Failure on the full board requires every other score, including those at $y,t$, to belong to $`\{-1,1\}`$. This proves the claimed restriction on defeat.

The unsolved continuation is a clique of even size $m-1$ with one missing edge $vq$. Its endpoint scores are $-1,1$ respectively and the other scores form opposite pairs of zeros or $2,-2$. Bob moving first would suffice if he could additionally exclude an ending entirely in $`\{-1,1\}`$. This is a sufficient continuation, not a necessity for Bob to win from the opening.

## Checks

Run `python3 -B coverlate.py` with [one_repeat.py](one_repeat.py) and [matching_star.py](matching_star.py). The [test](coverlate.py) uses one representative for equivalent undecided pool spokes before the first interruption. It visits 8,948 nonterminal states and 54,145 stopping transitions at order ten, of which six reach the remaining exception. It also checks 2,000 sampled plays through order 28. The tests verify the timing, debt protection and numerical comparisons. They do not decide whether the exceptional game has a strategy excluding the small ending.
