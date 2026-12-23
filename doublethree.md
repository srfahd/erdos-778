# Three arbitrary interruptions at two centers

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), let the first red edge be $xy$. The other $m=n-2$ vertices are leaves. An interruption is a red edge between leaves played while **any** remaining edge at $x$ or $y$ is free.

**Theorem.** For $n\ge8$, Bob wins if Alice interrupts at most three times. She may otherwise play at either center, then anywhere after both centers are full.

Use the [two-center spoke rule](doublehub.md), with the same involution $p$ on the leaves. Write $a'=p(a)$ and $P(e)$ for the image of an edge. A fixed edge is an edge $aa'$ between partners. The spokes contribute zero to the sum of the two scores of each partner pair and zero at the possible fixed point. Bob starts on the remaining leaf graph.

## Online responses

Ordinarily answer a nonfixed interruption with its image. A correction is a blue edge $g$ whose image $P(g)$ stays free. If Alice takes $P(g)$, remove that correction from the list. The two edges now form an ordinary split orbit. Call this a capture.

Retain a list of the fixed red edges, in order, until canceled as below. On a new fixed red edge or a capture, use the following rules **after** updating the lists. There is then one less correction than listed fixed edge. The possible singleton leaf is never used in corrections.

1. For one listed edge $aa'$, take $g=aw$ in an intact orbit, with $w$ a member of another pair. There are at least four two-edge orbits joining this pair to the other pairs. At most two are already used, as every earlier round has occupied at most one nonfixed orbit, including the orbit just captured.
2. For two listed edges $aa',bb'$ let the existing correction be $g=aw$, naming the endpoints accordingly. If $w$ belongs to the second pair, play $P(g)$ blue. The two fixed reds and this entire blue orbit cancel in the paired score sums. Erase both lists. Otherwise play $f=a'b$, choosing the name $b$ so that this orbit is intact. There are two orbits between these pairs. Besides $g$ at most one orbit has been used, even in the case of a capture. If the original $g$ itself was captured, the surviving correction already connects the two pairs and we use the cancellation rule.
3. For three listed edges $aa',bb',cc'$ the previous two moves by Alice on the leaves were fixed red edges. The earlier corrections must be $g=aw,f=a'b$ with $w$ outside the first two pairs. Take $h=b'c$. If $w$ belongs to the third pair choose $c$ so that $w=c'$. The orbit of $h$ is intact.

These rules preserve the ordinary response on every other available orbit. A fixed red edge after cancellation starts a new list even if some earlier pairs have already been used.

## Comparing the two plays

Write $D$ for the current leaf scores plus their image under $p$. All ordinary and canceled orbits contribute zero. Each listed fixed edge adds two at both endpoints. Each correction subtracts one from every member of its two pairs.

Link two plays in opposite colors as in the [two-redirection argument](odd_free.md). To specify the bijection send each free edge to its image except the free edges $P(g),P(f),P(h)$ that correspond to present corrections. Below an arrow $u\to v$ means send $u$ to $P(v)$ in the second play. Thus a permutation of the corrections on the right makes this a bijection. In the linked sum the contribution is the incidence of $u$ minus that of $v$ when $u$ is red, and the negative when it is blue. We may prescribe one red opening in the first play. Indeed if Red can win strictly as second player, the spare move argument gives her a strict first-player win with any opening.

Write a vertex for its unit vector.

* With no correction $D=0$.
* For $g$ alone use $P(g)\to g$. Either sign leaves one entry two and one minus two.
* For $g,f$ we have $D=b+b'-w-w'$. Open $P(g)$ red and use $P(g)\to f$ and $P(f)\to g$. The first adds $w'-b$, leaving $b'-w$. The second adds either sign of $b'-w$.
* For $g,f,h$ use $P(g)\to h$, $P(f)\to g$, $P(h)\to f$. When $w=c'$ the vector $D$ is zero and the three differences are $a'-b'$, $b'-c'$, $c'-a'$. Every choice of signs leaves zero or one two and one minus two.
* Otherwise $D=c+c'-w-w'$. Open $P(g)$ red. This adds $a'+w'-b'-c$ and leaves $a'+c'-b'-w$. The remaining two differences are $b'-w$ and $c'-a'$. With either sign for each, exactly one entry is two and one is minus two.

Thus the sum of the largest two entries is at most two. The [comparison inequality](two_even.md#a-comparison-up-to-one-edge) excludes two linked strict red wins since each requires a maximum plus minimum of at least two by parity. Bob can therefore force a nonpositive comparison on the leaves. At least $\binom{m}{2}-6\ge9$ free edges remain, so the [same last exchange and center bounds](doublehub.md#comparison) prove the theorem.

## Checks

Run `python3 -B doublethree.py`. The [script](doublethree.py) checks all ordered prefixes of up to three interruptions for $6\le m\le10$ under deterministic choices in the rules. It tests occupancy and the paired scores, finding a bijection on the available images with one sign prescribed by direct enumeration. The counts including the empty prefix are 2,356, 7,204, 18,229, 40,429 and 81,316 respectively. The explicit bijections above give the general proof.
