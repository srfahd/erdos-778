# Interruptions forming an arbitrary star and a disjoint matching

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778). After red $xy$, take $xz$ blue with $z$ fresh. Write $m=n-1$ and let $R$ be the red edges missing $x$ taken while some edge at $x$ is free. Call vertices other than $x$ leaves, a member of $R$ an interruption and an endpoint of any interruption a touched leaf.

**Theorem.** Suppose $n\ge7$ and **at most one leaf has degree greater than one in $R$**. Its identity and degree need not be announced. Bob can win in each of the following regimes.

* For odd $n$ there is no further restriction.
* For even $n$ assume $|R|\le1+\lfloor(m-1)/4\rfloor$.

There is no restriction on play after the last edge at $x$. We call the unique repeated leaf, once identified, the hub.

## What changes in the one-repeat proof

Use the [one-repeat rules](one_repeat.md) for signs, the pool, the involution $p$, compatible ambiguous blocks, promises and outstanding blue targets. Write $i'=p(i)$, calling an edge $ii'$ fixed. Keep the two starts of that proof. In particular at odd order $s,t$ are a special pair with two positive spokes and blue internal edge. A pair assigned through an ordinary interruption always has a touched member. This holds under every compatible correspondence. When an interruption can be fixed or nonfixed in an unresolved block, force a nonfixed choice as before.

Two elementary facts replace the former count of repetitions.

1. An edge between two already touched leaves can never be a new interruption. If a hub has already appeared, every other touched leaf is permanently unavailable to further interruptions.
2. A fixed interruption on a previously assigned ordinary pair has exactly one previously touched end $v$, necessarily the hub now. Its mate $v'$ is permanently unavailable. There can be only one such fixed interruption, since all would have to contain the hub and its unique mate. Any repair of two opposite red edges on four leaves uses two whole ordinary or special pairs, each with **both** ends touched on those red edges. It cannot involve a pair containing a fixed interruption, in either order of the events.

Thus a captured image on four distinct leaves can always be repaired with the other two cross edges. Neither cross edge can be red, since that would repeat two distinct leaves. Its image is the other cross edge. Different repairs use disjoint edge sets. As before a capture removes only the target just taken by Alice, which cannot have been paid. We check the new exceptional payments individually below.

## Even order

The original bound leaves at least five pool leaves before any interruption except possibly the final permitted one, unless a positive fixed point $q$ has already been selected. More precisely, before interruption $j$ the pool has at least $m-4(j-1)$ leaves, and selecting $q$ to handle a fixed interruption uses only one instead of four on that turn. Thus after such a selection the even pool still has at least four leaves before every subsequent interruption.

If a fixed interruption $vv'$ occurs, choose $q$ from the pool exactly as in the one-repeat proof and take $vq$ blue. The edge $v'q$ stays free. Indeed $v'$ cannot occur again and $vq$ is already blue, so no ordinary image or four-endpoint repair can occupy $v'q$. No later interruption can use $q$ as the second endpoint of an edge from the hub $v$. An orbit through $q$ cannot become doubly red since $q$ cannot repeat. In the absence of an earlier fixed interruption, any assignment of $q$ on an interruption happens only at the final permitted one. This proves the claimed extension with the unchanged even-order comparison.

## Odd order

