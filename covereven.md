# Two unrestricted leaves and a growing star at even order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) suppose $n\ge10$ is even. Answer the opening red $xy$ by blue $yt$, with $t$ arbitrary. Put $`U=V\setminus\{x,y,t\}`$ and $m=|U|=n-3$.

**Theorem.** Bob wins if the red moves inside $U$ while any spoke at $x$ is free have a common endpoint and number at most $(m-3)/2$. The common endpoint need not be specified. The same strategy allows these moves to form a triangle instead, including when $m=7$. There is no restriction at $y,t$ or after the last spoke.

Separate the pairs $yu,tu$ for $u\in U$ as in [odd order](coverhub.md#separating-the-two-leaves), so all those pairs split and do not affect the rest of the play. We will end with $xt$ red, one more red than blue among the spokes to $U$, and hence a score of **three** at $x$. The opposite scores at $y,t$ take care of each other. In $U$ we need a nonpositive maximum plus minimum and a minimum at most minus three.

## A comparison covering three

Write $F$ for maximum plus minimum. Suppose Bob is first in a game on $U$ with odd final scores. Assume a relabeling and a bijection of the two remaining boards such that in plays linked by opposite colors the sum of the two final vectors after relabeling has **one minus four, one two and zeros elsewhere**.

Then Bob can force both requirements. Indeed if Red could force failure as second player, she could force it as first by the [spare move argument](two_even.md#a-comparison-up-to-one-edge), since the failure condition is increasing. Link these two strategies. Two strict wins $F\ge2$ are impossible by the comparison inequality. A failure with $F\le0$ has all entries in $`\{-1,1\}`$ by odd parity. In that case the other vector has a coordinate at most minus three and none exceeding three, so is a success for Bob. This too gives a contradiction.

## Starting the assignments

Call a red edge in $U$ before the last spoke an interruption. Put off choosing the auxiliary pair of leaves until the first of the following events.

* Alice takes $xt$.
* Alice takes the sole free spoke to $U$.
* There is an interruption.

Before then just answer a red spoke to $U$ by a different blue spoke to $U$. Their decided signs balance, and an odd number of spokes to $U$ remain undecided.

At the event choose two auxiliary leaves $v,w$ in $U$, avoiding the endpoints of an interruption if this is the event. Give them opposite spoke signs, using two already opposite signs or a split of two undecided spokes. Such leaves exist. In the case with two excluded endpoints, at least five leaves are available. If at most one available sign is undecided, both decided signs occur since their counts differ by at most two. The other cases are immediate. Reserve **$vw$ blue**. Under the leaf involution $p$, both $v,w$ are individually fixed. Their opposite spoke signs may be decided later. Promise $xt$ positive if still free.

All other leaves start in the [odd pool](matching_star.md) with evenly balanced decided signs and an odd number of undecided ones, or with all signs decided and one more positive than negative. Promise the last undecided sign positive whenever it is alone in the pool. Use the usual assignments of ordinary pairs with opposite signs, writing $a'=p(a)$. Resolve any ambiguous four-leaf block immediately by a blue spoke and a positive promise. Only the first interruption can require such a block, since thereafter there is at most one new endpoint.

When the starting event is a spoke, play the auxiliary blue immediately. When it is an interruption, assign its endpoints and play the auxiliary blue unless a block needs resolution. In the latter case the auxiliary edge becomes a debt. In both cases also owe the blue image of the interruption. These debts avoid both endpoints of the first red edge and thus cannot be captured while spokes remain, even on a triangle. When the start was a spoke and the first interruption later creates a block, resolve it and carry the same protected image debt then.

## Interruptions along a star

Answer all other ordinary interruptions immediately with their images. In particular a red edge joining an auxiliary leaf to an ordinary pair gets its image at the same auxiliary leaf. Red $vw$ itself is impossible. If it is unpaid then the first interruption avoids both its ends. There can be no collision with earlier ordinary payments by injectivity.

Initially there are $m-2$ pool leaves. Before interruption $j\ge2$, unless a positive fixed point $q$ has already been selected as below, at least
```math
 m-2-4-2(j-2)=m-2-2j
```
remain. This is at least one, and at least three except possibly on the final permitted interruption. If the hub is an auxiliary leaf, the first interruption consumed only two leaves, so at least three remain throughout. If Alice uses the sole remaining pool leaf, fix it as $q$. That edge has an ordinary partner as the hub, and there is no further interruption in the star case. A single new endpoint in a pool of at least three can always be assigned a partner outside the edge since the pool has balanced signs with odd undecided count, or all signs decided with one excess positive. When the last undecided sign is promised, use the latter rule.

A fixed interruption $aa'$ on an ordinary pair identifies the previously touched end $a$ as the hub. Choose a positive fixed point $q$ from the pool, using an undecided member and promising it positive if possible, otherwise using a positive one. Take $aq$ in blue. The link $a'q$ stays free, since no other interruption of the star can use it. The hub cannot now reach $q$ either, and no new fixed interruption is possible. Future new endpoints get ordinary partners in the remaining even pool. If $q$ has not been selected when play on the spokes ends, use the excess positive in the pool.

## A triangle

If the third interruption closes a triangle, all its vertices were assigned by the first two interruptions. If one of them is an auxiliary leaf, the other two cannot be partners since one of the two edges from the auxiliary leaf would already have been taken in blue. Such an image is immediate, as no initial debt can meet an auxiliary leaf except $vw$. A triangle cannot use both auxiliary leaves. In the absence of a partner pair, all three ordinary images are distinct and outside the red triangle, and the same payments apply.

When there is a partner pair, the triangle uses only two ordinary pairs. If its fixed edge appeared second it already has a correction to a fresh positive point $q$ outside the triangle. If it appears third choose the positive fixed point now and take a link from one endpoint of the fixed edge to $q$. At least one pool leaf is available since $m-2\ge5$. The other two edges keep their ordinary images. There are no further interruptions.

For $m=7$ the third interruption is only allowed to close a triangle. If the second interruption used a sole pool leaf and fixed it as $q$, a triangle would require both edges from $q$ to the first red edge. The first edge already used four leaves and was nonfixed. Their two images at $q$ are distinct and miss the triangle, so the ordinary rule still works.

## Timing and comparison

On a promised spoke pay an outstanding debt, if any. Otherwise open a split including the auxiliary split if needed, or use two undecided pool spokes, taking one blue and promising the other positive. Answer a red opening of a split by its mate and an undecided pool spoke by another such spoke. The split $v,w$ concerns only their spokes and never changes their status as individual fixed points.

After the starting event, at each Alice turn with $D$ debts the spoke imbalance is $2-D$ since each interruption has one target and $yt,vw$ are the two additional blue targets. Thus $1+D$ positive spokes remain on top of the undecided pairs. This count includes one implicit positive whenever the pool still has an odd number of undecided signs. Its identity need not be determined until a sole undecided sign remains. The last spoke is red and Bob starts in $U$ with all payments made.

Write $c$ for the current scores in $U$. Ordinary images and the ordinary spoke pairs cancel in $c+p(c)$. On the two auxiliary leaves the blue edge $vw$ gives scores zero and minus two after accounting for their opposite spokes. Thus their entries in the linked sum are zero and minus four. Without a fixed interruption the only other nonzero entry is two at $q$. With a fixed interruption the correction gives entries one at $a,a'$ and zero at $q$. Redirect the free image $a'q$ to itself in the free-edge bijection, as in the [single-correction argument](one_repeat.md#comparison). Either sign gives two at one of $a,a'$ and zero at the other. The comparison covering three now proves the theorem.

## Checks

Run `python3 -B covereven.py` with [one_repeat.py](one_repeat.py) and [matching_star.py](matching_star.py). Before activation the [test](covereven.py) names each new red spoke to $U$ by the least remaining label, possible by symmetry. It visits 66,405 nonterminal states and 25,017 terminal transitions at order ten, including 7,804 triangles and 2,158 transitions following a resolved block. It also checks 1,000 sampled plays through order 28. The tests verify the protected payments and both signs in the comparison. The proof does not depend on these counts.
