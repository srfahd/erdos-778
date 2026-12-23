# A single sufficient game on ten and one repeated leaf in all odd orders

**Superseded by [the acknowledged submission 9mmbud](SUBMISSION20.md)**, which also includes later results. On 22 December 2026 the form reported its daily intake cap and did not accept the attempt. The public mathematical snapshot is [42f331d](https://github.com/srfahd/erdos-778/tree/42f331dc17ae493ce621855af72a43cd71c5e787). The previous acknowledged submission was [qgwv5g](SUBMISSION19.md).

## Proposed links

* [one_repeat.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/one_repeat.md)
* [odd_free.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/odd_free.md)
* [shared.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/shared.md)
* [corner18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/corner18.md)
* [paths18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/paths18.md)
* [mixed18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/mixed18.md)
* [first18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/first18.md)
* [isolate18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/isolate18.md)
* [reply46two.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/reply46two.md)
* [pad18.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/pad18.md)
* [switchC.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/switchC.md)
* [extra34.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/extra34.md)
* [RESEARCH.md](https://github.com/srfahd/erdos-778/blob/42f331dc17ae493ce621855af72a43cd71c5e787/RESEARCH.md)

## Text

Partial results on Erdős 778(iii), following qgwv5g. These results concern the game where Alice and Bob claim edges of a complete graph and Bob wants his maximum degree to be at least Alice's.

1. An extension valid in every odd order n >= 7. Let x be an endpoint of Alice's first edge and call Alice's edges off x while the star at x is unfinished interruptions. Bob can win if the interruptions consist of a matching together with at most one two-edge path disjoint from that matching. The path can occur at arbitrary times. There is no numerical cap and all play after the star fills is unrestricted. In even orders n >= 8 the same conclusion holds through 1 + floor((n-2)/4) interruptions.

Bob repairs a captured delayed response by taking two crossed edges in place of the two images. In odd order there may also be two red edges fixed by the partial involution. In the linked-play argument, force the sign of one discrepancy by prescribing a particular opening when stealing a strategy. This bounds the sum of the two largest entries of the linked score vector by two, contradicting two strict red wins. See one_repeat.md, odd_free.md and the separate terminal lemma in shared.md. The proof for these families is independent of computation.

2. A new sufficient condition for order eighteen. It is enough that Bob can win W10, the maximum-degree game on ten in which Alice has already taken two adjacent edges and she plays again. We do not decide W10. Previously the reduction also required a different game D10. We eliminate it by preserving the three links to a withdrawn pair until the next red move. For three exceptional branches up to symmetry, remove one corner of a triangle and solve an auxiliary game of six or eight moves. The two forty-move games with a uniform blue degree requirement of three are verified by six18.cpp. A shorter independent reduction covers A04.

The four-hole table in paths18.md also removes all remaining uses of W10 in the 16/12 branch. On K10 minus any four edges, Bob playing second can get blue degree at least three everywhere exactly when the missing edges have maximum degree at most three. The proof reduces the ten possible shapes under that bound to four finite tests. After 46/16, 24 terminal lines of the present strategy still use W10.

The proofs and C++17 and Python reproduction instructions are in the linked notes. The verification checks all red moves at each required state, caching complete keys. The searches need not enumerate all possible strategies. Only positive certificates are used.

3. Further results on the earlier triangle approach to sixteen, independent of the full order-sixteen proof in bqfyx6. Bob's different reply 18 to 89 after 08 in position C covers all but one of the 1,088 ordered pairs of subsequent red moves, with unrestricted continuations after each covered history. This does not claim C is settled. In D after 03/89, the red certificates together now exclude 21 of 33 blue replies.

The general third question remains open here.

## AI disclosure

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, checked the reductions and repeated computations. The red searches in extra34 have separate verification traversals, with the logs and code reviewed. No human review, formal verification or priority determination claimed.
