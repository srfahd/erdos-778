# One more interruption at even order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** Under the [single-hub condition](hub.md) at even order $n\ge8$, Bob wins for
```math
 |R|\le 2+\lfloor (m-1)/4\rfloor,\qquad m=n-1.
```

Put $k=\lfloor(m-1)/4\rfloor$. Use the [unbounded one-repeat strategy in even order](even_free.md), with one new terminal comparison below. Call interruptions $k+1$ and $k+2$ the penultimate and final ones, whether reached or not.

The pool loses at most four leaves per interruption. A fixed edge on an assigned pair $vv'$ identifies the hub $v$, if not already known. If a positive fixed point $q$ is then selected from the pool, the blue $vq$ prevents the hub from reaching $q$. Its image $v'q$ is protected since $v'$ cannot appear again. If a subsequent interruption exhausts the last two leaves of the resulting even pool, the usual second blue correction from $v$ to one of these leaves is available and the two free images stay free. Neither new leaf can ever be reused. All ordinary repairs and protected corrections remain valid as in the [hub proof](hub.md). In particular no other assigned pair can give a fixed interruption.

Without an earlier fixed point, the odd pool can have at most three leaves before an interruption only at the penultimate or final step. This follows from $m-4(k-1)\ge5$ before step $k$. If a red edge exhausts a triple, the rule of [the last three leaves](even_free.md#the-last-three-leaves) applies. There is at most one more interruption. If it is the exceptional $hb$, the hub is $h$, which had no earlier red incidences before the triple was used, and the exterior was a matching. Thus the original two-correction proof applies verbatim. If it is any other move the usual rules suffice. In particular any fixed interruption on an exterior pair has its two required links available since the triple was untouched until the preceding turn. When the exterior hub already had multiple incidences, its mate is still untouched until the fixed edge, and its own earlier red incidences cannot involve the triple.

If the odd pool instead has one remaining leaf $q$, its first interruption $qv$ makes it fixed. If $v$ was untouched its mate was touched. A later $qv'$ would repeat two distinct leaves. If $v$ was already touched it is the hub and $q$ cannot repeat. In either case this orbit cannot become doubly red. A later assigned fixed edge $uu'$ can be corrected by $uq$ as usual unless it is on the pair of $v$, because the earlier $qv$ and its image are the only links at $q$. The exceptional $vv'$ requires $v$ to have been the already touched member, since otherwise both were touched by the time of this edge.

## Five leaves

It remains to consider the last positive $q$ used on the penultimate interruption $qv$ followed by the fixed interruption $vv'$. Necessarily $m=4k+1$, since $m-1$ leaves were assigned within $k$ earlier moves. Every one of those assignments used four leaves. Thus the earlier red edges and blue replies are pairwise disjoint, including across colors, by immediate payment of the images of two new endpoints. Exactly one red edge $vu$ among them meets $v$. Its blue image is $v'u'$.

As in [the virtual completion](even_free.md#if-hb-becomes-red), keep one blue correction for $vv'$ as a debt, resolve all splits, and start on the leaves counting every promised red spoke and paying the blue debts virtually. No further interruption is allowed while any spoke remains free, so every payment is protected. The involution on the exterior reverses all scores there. Use the labels
```math
 (0,1,2,3,4)=(v,v',u,u',q).
```
The spoke signs are $x,-x,y,-y,1$ with $`x,y\in\{-1,1\}`$. Before the last blue correction the red edges on these leaves are $02,04,01$ and the blue edges $13,14$. The scores are
```math
 (x+3,-x-1,y+1,-y-1,1).
```

Use the following table for the [two-board comparison](even_free.md#choosing-between-two-corrections). The permutation string lists the images of $0,1,2,3,4$ when relabeling the first board. On the exterior use the usual involution. Map the relabeled first free edges identically to the second except for the one indicated redirection. A positive sign means the source is prescribed red by opening the first red play there. A negative sign means the destination is prescribed red by opening the second there.

| $y$ | First payment | Second payment | Permutation | Redirection | Sign |
| --- | --- | --- | --- | --- | --- |
| $-1$ | $03$ | $03$ | $10243$ | $02$ to $12$ | $+1$ |
| $+1$ | $03$ | $12$ | $12304$ | $04$ to $24$ | $-x$ |

Direct substitution shows that the two free sets differ exactly as indicated. Before the redirection the linked sums are $(1,1,0,0,0)$ and $(x,0,-x,0,2)$ respectively. After it they are $(2,0,0,0,0)$ and $(0,0,0,0,2)$. The [comparison inequality](two_even.md) excludes strict red wins on both corrected boards, so Bob can choose a winning correction. As in the original comparison, odd final scores on the leaves cover the center.

## Checks

The [test](hubextra.py) imports the earlier tests and checks the five-leaf comparison by expanding the entire free edge sets under the permutation and redirection. Run `python3 -B hubextra.py`. The 2,200 sampled plays of even orders eight through 28 include 503 uses of the five-leaf comparison and 130 uses of the exceptional triangle comparison.