Use the [even-pool rules](matching_odd.md#invariants) and, when an interruption takes both last pool leaves, pair them with each other, splitting their spokes if necessary. Call this a pool fixed edge. There is at most one, in addition to the possible fixed edge on an assigned pair.

When an interruption first identifies the hub, settle its block immediately if its mate is still ambiguous. Take a blue spoke of the block, promising the other red and retaining the leaf debt. If the interruption could be fixed, choose the nonfixed orientation. Also settle any unresolved block of a leaf when it first joins a special endpoint by a red edge, even if this does not yet identify a hub. Thus the hub's partner is known on subsequent turns, and so is the mate of any leaf already joined to the special pair.

### The preventive move

Before any fixed interruption, watch for the hub $v$ taking its second red edge into the special pair. Write this new red edge as $vz$ and the earlier one as $vz'$, with $`\{z,z'\}=\{s,t\}`$. If $v'$ has already been touched there is nothing to prevent, since $vv'$ cannot become red. Otherwise **play $vv'$ blue** in place of the ordinary image $v'z'$ of $vz$. This leaves a single unmatched red edge $vz$ and a fixed blue edge $vv'$.

Here $v'$ is known. If this is the first repetition of $v$, its first interruption already met a member of the special pair. Such contact at initialization assigned $v$ directly. A later first contact with a special endpoint needs at most one new assignment, which gives a definite mate. If instead the leaf already belonged to an ambiguous block, the first-contact rule resolved that block. If $v$ was already a hub its block was settled by the preceding rule.

The blue $vv'$ is available, being fixed and not previously played. The omitted $v'z'$ was not previously occupied. Its image $vz$ is new and $v'$ was untouched, so it was neither an ordinary image nor a repair. It stays free since $z'$ has already been used with the hub. A four-endpoint repair containing $v'z'$ would require red edges $v'z$ and $vz'$, again impossible since $z$ cannot be reused. No subsequent assigned pair can give a fixed red edge because $vv'$ is blue.

If a pool fixed edge $bb'$ is later played, take **$bz'$ blue**. Its image $b'z$ stays free. The pool pair was untouched and neither member can occur again. No ordinary image or repair needs these two links. Keep both exceptional edges $vz,bz'$ unmatched.

### Fixed interruptions without prevention

If the first fixed interruption is on a previously assigned pair $aa'$ with hub $a$, choose a special endpoint $s$ not previously joined in red to $a$ and write $t=s'$. Such a choice exists by the preventive rule, since $a'$ was untouched until now. Take $g=as$ blue. Its image $a't$ is free. Indeed no prior red $a't$ was possible, and neither link was a repair because $a'$ was untouched. The image stays free since $a'$ cannot occur again.

If the first fixed interruption is instead a pool edge $aa'$, again take $g=as$ blue. Before this move the pair was untouched. The following two rules apply if $a'$ is reused with a special leaf.

* If the next such red edge is $a't$, keep $as$ as its paid ordinary image and play $a's$ blue as the new correction. Its image $at$ stays free.
* If the next such red edge is $a's$, take **$a't$ blue**. The two edges $as,a't$ form an entire blue orbit. Keep $a's$ as an unmatched red edge, with image $at$ free.

In either case $a'$ is the hub. Before this reuse the other three links between the pool pair and the special pair were untouched. Indeed $a$ could not previously have repeated, and any earlier reuse of $a'$ not meeting the special pair had its image outside these links. No repair can involve the pool pair. Subsequently $a$ cannot occur again and both special links at $a'$ are occupied. No second fixed interruption is possible in either case.

In all other cases an interruption reusing one member of a fixed pair is handled by its ordinary image. If a second fixed interruption $bb'$ occurs it must be of the other type. Take $f=a'b$ blue, keeping $g=as$. Its image $ab'$ stays free. Exactly one of the two fixed pairs came from the pool and neither member of that pair can occur outside its fixed edge, since the hub lies on the assigned pair. Thus both links are available and no later interruption or image can use them.

### Timing and comparison

All exceptional responses are immediate. For every compatible correspondence use the ordinary blue targets, including the four-endpoint repairs, with exactly the changes specified above. Each red interruption still accounts for one blue target, in addition to the original blue $st$. In the switch after red $a't$, the former correction $as$ becomes an ordinary paid target. In the reverse case after red $a's$, the two blue links are precisely the two targets for $aa',a's$. No previous blue payment is lost. The [timing argument](one_repeat.md#timing) therefore applies with no change. Once all promised spokes and debts are paid, Bob starts on the leaves.

Write $c$ for the leaf scores. The ordinary contributions, including those from repairs and from the special pair with its spokes, cancel in $c+p(c)$. For clarity the remaining cases are as follows.

* With no exception use symmetry. With one fixed red edge and one unmatched blue correction, or two fixed red edges and the ordinary two corrections, use [the odd-order comparisons](odd_free.md). These depend only on the indicated scores and the free images. In particular the two-correction comparison exchanges their free images and prescribes the opening at the image of $g$.
* In the reverse case the red $aa'$ and $a's$ together with the blue $as,a't$ give one on $a,a'$ and minus one on $s,t$ in $c+p(c)$. Only $a's$ is unmatched. Redirect its free image to itself as in the single-correction proof. Either sign changes the largest two entries to a pair with sum at most two.
* After prevention alone, blue $vv'$ and red $vz$ give minus one on $v,v'$ and one on $z,z'$. Again redirect the free image of $vz$ to itself. For either sign the two largest entries sum to at most two.
* After prevention and a pool fixed edge, the additional red $bb'$ and blue $bz'$ leave minus one on $v,v'$, one on $b,b'$, and zero elsewhere. Exchange the two free images $v'z'$ and $b'z$ in place of their usual maps by $p$. In the linked score sum with opposite colors the discrepancies have the two signs of
```math
\mathbf e_{v'}-\mathbf e_b,\qquad \mathbf e_{b'}-\mathbf e_v,
```
where $\mathbf e_i$ denotes a unit vector. Prescribe the first sign positive by opening the first red play on $v'z'$, exactly as in the odd-order comparison. This brings both $v',b$ to zero. The other sign gives either two more zeros or a two and a minus two. The two largest entries again sum to at most two.

The [comparison inequality](two_even.md) now gives a nonpositive maximum plus minimum. At most $m-1$ interruptions are possible, since every edge uses a distinct leaf outside the hub or the matching is disjoint. Thus at least $\binom m2-(2m-1)\ge4$ leaf moves remain. The [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) excludes the all-zero outcome, so a minimum of at most minus two covers the center.

## Checks

Run `python3 -B hub.py` with [one_repeat.py](one_repeat.py) and [matching_star.py](matching_star.py) in the same directory. The [test](hub.py) exhausts 15,752 distinct nonterminal states at order seven and 13,783 at order eight for its deterministic choices. Of the 10,087 order-seven transitions into the comparison, 1,221 involve prevention alone, 162 prevention followed by a pool fixed edge, 160 the switch of correction, and 164 the reverse case. It also checks 1,800 sampled plays at twelve larger orders through 26. The tests verify compatible target sets and the terminal discrepancies. The proofs of the game comparisons are independent of them.
