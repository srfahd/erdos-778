# Four missing assignments with at least as many vertices as rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md) and assume the two strategy hypotheses there. There are $2r$ edges on $n$ active vertices.

**Theorem.** Suppose $n\ge r$, all initial scores are at least minus one and the maximum deficiency is at most four. The game belongs to [the two-center family](twoactive.md#the-family-and-its-application).

By [the previous bound](threefailure.md), only maximum four remains. As before assume $r\ge7$. Let $K$ be the smallest set of maximum deficiency within the vertices of positive demand. Then $e(K)\ge |K|+4$ and $|K|\ge5$.

As in [the opening argument](threefailure.md#choosing-the-opening), use the submodular cost $c(P)=4-d(K\setminus P)$ for $P\subseteq K$. Call an edge in $K$ good if no set of cost one contains both ends. If there are no good edges, the maximal sets of cost one partition $K$ with no edges between them. There are four parts of deficiency one. On each Alice can save one move by [the one-unit lemma](almosthall.md), and pair outside $K$ by deficiency subtraction. This contradicts [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

Every good opening meets every set of deficiency three by intersection with $K$ and has both ends in every set of deficiency four. Thus the new maximum deficiency is at most two. It cannot be two by [the minimal board obstruction](secondboard.md#an-obstruction-after-a-good-opening). Also at least two eligible edges remain. Indeed if the opening exhausts the demands of a nonempty set $D$ of its ends, at least $|K|+4-3|D|\ge3$ edges remain inside $K\setminus D$ by the same count as [before](threefailure.md#consequences-of-every-good-opening). If neither demand is exhausted only the opening edge is lost there.

Consequently the [second saving argument](thirdsaving.md#the-second-saving) and [the one-unit lemma](almosthall.md) give the same conclusion as in [the case of maximum three](threefailure.md#consequences-of-every-good-opening). Indeed the maximum after two savings is at most one with at most one nonisolated zero slack. A remaining deficiency of one gives a third saving by setting aside isolated zeros first. A pairing with $n>r$ also contradicts timing. So $n=r$, the remaining demands admit a pairing, and [the three unassigned moves lemma](nopending.md) gives $|K|\le6$.

By [the intact links lemma](intactpair.md), no good opening can be a link of the unique pair joined to every other vertex. But $K$ contains at least one vertex of that pair since only four edges are outside the links. Every set of cost one has at most one vertex since its complement in $K$ has deficiency three, requiring at least five vertices. Thus all edges within $K$ are good, including a link. This is a contradiction.
