# A growing number of disjoint interruptions in odd order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) an interruption of the initial star is a red move off its center while a spoke is still free.

Use the notation of [the even matching argument](matching_star.md). For odd n at least seven, Bob wins under the same disjointness condition provided there are at most floor((n-1)/4) interruptions before the star closes. The numerical bound can be deleted if Alice never uses both last unassigned leaves in the same interruption before the terminal comparison below.

## Invariants

There are m=n-1 leaves. Begin with two opposite signed spokes and all leaves unassigned. The pool of unassigned leaves now has even cardinality, equally many signed leaves of either kind, and an even number of undecided spokes. There is no fixed point. Use the same assignment, reserved splits, ambiguous blocks, and delayed images of red edges as in even order. With at least four leaves in the pool, only the following shortages can occur.

* Both new endpoints are signed and exhaust the only positive and only negative. Give them two undecided partners as a block.
* Both are undecided and exhaust all undecided leaves. Give them one partner of each sign as a block.

With just two unassigned leaves one new endpoint can still be paired with the other. The only prohibited step is when both are new and exhaust the pool of two. This cannot happen within the stated bound because each earlier interruption has used at most four leaves of the pool. The protection of pending replies and invariance under the different block orientations hold by the same proof as for even order.

Follow the same timing rules, except for the following stopping rule. Whenever Bob would play a blue spoke and this would settle the last undecided signs, stop immediately before that blue move. This includes Bob answering a red spoke in the last undecided split or the last two undecided pool leaves, and Bob opening the last undecided split in blue to settle a debt, or as the direct response to a new interruption with ambiguous image. No other step can remove the last uncertainty, because assignment never decides signs. There are initially m-2 undecided spokes.

For clarity, on Alice's turn the actual spoke imbalance is -D, where D is the number of unexecuted blue leaf replies. Since the intended final imbalance is zero, the number of promised red spokes equals D. Thus until stopping, a promised red spoke played by Alice always finds a debt to pay, either immediately determined or requiring a block to be resolved. There is no shortage of spokes for her to take apart from the other legal choices in the game.

## Virtual completion

At the stopping time, provisionally perform the last blue spoke move and promise its split mate to red if still free. All signs are now settled. Match any remaining pool by opposite signs. Call the prospective last blue spoke b, and let D denote the current number of unpaid blue leaf replies. There are exactly D promised red spokes apart from b. Indeed at this Bob turn the actual spoke imbalance is 1-D. Every unpaid image is free and meets an earlier red interruption, so **Alice cannot play any of these D edges while any spoke remains free**, by the disjointness condition.

Consider the leaf game G with all spokes colored as intended and every blue leaf debt paid, ignoring turn counts for this comparison. The signed scores reverse under the involution p, and the remaining graph is invariant. Each internal edge of a pair of leaves is still free, so G has at least three moves.

* If Bob wins G as second player, play b in blue. Whenever Alice takes a promised spoke pay one unpaid image. They remain protected through her last spoke, and a response is made immediately on Bob's next turn. On the other moves play the second-player strategy in G.
* Otherwise, by the odd-order [signed symmetry and last exchange](starinterrupt.md), Bob as first player in G can force F at most -2. Instead concede b to red too. This raises just one leaf score by two, hence Bob can ensure F at most zero on this increased game, and by the last exchange he can also exclude all zeros there. Start that game immediately. The first D red spokes pay the D outstanding blue leaf moves, in any order. Only after all D debts are paid can there be an extra red spoke. This is a concession handled by the spare-edge simulation. The minimum leaf score is then at most -2, covering the center's score of at most two.

In the first case, if G is exhausted before the spokes, only red spokes and protected replies remain. Alice must pick a spoke, and Bob pays one debt. Should G finish on an Alice move leaving Bob to start the unfinished part, he pays a debt first and at the end may have to take one spoke in blue instead of the promised red. This only helps him. In the second case the same convention applies if the simulated board has run out. Whenever he has to move without a simulated move, pay a debt if possible, otherwise take one of the conceded spokes in blue. Since this happens only when all actual core moves are gone, it can only decrease the final scores. If an extra blue move is taken in the simulated core keep it free in the simulation. Finish a truncated simulation hypothetically with the required alternating colors.

No assumption on Alice's moves after the star closes is used. Even the restriction on new interruptions exhausting the last two leaves is irrelevant after virtual completion, when only protection of the unpaid blue replies is needed.

The debt count need not be bounded even under the numerical hypothesis. Let m=8k and name the leaves 0 through 8k-1, with the opening spokes 0 and 1. For i=0,...,k-1 interrupt on the signed pair 4i,4i+1, answered on the fresh pair 4i+2,4i+3 as an ambiguous block. Between these interruptions create the next two signed leaves by an ordinary spoke move and reply. Then give all remaining unassigned leaves opposite signs in successive spoke rounds. Use the blue edges' endpoints to interrupt with 2,4k and then 4i+2,4i-1 for i=1,...,k-1. These k edges form a matching with all earlier red interruptions. Each resolves one new block by a blue spoke and leaves a new unpaid reply. The terminal comparison on the final such move has k unpaid images, with exactly 2k=m/4 interruptions so far. The displayed choices use least available labels in the pool and resolve the indicated block at each step.

## Checks

Run `python3 -B matching_odd.py`. The [script](matching_odd.py) checks the invariants up to the terminal comparison, exhaustively for orders 7 and 9 with the numerical bound and 7 with only the last-pair restriction and by sampling for larger orders. The argument after that comparison is mathematical.
