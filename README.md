# Erdős 778 · Three edge-coloring games

Fahd AfwAllah · Research notes for review · 23 December 2026

## Results by question

Erdős Problem a Day has posted automated reviews of several submissions. The site [verified the computer-assisted proof for order fifteen](https://erdosproblemaday.com/submission/u5z89m) and [verified the unconditional win on sixteen vertices](https://erdosproblemaday.com/submission/bqfyx6). The [earlier reduction](https://erdosproblemaday.com/submission/62n9us) has a separate partial review. These establish which computations the reviewer reproduced. For example, [the review of the second game](https://erdosproblemaday.com/submission/wnfcdu) reproduced the finite checks and left the potential arguments for independent review. The statements below describe the results claimed in this repository.

On 23 December the site [verified three delay bounds](https://erdosproblemaday.com/submission/vqh3bh) with denominators $8k$, $64(k+3)$ and $196k+672$ in their stated ranges. The [standalone paper with a complete code appendix](vqh3bh.md) collects just those bounds. This does not include position B or the later stronger coefficient for the mixed case. Its reviews of [order twenty](https://erdosproblemaday.com/submission/wv5a5f), [peak bounds](https://erdosproblemaday.com/submission/xw4fd9), [projection](https://erdosproblemaday.com/submission/yjdak6) and [separation](https://erdosproblemaday.com/submission/c7w2e4) are partial. The [Lean project of Alejandro Perez-Valseca](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/README.md) independently completed the missing residue for separation before our submission.

The [order-seventeen review](https://erdosproblemaday.com/submission/sdsahj) reports successful runs and leaves the table coverage unverified. [A second implementation](audit17.md) now tests coverage on the submitted files and rejects eight corruptions. The [order-eighteen and nineteen review](https://erdosproblemaday.com/submission/yajjvd) identified a portability issue in eight of the order-nineteen searches. The [corrected search order](chain317.md#verification) now gives identical outputs on GCC 13.4 and Apple Clang 21 in our [two-compiler test](checkorder19.sh). Both reviews are partial. The [time-bound review](https://erdosproblemaday.com/submission/4xv7mx) verifies the prescribed-time lower bound only, in addition to three scripts.

All three games are played on a complete graph. Alice opens in red and Bob plays in blue. In the first and third games each takes one free edge per turn and Bob wins ties. In the second he takes two and needs a strict win.

| Question | Scope | Result |
| --- | --- | --- |
| (i) Clique number, one edge each | Partial | [Fixed replies](pairing.md) cannot guarantee Bob a tie on sufficiently large boards, even after a short adaptive opening. |
| (ii) Clique number, one against two | All orders in the question | [Proof by ranges](#proof-by-ranges) that Bob wins for every $n>3$. |
| (iii) Maximum degree, one edge each | Partial | Bob wins for orders [4 through 13](adaptive.md), [14](joint.md), [15](fifteen.md), [16](win16.md), [17](win17.md), [18](win18.md), [19](win19.md) and [20](win20.md), and [on a set of lower density at least three quarters](degree.md). Among orders at least two, only five admits a [winning fixed pairing](degreepair.md) for Bob. |

In a fixed pairing strategy Bob partitions the available edges into pairs and responds on the mate of Alice's choice. One singleton is allowed for parity. For each such strategy the defeating play may depend on the pairing. General adaptive play remains open in (i) and (iii).

[The third spoke round](threebase.md) now reduces the first two interruptions involving positive leaves to two families. In [one of the remaining histories](deflect.md) Bob can take 29 before Alice reaches five. [The blue triangle](trireader.md) gives 40 further cases, completing the interruption at 9A and all the repeated contacts for 39 except the separate branch with a red edge 12. This is part of the strategy for the marked game leading to order twenty-one.

**[An exact test with a row allowance](fullbonus.md)** covers a core with any surplus $b\ge0$ of blue edges. Allow positive scores in the crossing rows totaling up to $2b$. With enough fresh rows Bob can meet this bound and keep the exterior comparison nonpositive precisely when the labels can be paired with opposite scores, the free internal edges have the required parities, and each row's score covers its unmatched links. This test permits the choice of pairs to be deferred throughout the game.

**[An exact reduction for all initial color counts](forcedpairs.md)** applies to any even number of exterior vertices with enough fresh rows. Bob can maintain nonpositive rows and a nonpositive exterior comparison exactly when he can satisfy a fixed set of pair bounds simultaneously on the residual board. After proposing a pairing, [the remaining game](forcedpairs.md#bounding-the-remaining-game-in-terms-of-the-excess-alone) has at most $3w$ vertices and $2w^2+w$ moves, where $w$ is the positive part of the core's red excess. The [individual tests](reserveneg.md) have a closed formula. [Allowing a row to reach two](oneexcess.md) gives another classification for matching openings.

**[An exact criterion for removing vertices](reserve.md)** applies when Bob keeps every surviving row nonpositive and the core begins with at least as many blue edges as red. With enough fresh rows the [fixed test](exactpairs.md) is necessary even if Bob just wants the exterior extremes to sum to at most zero. [Allowing a late choice of pairs](latepairs.md) has a smaller sufficient threshold. [First replies](descent.md) constrain a least counterexample. A related [four-edge classification](polefour.md) treats two simultaneous strict strategies.

**[An exact minimax formula](columnexact.md)** determines the comparison of the two extremes for any number of [sequential columns](columnheat.md). For sufficiently many [interleaved columns](columnmix.md) and nonnegative total score, Bob succeeds precisely for a multiset of opposite pairs. A [shorter bound](columnbatch.md) also gives an infinite family separating the two rules. [For arbitrary real initial scores](interlace.md), the eventual minimax value is the largest sum obtained by matching the ordered extremes. These games model fresh rows when each red crossing requires an answer in the same row.

**[No two Alice wins within three steps from order three onward](gapall.md).** If Alice wins at $m\ge3$, then Bob wins at $m+1,m+2,m+3$. The [two-board classification](linked.md) and [the final exterior move analysis](lastgate.md) cover the missing residue of the transfer by three. Run `sh checkgap.sh`. [Submitted together with the fifth spoke round](SUBMISSION28.md), receipt [c7w2e4](https://erdosproblemaday.com/submission/c7w2e4).

**[Projection and compulsory choices in the degree game](prefixes.md)** · [Submission](SUBMISSION27.md) received as [yjdak6](https://erdosproblemaday.com/submission/yjdak6). [An estimate for graphs with a small vertex cover](layerpeaks.md) gives [bounds for every order](layerprojection.md). The error above the single-maximum threshold is $O((t+1)^{1/3}\log(n+1)+t/D_n)$ after $t$ moves.

[Fewer exceptional vertices by a flow argument](flowprojection.md) sharpen the sufficient condition to $M>D_n+(1+\varepsilon)\sqrt t$ when $t\to\infty$ and $t=o(n)$. [A short list of witnesses](lowprojection.md) is insufficient below $D_n$ by a smaller error at almost every order. [For a star](sharpenstar.md) we have a separate bound.

[A small game above a large lead](peakprojection.md) gives the exact winner using only vertices near the largest absolute lead. [An exchange of two blue edges](switchpeaks.md) changes the winner while preserving both color degrees at every vertex. Another switch leaves [both candidates legal but changes the unique winning move](forcedswitch.md), for either color.

**[Guaranteed degrees and the choice of a threshold](peaks.md)** · [Submitted together](SUBMISSION25.md) with receipt [xw4fd9](https://erdosproblemaday.com/submission/xw4fd9). [Two simultaneous lower bounds](bothpeaks.md) transfer across two orders with the roles exchanged. [After a triangle](neighborpeaks.md) even the parity of the winning degree must remain open in a hypothetical winning strategy for Alice.

[A common winning degree after two prescribed histories](peakintersection.md) is necessary if Alice wins. The two histories may come from different strategies. They can have arbitrary lengths when the reds in each form a matching. The common degree is for the chosen pair of histories. [With both first blue replies prescribed in each game](secondintersection.md), disjoint sets of winning degrees require a three-edge red star in one game and a star or a particular triangle in the other.

[The two guaranteed maximum degrees agree at almost every order](singlepeak.md) when each player is considered separately against an opponent minimizing that player's maximum. For the original comparison, [a late switch](latepeak.md) forces any successful Alice strategy to leave its winning degree undecided through $r(n)$ red moves for almost all orders, for every $r(n)=o(\sqrt{n/\log n})$.

**[Degree excess during play and an additional forbidden gap](time.md)** · [Submitted together](SUBMISSION26.md) with receipt [4xv7mx](https://erdosproblemaday.com/submission/4xv7mx). [Upper estimate](movingpeaks.md) · After each blue turn $t$, one strategy of Alice on any simple graph keeps the maximum blue-minus-red degree at $O(t^{1/4}\sqrt{\log(4+t)})$. [For each prescribed time](clocklower.md) Bob can force at least $t^{1/4}/16$ on a clique. [One strategy for every turn](allclock.md) gives $t^{1/4}/1000$. The upper estimate delays both the declaration of $o(n/\log n)$ possible maximizers and a threshold certified by arbitrary weights until at least $\lfloor10^{-8} n^2/(\log n)^2\rfloor$ blue turns for sufficiently large orders. Both colors can impose this delay on the other.

[After an initial red star](starrace.md), the threshold for forcing a strict win at its center is asymptotic to the signed guarantee $D_n$ for one maximum, unless a current pair already prevents it. In this statement the threshold counts blue replies away from the star.

[Controlling the early degree excess](earlypeaks.md) lets Alice delay Bob's choice of a set of at most $\sqrt n/10$ possible blue maximizers through $\lfloor n^{3/2}/(10000\log n)\rfloor$ blue moves, for all sufficiently large $n$. The same delay applies to any choice of a separating threshold and weights on all vertices. [Balancing the crossings](crosspeaks.md) extends the set bound to **every** $s=o(n/\log n)$.

[The same agreement holds with a margin of one](marginpeak.md) or larger on the allowed loss. On regular graphs [a convex penalty](walkpeaks.md) forces a linear number of large degrees. A [quartic potential](quartic.md) forces many scores of **both signs in the same play**, so even if Bob waits until the end he needs linearly many pairs to cover the scores above any fixed ceiling. [Declaring pairs and ceilings together](ceilingpairs.md) with a fixed ceiling requires a quadratic number of moves in the worst case, even with a sublinear budget of positive margins.

**[Four classes of interruptions, the remaining transfer and limits on pairing](general.md)** · Run `sh checkgeneral.sh` for the short checks. [Submitted together](SUBMISSION22.md) with receipt [9mr3hg](https://erdosproblemaday.com/submission/9mr3hg).

**[Quadratic delay for commitments to groups](groups.md)** · Run `sh checkgroups.sh`. [Submitted together](SUBMISSION23.md) with receipt [vqh3bh](https://erdosproblemaday.com/submission/vqh3bh). Even if Bob can mix sizes from one to seven and leave any fixed number of vertices outside, Alice can prevent an early commitment. [Charging the links at groups of six](chargefive.md) improves the bound for mixtures. A [uniform extension](growinglog.md) now gives a quadratic delay for **every fixed maximum group size** and a fixed number of exceptions. The proof uses [four active vertices](fouractive.md), [discrete convexity](fixedblocks.md) and a second [method of setting pairs aside](broadgroups.md).

**[Bob wins on twenty vertices](win20.md).** Use `sh check20.sh`. [Submitted together with the bounded group result](SUBMISSION24.md), receipt [wv5a5f](https://erdosproblemaday.com/submission/wv5a5f). The [marked sixteen](mark16.md) reduces to [two interruptions](center14.md) on fourteen. One reply [retains two links](mobile.md) until the intersection of two red edges becomes known. Another uses a [seven-spoke bound](hseven.md).

[In the marked fifteen](sixlow.md), if the center reaches four and then all six pairs of leaf signs are settled by spoke play, Bob can withdraw two of the six negative leaves at sum at most minus six within five blue moves. [One stage earlier](sixplus.md) the strategy covers 37 of 67 moves. For the remaining mixed interruption, [no prescribed seven leaves](sevenbound.md) suffice as targets if the last spoke is conceded. [With that spoke free](minseven.md) exactly one set of seven and all 21 openings inside it suffice for the minimum alone. [The fastest guarantee](minclock.md) needs six rounds. A [separate reduction for the comparison](mixedstart.md) covers 3,915 of 4,095 two-reply histories in that branch. [A third move](third03.md) leaves two types of exceptions. [The replies at leaf 7](third7.md) settle the first type. [The replies at 0](third0.md) leave only 06 in the second type. [Changing to 07 one move earlier](third07.md) avoids this branch and proves Bob wins $U_5$ for all 67 replies. At $U_4$ the [two-positive strategy](fourPP.md) and its [two final branches](finishPP.md) cover every edge between positive leaves after the first blue spoke. [Opposite signs](fourmix.md), [the two mixed exceptions](finishmix.md) and [the two fresh types](endfresh.md) complete the [strategy at the fourth round](u4.md) for all 69 red choices. Earlier interruptions still matter for order 21.

In an earlier route [orders twenty and twenty-one](upto21.md) reduce respectively to three games on twelve and thirteen vertices. On twelve there is an alternative using a path and a position on ten. [A single sufficient game](onesingle.md) combines the three hypotheses with one extra move at a vertex. The [reduction for R](twins12.md), [game L](twelveL.md) and its [adaptive finish on ten](tenL.md) settle R unconditionally. For $Y_3$ both [07](sevenY.md) and [16](y3.md) work by [different ten-vertex finishes](tenY.md). The [second interruption](y2.md) completes [the marked fourteen, Q16 and M18](marked14.md). The [diamond on twelve](diamond12.md) resolves both late branches after 16/12 in the opening for twenty. W and D on twelve still suffice for twenty. [Alternating two centers](doublecenter.md) gives three further twelve-vertex games for a separate approach via sixteen.

[A further forbidden gap](gapfive.md) applies when Alice wins at any odd $m\ge3$. Bob then wins at $m+5$. [Sent separately for review](REVIEW29.md) on 23 December 2026. The extension to the second odd residue uses [Perez-Valseca's degree strengthening](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/Star/Sharp.lean#L36-L40). [Conceding the special move](markedodd.md) obstructs direct iteration of this strategy. The lower density bound remains three quarters.

For $2h+1$ extra vertices, consider starting a core of odd order $m\ge 2h+4$ and keeping $h$ exterior pair sums nonpositive, one exterior score at most three and each core row at most one. For odd $h\ge3$ [Alice](gapmatching.md) can prevent this strategy by a matching. For even $h\ge2$ [Bob](gapmatcheven.md) can secure these guarantees against any matching up to commitment. For **every even $h\ge4$** in this range, [one repeated endpoint](gapevenall.md) lets Alice prevent every such commitment, even allowing Bob to vary his entire opening. The [component lemma](onepath.md) reduces all these cases to [four pairs](gapnine.md), with a [worked example](deflectgap.md) for the three-round matching defense. [With one or more marked vertices](twomarked.md), fixing the pairs of a proposed withdrawal too early can let Alice defeat the plan by repeating a single endpoint.

[An earlier version of the transfer in the missing residue](earlygap.md) permits arbitrary early choices in ordinary rows up to a linear bound. It starts by [changing the pairing after the core fills](lightcore.md). Earlier exterior moves can use every ordinary row once. The proof uses the actual location of the minimum after a narrow core victory. A separate [signed clique comparison](dualsign.md) relates the problem of excluding a small ending to two smaller games. A [further extension](usedrows.md) admits two uses of a row under conditions on the remaining open rows. For the two adjacent second moves in that opening, [only an early last ordinary spoke can evade the transfer](lastv.md). [An exact exterior test](lastfight.md) restricts how many positive rows can already be full in that exception. [Protecting selected rows](criticalrows.md) also bounds how late that spoke can occur. [Prescribing the opening](criticaltime.md) covers up to $(m-3)/2$ free core edges at that time.

The [classification at every size](linked.md) leaves only complete bipartite graphs with two centers in the critical residual game, resolving [case II](twoactive.md#the-family-and-its-application) for $m\ge11$. The earlier [enumeration](twoactive.md) went through fourteen free edges. [The same classification](twodefect.md) holds at any size if the negative score in a light outcome has at most two possible locations. [All possible locations](defectcover.md) form a vertex cover of their component. [Connectivity](connected.md) now puts all active vertices in that component. [Three sites are impossible](ternaryrows.md) by [a reduction to three centers](threecover.md) and a bounded test.

[At deficiency two with two trees and the additional exterior slack hypothesis](peaklinks.md), total positive score three in the exterior forces three independent vertices at mutual distance two. A [unique common neighbor](peakunique.md) forces a further tight configuration.

[With four sites](fourinner.md), the graph is bipartite and [both signs must occur](neutralfour.md) in the other part. With four sites and even row degrees, [at least 144 edges](evenfour.md) would be necessary. [Eliminating the remaining cases](evendone.md) forces at least two rows of degree three. [Matching opposite signs](matchedfour.md) separately for each triple forces all rows of degree four to be neutral and [at least one such row to occur](matched3.md). [Even that remaining case is impossible](matchedmix.md), so some triple has unequal counts. With neutral rows of degree four [at least two triples of each sign](oneunmatched.md) remain after matching. Among rows of degree four [at most two are positive](fourbound.md) if the negative count is at most two above the positive count. When the positive count is at least the negative count, [at least four triples remain unmatched](tripledeficit.md), rising to eight in the presence of positive full rows. [At least four triples remain unmatched](positivepair.md) for all sign counts. [Degree two on the opposite side](subdivision.md) settles the classification for any number of sites in the bipartite case, [even allowing up to four rows of degree three](fewtriples.md).

**[Guide to the residual game and the incidence proofs](incidence.md).** The two-center classification holds at every size with [Hall deficiency at most one](allone.md), and through [deficiency four](fourbelow.md) when every initial score is at least minus one. For nonnegative slacks and deficiency two, any exception must have [two disjoint trees](twotrees.md) in the smallest set of maximum deficiency, [including the case of equal counts](cyclicboard.md).

A [contraction argument](contraction.md) restricts how vertices of degree at most two can occur in a smallest counterexample. [Successive projections](projective.md) settle the classification if at most five vertices remain after the deletions. [Projected connectivity](projectconnected.md) also holds above two remaining moves, and [paths and cycles](projectpaths.md) settle the classification at maximum projected degree two.

[An adaptive rule](adaptivecrit.md) can change which rows to protect and switch core strategies on contact. [Starting in the unfinished core](startcore.md) also works under a separate first-player condition allowing light outcomes. [A sharper exterior strategy](startone.md) then requires robustness to a single doubled positive row and permits protection of all but at most five open positive rows. [The resulting bound on protection](startsharp.md) is exact in the exterior test with Alice first.

Bob wins (iii) if Alice interrupts the initial star **at most three times** before it fills, for [even orders from ten onward](three_even.md) and [odd orders from seven onward](three_odd.md). Her later play is unrestricted. Smaller checks suffice for two interruptions in [even](two_even.md) and [odd](two_odd.md) orders from eight onward. See also the [one-interruption proof](starinterrupt.md) from order six. For $n\ge6$ Bob also wins when Alice may switch between the two centers of the first edge arbitrarily, with [at most one move off both centers](double.md) before their incident edges are exhausted. For $n\ge7$ the [two-center strategy](doublehub.md) allows an arbitrary star or a triangle of interruptions off both centers, with no announced hub. A separate [three-interruption proof](doublethree.md) permits three arbitrary red edges off both centers at orders from eight. The [four-interruption reduction](doublefour.md) leaves a triangle with a pendant edge. By [delaying one choice and comparing two possible replies](allfour.md), **Bob wins with four arbitrary interruptions at the two centers for every order from four**. There is no restriction after both centers fill. A [strategy with no numerical bound](doublemany.md) allows arbitrary interruptions joining partners, interleaved with moves between different pairs subject to two restrictions. These allow the early red moves to form any matching on the leaves. One restriction is [needed only at the last free spoke](lastmany.md) and can be dropped entirely [with up to two new internal edges then](threelive.md) or up to three in total.

**[The ten-move argument](tenmoves.md) removes the last exceptional link.** With two centers from order eight, Bob wins if between every two nonsingleton partner pairs the red interruptions lie in one orbit. Both edges of the orbit can be red. Red edges joining partners or touching a singleton are unrestricted. The one-center version holds in odd orders from nine. The argument alternates between two hypothetical plays of Alice's strategy, letting Blue choose which copy to move in whenever both copies need a blue move.

After the grouped payments, [one of the four rows and columns may be unrestricted](threelines.md) in the final untouched block. [Four forbidden orders](fourarrows.md) suffice with the same labels, allowing both links in either column if played in the right order. Play elsewhere is then unrestricted.

A [partition test](linkorders.md) uses arbitrary free links and forbidden orders between them. For identical symmetric restrictions the [exact test](linkmatching.md) is whether a type has at least two neighbors. The [limit on a direct extension](columnlimit.md) explains why simply splitting all columns across two copies from the first move does not suffice. [This obstruction respects the actual turn order](columnorder.md) on both boards under the indicated schedule. **[The unrestricted local replies](dualspokes.md)** also fail when there are at least [41 leaves](fewerspokes.md). The obstruction even [allows early exterior choices](fewerspokes.md#allowing-early-exterior-choices) by Blue of maximum degree $D$ with $m\ge12D+61$ leaves. With joint control of both red plays one can obtain two strict wins, against every choice of local blue moves within the schedule. Run `python3 -B dualspokes.py`. In a separate [game with sequential columns](obstruction.md), the test comparing only center scores fails for any fixed number of centers and sufficiently many leaves. [Actual opposite leaf colorings](matchedleaves.md) realize both strict victories in that model in the two odd-size edge parities.

[Linking two plays before the last spoke](duel.md) removes the bound on internal interruptions when at most one red interruption joins any two distinct pairs. For even orders from eight, [the last-link argument](duelflag.md) allows both links of one orbit, with at most one further excluded red move during the entire game. For odd orders from eleven, [a single-center strategy](duelodd.md) permits **both edges of one orbit** between each two pairs. It also permits unrestricted play at two designated leaves, arbitrary internal interruptions and all continuations after the star fills. [A counterexample](mirrorlimit.md) shows that the rule of mirroring every ordinary interruption until the first internal one fails even when Alice makes just one internal interruption. Bob can [switch to an internal edge earlier](premirror.md) to defeat these counterplays, and a sufficient test uses Hall's criterion.

**Bob wins if the interruptions form disjoint paths and cycles** for all orders from four. The [degree-two proof](degreeduel.md) covers more generally every graph of interruptions whose triangles are components and which has no dominating edge. It uses both centers from order eight, or one center with two unrestricted leaves in odd orders from eleven. The finite solutions cover the smaller orders.

For [triangle-free interruptions](twocolumns.md) the two-play argument only leaves a single marked pair at the payment stage. It must dominate every nonisolated vertex there. This uses two columns that need not be partners.

For odd orders from nine [the five-move exchange](balance.md) also allows balanced dominating edges, for instance a complete balanced bipartite graph of interruptions, provided every triangle is a component.

**Bob wins if the interruptions form [any disjoint union of stars](forest.md)**. The centers and sizes may all be unknown. This includes a single spanning star, for which the preceding degree test does not apply.

[Opening one of a matching of remaining orbits](mirrormatch.md) also allows Bob to switch successfully. The matching must include the newly opened orbit. In a different direction, [a sparse attack](sparsemirror.md) needs only $O(\sqrt{n\log n})$ mirrored interruptions before the first internal edge, all sharing a vertex. The subsequent play may violate the orbit limit.

**Bob wins for every order from four if the interruptions form a matching**, regardless of their number. The [even-order proof](matching_star.md) permits delayed blue replies. The [first odd-order strategy](matching_odd.md) has a restriction on the last pair that [a change of target removes](last_matching.md). A further [one-repeat argument](one_repeat.md) also permits a path of length two among isolated edges, up to a bound growing linearly with the order. The [odd-order extension](odd_free.md) and [even-order extension](even_free.md) remove the numerical bound. **In every order from four, Bob wins if at most one leaf repeats among the interruptions and that leaf appears at most twice.** **Bob wins for every order from four if at most one leaf repeats, with no bound on its degree.** The interruptions can form an arbitrary star plus a disjoint matching. Use the [odd-order proof](hub.md) and [the even-order proof with six local comparisons](allhub.md). The proofs for orders seven and above are mathematical. The earlier finite results cover orders four to six. The [submission of the matching results](SUBMISSION19.md) was acknowledged as [qgwv5g](https://erdosproblemaday.com/submission/qgwv5g).

In odd orders from nine [two arbitrary leaves may repeat](twohubs.md). They may be adjacent and their degrees are unrestricted. Two further designated leaves outside the interruption graph are free of restrictions.

**Bob wins for every order from four if every two interruptions meet.** The [intersecting-family strategy](pure.md) allows a triangle as well as a star of arbitrary size, with no center announced in advance. The earlier [one-exclusion strategy](hubedge.md) for a star plus a matching admitted [a local correction](isolated.md) and [two more patterns](flagmore.md) before the [remaining exclusion was removed](allhub.md). For the related [triangle with a positive singleton](tripcert.md), four local comparisons use a permutation involving two more leaves.

For odd orders from seven, [a different first reply](coverodd.md) allows two leaves to cover arbitrarily many interruptions, with **only one leaf specified** to Bob in advance. The [extension with a disjoint matching](coverhub.md) allows unrestricted interruptions at the chosen leaf and the second endpoint of the opening edge, with at most one vertex repeating in the remaining interruptions. The same strategy also [allows those remaining interruptions to form a triangle](covertriangle.md). For [even orders from ten](covereven.md) the two unrestricted leaves allow a triangle or a star of at most $(n-6)/2$ interruptions in the remaining set. [Removing the bound](coverlate.md) leaves a single late type of exception, with one score three and every other score of absolute value one.

In [the other order of play](corefirst.md) Bob can start anywhere in the clique off the two centers and win with [up to two early red spokes](early2.md) before that clique fills. The [one-spoke strategy](early.md) is simpler. The bound on a different policy in [the core comparison](corefirst.md#4-an-obstruction-to-using-the-core-comparison-alone) already applies [with four leaves](corefour.md). He compares the sorted lists of scores, including the multiplicities of the two extremes. For the test allowing any favorable core outcome after a block of early red spokes, [three suffice from five leaves](earlypasses_extension.md) to defeat the test even with unrestricted blue replies. With [immediate blue spokes](earlysharp.md) the exact threshold can be lower.

For orders congruent to two modulo four, [complementary plays](complement.md) need not be connected by single exchanges. After allowing independent permutations in each class of exterior moves, Red can make every complementary outcome a strict victory exactly when some class has odd size. This leaves the other outcomes uncontrolled. With no enlargement, [just two complementary outcomes](pairsize.md) are possible on ten moves and on every even board of at least eighteen moves. When the edge count is odd, [an exact degree-list criterion](spectrum.md) describes the realizations unchanged in degrees after exchanging all colors except the opening edge. If Bob fixes the groups of opposite scores with a possible exception, [at most two pair interiors can remain free](twoloops.md).

A separate [strategy-stealing argument](steal.md) shows that any winning strategy for Alice would have to allow plays in which either endpoint of her opening edge is the unique vertex of maximum red degree. The [irregular-graph extension](irregular.md) identifies a possible exception and gives examples. Any winning strategy on a clique must allow at least $n-1$ [possible unique red maximizers](cover.md). It cannot guarantee that one vertex remains a maximizer [after any prescribed first reply](sameprefix.md).

The [submission of the interruption theorems, structural results and reductions](SUBMISSION18.md) was acknowledged as [fnhuu5](https://erdosproblemaday.com/submission/fnhuu5).

Two general results delimit possible strategies in (iii). In some [legal positions for every order from nine onward](witnesses.md), Bob wins but needs $`\lfloor(n-1)/2\rfloor`$ possible witnesses if he is to designate them immediately. A separate [conditional obstruction](four.md) applies to using a hypothetical first-player win on a smaller clique when adding four vertices. For [an odd number of added vertices](gapodd.md), there are limits to keeping a prescribed number of pairs at nonpositive sums even if Bob chooses the core adaptively. With [three vertices outside an odd core](variable.md), even choosing the comparing vertices at the end need not suffice. [Two possible core profiles](universal3.md) already defeat any uniform comparison in the missing residue. [Leaving the blue opening free](virtual3.md) also has a limitation when the opening is designated at commitment. See also [three individual bounds](gapthree.md) and [the obstruction with four extra vertices allowing a positive exterior sum](fourmax.md), with [explicit pairings](fourmaxshort.md). On a board with [four vertices outside a core of at least 192](fourlarge.md), Alice wins against every policy that designates a core with no red edge and a blue move already played and limits all but one of the crossing rows to nonpositive sums, allowing that row at most two. A [later choice of the core](fourfast.md) is possible in the obstruction for all core sizes from 60, even with a growing number of red edges. For any fixed even number of removed vertices, [a bound for complete rows](heatrows.md) also rules out [a particular comparison of two early withdrawals](twoplans.md) for all sufficiently large orders.

### Part (iii) at orders 18 and 19

**[Bob wins against every legal play by Alice](win18.md).** The final change is to [answer 27 by 17](branch27.md), with four edges still available to the withdrawn pair. It covers the last two lines of the earlier strategy. The first unclassified order here is now 21.

**[Bob wins on nineteen vertices](win19.md).** Use `sh check19.sh win` for the proof checks. The [opening reduction](reduce19.md) uses three games on eleven vertices. [The move 13 is settled](split19.md) including the last two continuations [29](red29.md) and [78](first78.md). [The move 17 is settled](stage215.md). [The move 9A is settled](line46.md). By [preserving one last link](lean27.md), the branch ending in `46/16 27/17` also works on **19 and 20**. In the [one-red-edge game with a link](pendingq.md), Bob can always remove two vertices and use the smaller one-red-edge game. This also covers [the branch 26/12](linked19.md) after 15/45 on 19 and 20 vertices. On nineteen [the reply 24 after 46/12 67](answer67.md) closes the entire 46 branch.

On nineteen, after 16/12 06/56 07/05, [the reply 24](holes19.md) wins against 89. [Keeping two links](diamond19.md) proves it wins against 78 as well. In the five-hole game on ten with maximum missing degree three, [one reduced demand anywhere](reduced10.md) suffices. [Three centers](three15.md) give the bound of four outside pairs of nonpositive sum for every graph of at most six preplayed red edges on fifteen with maximum degree at most four.

On the way to 19, [the marked seventeen with a blue edge](m17links.md) reduces to three red graphs on eleven vertices with Bob to play. Alternatively [one spoke round](oneround.md) reduces all three larger games P13, Q15 and M17 to a single position on eleven with Bob next. [No immediate withdrawal](cut.md) with the usual crossing limits works even before those interruptions. [Continuing the two interrupted stars](lowstar.md) reduces this to nine response types across two stages. Delaying the blue replies also covers [three](pendingstar.md), [four](fourstar.md) and now [five more interruptions](fivestar.md) in both games. [A strategy with sixteen links](pendingrow.md) leaves only exact balance at two negative vertices. [Alice can win](rowlimit.md) if Bob stays within those links while she exhausts them, for all nine remaining types. In two of those types, [a single early move inside the core](singleexit.md) also loses when the other replies split the rows. With [two early moves](tworows.md), Bob handles the attack confined to the rows in all nine cases, changing the withdrawn pair in some cases.

In 334, [keeping one link](freshrow.md) covers 42 of 44 red moves after the fresh withdrawal. **[The remaining two moves also lose](tree334.md)** by changing the withdrawn pair or keeping all eleven vertices. [Case 337 also closes](path337.md) by withdrawing two vertices below a fixed maximum. In [case 317](path317.md) a similar strategy leaves three types of moves after 19/9A. [The 13/14 branch](chain317.md) then requires a further specific sequence. [Answering 14 with 15](second317.md) transfers the next branch to this one. [Changing 46/23 to 46/27](endchain.md) settles both. [The remaining 1A after 19/9A](leaf317.md) also loses, completing case 317. The [four prefixes](triangle314.md) in 313 and 314 reduce to one. The replies to [15](fork314.md) and [25](pair314.md) and the [branch with 13 and 14](narrow314.md) ending in [36](final314.md) settle 314. [The triangle after 13/9A 23](final313.md) also loses, completing 313.

**[The two fresh leaves](cross378.md) settle 378 and complete the third stage.** [Changing two earlier answers](line46.md) completes 9A at the second stage. The following calculations document the alternative line through [a single position](leaves256.md). [Postponing all play on eight vertices](pressure38.md) fails in this position, [even allowing one early round](once38.md). Alice also wins with [two early rounds or all early blue moves at 4](early38.md). [Playing 49 after 38](after49.md) reduces this case to eighteen further continuations. [Two replies after 14/39 13 lose](fatal49.md), including the one used in the reduction. [Two double withdrawals](double49.md) settle 45 and 58 after 34/59. [The reply to 5A](nines49.md) works after both 13 and 34. [Switching to 69 after 34](line34.md) and [to 16 after 37](line37.md) closes both branches. [The other long path](force6A.md) is a win for Bob with a unique reply. [Changing the reply to 14](change14.md) handles both long paths and leaves five first moves up to symmetry.

[The two types involving an endpoint of 12](early213.md) initially leave 36 continuations each before further symmetries. [A different reply to 13](twored213.md) initially leaves two moves after 13/9A 14/15. [The reply to 25](fork213.md) and [the continuation after 16](second213.md) leave only [late 18](late213.md) and [immediate 18](end213.md). Both lose, completing 13/9A 14/15.

After [a prior split on row 1](spoke213.md) and [the reply to 17](fresh17.md), six red moves initially needed further play in 13/9A 17/14. The continuations [24](pair17.md), [27](late27.md) and [47](late47.md) leave [28, 48 and 78](among17.md). [Two converging paths](last17.md) finish all three and give a win after 13/9A 17/14 in either order of the reds. [The triangle after 13/9A 23/14](red23.md) also loses. After [24/15](red24.md), [two endings](term24.md) leave five paths reaching red 67, 68 or 78. [All five paths lose](last24.md), completing the 24 branch.

After [27/14](red27.md), the [next reduction](other27.md) leaves eight continuations. The [47 branch](edge27.md) and [07 and 08 after 24](either27.md) leave five paths there. After [15/26](shift27.md), [both remaining moves lose](round27.md), completing the 15 branch. [The path through 28](join27.md) also closes and overlaps with one response to 58. [Two paths after 58](piece27.md) merge into [one solved ending](last58.md), leaving 26 and 57.

After [26](corner26.md), [two moves](other26.md) and [the last 57](last26.md) also lose. [The other 57](final27.md) completes 13/9A 27/14. [Negative pairs](negative213.md) and [links to 9 and A](links213.md) together with [links to 7 and 8](outer213.md) leave three representatives after 13/9A. [Extending 314](allow314.md) permits [splitting row 1](split19.md), leaving just 29 and 78. [Moving the red edge](red29.md), [answering 26](after29.md) and [the symmetric position](box29.md) eliminate 29. [After 78/14](first78.md) Bob has a complete response including [the branch 47/07](last59.md). After 78/14 and 24/25, [the reply 15/16](close78.md) works by [the symmetric position after 26](sym78.md) and further withdrawals. [Seven prefixes](next215.md) suffice for the move to a fresh leaf apart from the transfer to 213. [New responses to 46](two215.md) handle the 26 prefix and direct 58. [Withdrawal of 35](row35.md) closes 35/46 independently. [Withdrawing 46](row46.md) handles 25 and 57. [Both orders with 67](row67.md) and [both with 68](row68.md) admit complete responses. [The new reply 13/16](row13.md) eliminates the transfer to 213. [Withdrawal in Q](starq.md) with a small total allowance forces very particular marked games.

```sh
sh check18.sh win
```

For the fast table checks alone run `sh check18.sh tables`. The [reproduction notes](win18.md#6-reproduction) give the full list of computer-assisted steps.

The [joint submission for eighteen and nineteen](SUBMISSION21.md) was acknowledged as [yajjvd](https://erdosproblemaday.com/submission/yajjvd). It is awaiting a verdict. The earlier acknowledgement 9mmbud covers the two-line reduction only.

### Earlier approaches at order 18

[One sufficient game](corner18.md#consequence-for-eighteen) in the earlier reduction was W10. In W10 two adjacent red edges have been played and Alice moves next. The [earlier reduction](pad18.md#eliminating-m-for-every-order-in-the-theorem) also used D10, with one preplayed red edge and an extra two at a vertex off that edge. The same proof gives a conditional reduction at every order from seventeen onwards, with two more hypotheses for the general case. The [even auxiliary games](even14.md) supply those hypotheses at eighteen. Use `python3 -B pad18.py` and `sh check_even14.sh`.

The [wedge lemma](wedge.md) and [alternative 46 table](reply46two.md) confine the use of D10 to just two types of eighth red move. [A direct reduction to W10](deadline18.md) can be prevented through Bob's third reply in either of those positions. [Two different sufficient targets on twelve](outside18.md) and a [classification of exterior games with total slack four](slack4.md) give other options. In the second task Bob can protect [any nine of the twelve vertices](nineof12.md) chosen in advance, and [any ten containing vertex 1](tenof12.md). At each size from six to eleven [two choices suffice](embed12.md) to test all target sets. In both exceptional lines, Bob can [confine the unique red maximum](pairbounds.md) of any winning red play to a prescribed pair in a set of twelve.

[Withdrawing a fresh pair](first18.md) wins after 40 of the 60 opening choices in the reduced graph, with a different objective at the two withdrawn vertices. [Postponing two splits](mixed18.md) covers 60 of 64 first moves after 89 and 62 of 64 after 9A. [Removing a triangle corner](corner18.md) covers the remaining two moves after 9A. [Splitting six edges at vertex 4](isolate18.md) covers two more after 89. The [six-move strategy with 07](corner18.md#a04-and-a05) covers all four remaining moves after 89, eliminating D10.

For [five missing edges on ten vertices](fiveholes.md), Bob can guarantee at least three blue edges everywhere exactly when the missing graph has maximum degree at most three and its nonisolated part is not a diamond.

The [four-hole classification](paths18.md) avoids W10 throughout the branch after 16/12. At that stage the remaining uses of W10 were in the table after 46/16. Within that table, [a four-link strategy](fourlinks.md) handles the entire branch 17/57 28/12, using [a separate reply to 03](reply03.md) and [the other two corners](reply13.md). [Taking 2B immediately after 18](early18.md) settles the whole 17/57 18 branch. [Changing the reply to 48 and 58](reply48.md) leaves **only two of the original 24 lines**, namely 19 and 49 after 27/78.

In a separate approach, [any three red edges on twelve](star12.md) permit a ceiling of three off a pair of nonpositive sum. After either 48 or 58 [taking 29](linkmark.md#the-earlier-48-and-58-lines) gives the same position, where [all but one move](replymark13.md) are covered. The [two-target attack](tight.md) limits how many simultaneous bounds can be imposed after a withdrawal. The [triangle with a reduced corner](weakmark.md) gives another winning family on twelve. The final proof bypasses the remaining lines of this approach.

The [submission of the repeated-leaf theorems, two remaining lines and further triangle results](SUBMISSION20.md) was acknowledged as [9mmbud](https://erdosproblemaday.com/submission/9mmbud).

### Part (iii) at order 17

**[Bob wins against every legal play by Alice](win17.md).** Bob holds off on withdrawals in the critical branch. He plays [16 after 46](reply46.md) and [19 after 78](final17.md) on two different lines. In the latter he reserves an edge inside the final group of nine. This lets him use the W strategy, which gives Alice two preplayed red edges with a common endpoint. The order-eighteen proof uses a different answer to 78.

```sh
sh check17.sh win
```

This checks all opening tables, the partition into 43 splits and the nine-vertex game on the last line, and the five underlying finite certificates. For details see [the proof](win17.md#4-checking-the-proof).

The [submission of the complete proof for this order](SUBMISSION17.md) was acknowledged as [sdsahj](https://erdosproblemaday.com/submission/sdsahj). It is a partial result on (iii).

### Earlier approaches at order 17

The [reduction to a fourth red move of 15](close17.md) now leads to the full proof through [the fifth move](after15.md) and [the following tables](after16.md) with the two updated replies. The underlying [wins on thirteen and fifteen vertices](q13.md) include a game with a choice between taking one pending move and splitting two. An [alternative game on eleven](common11.md) and [a loss with two marks on nine](double9.md) explain two intermediate attempts.

A different [sufficient position](single17.md) follows `01/02 13/12 03/23` and a red edge avoiding these four vertices. In this position Bob [has to allow a red majority in some row](cross17.md) of four crossing edges. The proof holds with any core of order at least thirteen. At order seventeen, [even nine guaranteed rows suffice for Alice](nine17.md). On larger boards in this family, a winning Bob strategy can protect only [a sublinear number of rows](fraction.md).

The [older five-game reduction](seventeen.md) includes two interruptions when the [center has score four](high17.md). In these games [an immediate pair withdrawal fails under two stated guarantees](withdraw17.md). Bob wins on [nine vertices even when Alice plays the first three edges consecutively](preload.md) and from a [completed split star on the marked thirteen](split17.md). Two further [interruptions on fresh leaves](fresh13.md) are covered after three or five rounds.

The [submission of the earlier reductions and related results](SUBMISSION16.md) was acknowledged under **adx9bq**.

### Part (iii) at order 16

**[Bob wins against every legal play by Alice](win16.md).** After a red edge joins a red and a blue neighbor of the marked vertex, Bob plays at the blue neighbor before deciding which two vertices to withdraw. The proof checks 36,025 paths to the solved tasks, including seven new ten-vertex games. It avoids the earlier triangle entirely.

```sh
sh check16.sh win
```

The command checks all the required transitions, replays the marked eight-vertex certificate, and generates and checks every ten-vertex proof with two readers. See [the reproduction notes](win16.md#4-checking-the-remaining-tasks).

[A cost for repeated withdrawals](starprice.md) bounds the number of replies missing the marked vertex in a winning strategy during a run of red spokes. This rules out repeated reductions of bounded length with sublinear total score on the survivors, under the stated assumptions. [An exact vector-sum test](vectorpairs.md) shows that in orders $4h+2$, Alice can delay commitment to a specific partition of the remaining vertices into pairs, with two center ceilings of one and all pair sums nonpositive, for at least order $h^{3/2}$ moves. [The same growth rate as a lower bound](pairdeadline.md) holds in every residue with up to three exceptional vertices chosen at commitment time and prescribed targets. Even [without any targets on the exceptional vertices](adaptivecover.md), a winning strategy that eventually covers all but a fixed number of vertices by pairs with guaranteed nonpositive sums still needs at least order $n^{3/2}$ moves in the worst case. [Choosing centres adaptively](coverconstant.md) gives leading constant one, and [the extension to groups](covergroups.md) gives a quadratic obstruction for linearly many odd groups.

[Splitting every crossing block evenly](balblock.md) allows Alice to force a win. She can defeat such a commitment [after a whole star](balstar.md) and [through a quadratic number of rounds](baltime.md) on suitable openings.

[Playing on a small set](smallset.md) forces a **quadratic delay** for a fixed number of uncovered vertices. This works even without requiring a Bob win in the degree comparison. [An induced tree argument](treecharge.md) doubles the deficit estimate for pairs outside the support. With $4\le k=o(n)$ vertices allowed to remain uncovered, the resulting delay is at least $(1-o(1))n^2/(8k)$ moves. [The same obstruction for arbitrary groups](treegroups.md) gives a quadratic delay for linearly many groups of sizes not divisible by four and fixed $k$. [Groups of four](fourblocks.md) permit a zero sum in every group from the start. For every $n\ge12$, Alice defeats any strategy that promises nonpositive sums on a fixed partition into fours with at most three leftover vertices. [After one round](latefour.md) the same holds if both endpoints of the red opening are grouped and there are at least four groups. **[A quadratic delay](rectangles.md)** holds even when Bob chooses the groups adaptively and leaves any fixed number of vertices outside.

**General limit on the opening.** The [sharp star bounds](star.md) determine how many pairs Bob can withdraw after Alice plays only at the mark, while guaranteeing nonpositive pair sums and keeping its exterior contribution at most two. Even if he chooses when to declare his pairs within the rounds Alice can force, the core must retain at least $`N-2\lfloor(3N-2)/8\rfloor`$ vertices. This limit is attained. Run `python3 -B star.py` to test the construction.

The [submission of the proof for order sixteen and the sharp bounds](SUBMISSION15.md) was acknowledged under **bqfyx6** and is awaiting review.

### Earlier approaches at order 16

A [two-round opening](sixteen.md) reduces the remaining question for this strategy to one position on ten vertices with a preplayed triangle. Bob can force any loss to be 9–8 with at most three vertices of red degree nine. The [three openings of the triangle](triangle.md) have different bounds. After 23 Bob wins, and his optimal deadline for a single or joint commitment is nine. After 34 and 03 the same class of commitments is impossible through rounds ten and eleven respectively, even with adaptive choice of the odd threshold. Under one strategy Bob wins on at least 2,289,476 of 2,298,240 histories through four rounds. One uncovered history could still decide the game. After 34 the earlier policy led to [five residual positions](five.md).

The [two-round classification](exterior16.md) applies to all even orders from twelve onward. Under the stated exterior guarantees, a winning strategy exists exactly when Bob wins the marked game on four fewer vertices. Both possible first blue move types are included.

**[Alice wins position A](responses.md)** against all 33 blue moves and all later choices. [Alice can reach A on move 87](lift.md) if Bob follows the indicated opening, even with adaptive exterior replies under its guarantees. Bob needs an earlier change of policy in this line. In both X and B, after either 18 or 28, taking the other is Alice's unique winning reply. **[Alice wins B](extra34.md#alice-wins-b) against all 35 blue moves.** She answers 26 of them with 18. [Verified red wins](extra34.md) also exclude seventeen in X and **all 33 replies after 03 and 89 in D**. [After 04 in D](extra34.md#after-04-in-d) Alice also wins with 89. This leaves nine possible first moves for Bob in D. In [C after changing the reply to 89](switchC.md) and D at most 1 and 3 histories out of 1,088 remain outside the respective blue strategies. **[Bob wins E](responses.md#the-last-branch-after-37)** with 37, meeting 16 by the unique winning reply 23 and 07 by 05. In C after 08 and 89 [blue 67 loses to red 18](c89.md). In the other order after 08 18 19 89, [all 31 replies lose](after89.md). One round earlier only 17 can still save Bob after 08 18. Against 79, [Alice wins uniquely with 39](win39.md), then uniquely with 67 if Bob takes 17. In D after 03 and 89 [all four blue moves at 6 lose](d89.md). The [commitment obstruction](responses.md#4-a-later-adaptive-deadline) holds through round twelve in B, thirteen in C and D, and fourteen in E.

```sh
sh check16.sh
sh check16.sh extra
python3 -B six_attack.py
python3 -B triangle.py
```

See the [deadline argument](delay16.md) and [commands for each opening](triangle.md#5-proof-format-and-reproduction) for the separate red counterstrategies. The first two commands generate their own certificates. The last uses 45 stored strategies and additional searches. Allow several minutes. No result at order sixteen is required to verify order fifteen. The [partial submission for order sixteen](SUBMISSION12.md) was [reviewed as partial](https://erdosproblemaday.com/submission/62n9us).

The [follow-up on the three openings](SUBMISSION13.md) was received as a partial result under **6d928h** and is awaiting review.

The [new results on the five positions and the exterior strategies](SUBMISSION14.md) were received as a partial result under **rzs7rf** and are awaiting review.

The [spoke classification after 34/56 and 05](spokes8.md) covers all 40,320 orders of the remaining eight edges at vertex 6. Alice can force a win if Bob never leaves that star before it is exhausted. Run `python3 -B spokes8.py`.

### Part (iii) at order 15

**Bob wins against every legal play by Alice.** The [proof](fifteen.md) gives Bob a win in the marked game on eleven vertices. It covers the full split star and all 23 types of interruption. The [opening check](transfer.md) connects 8,295 transitions to that one root. The [standalone reader](replay15.cpp) verifies 24,405,021 open replies.

```sh
sh check15.sh
sh check15.sh alternate
sh check15.sh direct
```

The first command suffices. The second uses a separately written [reader](audit15.cpp) that tracks singles explicitly. The third bypasses the Hall shortcut. See [the reproduction notes](fifteen.md#4-checking-the-finite-proof) for rebuilding and corruption tests. For the earlier orders, `python3 -B transfer.py all` runs the opening checks and certificate readers through 14.

The [submission of the proof for order fifteen](SUBMISSION11.md) was [verified by the site](https://erdosproblemaday.com/submission/u5z89m).

### Earlier approaches at order 15

Bob has an [adaptive strategy](strategy15.md) that can lose only 9–8 with a single vertex of red degree nine. In the marked eleven-vertex game it wins after a [complete split star](split.md) and in 18 of 23 types of earlier interruption. Alice can force that 9–8 loss in each of the five others against the specified strategy. In two of them she wins against any subsequent play once the indicated pairs are reserved.

A [separate classification](early15.md) covers 665 ways to leave the star early while splitting the prescribed pairs. Alice wins 635 and Bob wins 30. The earliest winning departure in this family is round four. See also the [general obstruction to repeated openings](repeated.md) and [the delay of threshold four](delay15.md).

```sh
sh check_stars.sh
sh check_stars.sh audit
```

The [submission on adaptive targets](SUBMISSION10.md) was [reviewed as partial](https://erdosproblemaday.com/submission/32hx9v).

### Part (iii) at order 14

**Bob wins against every legal play by Alice.** The [proof](joint.md) reduces the game to ten vertices with a bonus of two at one vertex. Bob chooses two vertices during play and meets a joint degree target there. A [general reduction](deficiency.md) handles the remaining blue degree demands. The two checkers below read the same strategy certificate. The second explicitly searches for continuations where the first uses the deficiency-one lemma. Use GCC or Clang in C++17 mode with gzip.

```sh
sh check_joint.sh
sh check_joint.sh audit
```

The [order-fourteen submission](SUBMISSION8.md) was [reviewed as partial](https://erdosproblemaday.com/submission/457kf8). The joint target criterion and demand reduction work in all orders. We do not know how to achieve the criterion in general. In the [eleven-vertex marked game for order fifteen](limits15.md), Alice has a strategy against which Bob can win only with exact score extremes four and minus four. The same note gives an obstruction to using the ten-vertex guarantee alone with any odd exterior. The [supplement](SUBMISSION9.md) was [reviewed as partial](https://erdosproblemaday.com/submission/va9by5).

### Earlier approaches at order 14

An earlier [certified strategy](cap.md) ensures that any loss by Bob has maximum degrees 8 and 7, and must have one of three red degree distributions. It uses a ten-vertex game with a two-unit bonus at one vertex. The certificate below checks a score bound. The [partial follow-up](SUBMISSION6.md) was [reviewed as partial](https://erdosproblemaday.com/submission/hdh8ca).

```sh
sh check_cap.sh
python3 -B cap_examples.py
```

**All three profiles occur against the specified implementation.** [The profile strategies](profiles.md) give Alice her choice and determine how long Bob can follow the old pairs on one branch. A [new pairing](repair.md) wins that branch for Bob from round ten, the earliest possible switch to a pairing that also maintains the cap. A [different branch](turn.md) shows that the last certified reply can already be too late to change strategy. We classify all twenty options at that decision.

From the start of the ten-vertex game, [two certificates](threshold.md) force either a breach or three high scores and rule out committing to a threshold and a weighted average through round nine. A [third certificate](hall.md) rules out a pairing with a prescribed negative target and the stated bounds through round twelve. These are restrictions on particular approaches to finding a strategy. The [submission on the three profiles](SUBMISSION7.md) was [reviewed as partial](https://erdosproblemaday.com/submission/5gn5he).

```sh
python3 -B repair.py
sh check_switch.sh
sh check_turn.sh
sh check_threshold.sh
sh check_hall.sh
```

[An exterior game lemma](exterior.md) characterizes when adaptive exterior responses can meet fixed coordinate bounds. It also rules out a direct induction on the marked game with an untouched core. [An early commitment obstruction](rows.md) lets Alice defeat strategies that choose the core too early under the stated crossing guarantees. Both results have mathematical proofs. Run `python3 -B exterior_examples.py` for illustrative finite checks.

### Checking the one-edge-each results

For the [adaptive degree strategy](adaptive.md), run the following command with a 64-bit C++17 compiler and gzip. The largest certificate takes several minutes and requires several GiB of RAM. The checker reads the supplied blue replies and branches over all of Alice's moves.

```sh
sh check_degree.sh
```

The density and fixed pairing results have mathematical proofs. The following programs check bounds and finite examples using Python 3.10+ and the standard library.

```sh
python3 -B degree.py
python3 -B degreepair.py
python3 -B pairing.py
```

See the [research log](RESEARCH.md) for the limits of these approaches. The [partial submission for (i) and (iii)](SUBMISSION4.md) was [reviewed as partial](https://erdosproblemaday.com/submission/ue68sd). The [adaptive degree submission](SUBMISSION5.md) was [reviewed as partial](https://erdosproblemaday.com/submission/q8p99j).

## Part (ii) · Bob wins the one-against-two clique game

**Theorem.** For every integer $n>3$, Bob can force his largest blue clique to be strictly larger than Alice's largest red clique.

The board is the edge set of $K_n$. Alice starts by coloring one free edge red. Bob then colors two free edges blue. They repeat until all edges are colored, taking only those available on a short final turn. A tie would be a loss for Bob.

This is the **second question** of [Erdős problem 778](https://www.erdosproblems.com/778), also recorded as [`erdos_778.parts.ii`](https://google-deepmind.github.io/formal-conjectures/src/FormalConjectures/ErdosProblems/%C2%AB778%C2%BB/). The two games with one edge per player are outside the claim.

## Proof by ranges

For each range Bob forces a blue clique of the indicated size and prevents a red clique of that size. The rows cover every order from four onwards. All interval endpoints are inclusive.

| Order $n$ | Blue clique size | Proof | Finite checks |
| --- | ---: | --- | --- |
| 4–7 | 3 | Direct argument below | [small.py](small.py) |
| 8–10 | 4 | [Original opening](proof.md), Sections 2–3 | [check.py](check.py) |
| 11–20 | 5 | [Original opening](proof.md), Sections 4–6 | [check.py](check.py) |
| 21–41 | 6 | [Six-clique opening](extension.md) | [six.py](six.py), [extra.py](extra.py) |
| 42–56 | 7 | [Seven-clique opening](seven.md) and [local lemma](centers.md) | [seven.py](seven.py), [verify.cpp](verify.cpp) |
| 57–71 | 9 | [Nested stars](stars.md) with [finite refinements](refine.md) | [refine.py](refine.py) |
| 72–86 | 10 | [Two centers](centers.md) with the defense of [nested stars](stars.md) | [centers.py](centers.py), [verify.cpp](verify.cpp) |
| 87–130 | 10 | [Finite refinements](refine.md) | [refine.py](refine.py) |
| 131–135 | 11 | [Finite refinements](refine.md) and [nested stars](stars.md) | [refine.py](refine.py), [stars.py](stars.py) |
| 136 onwards | At least 11 | [Nested stars](stars.md), including the infinite range in Section 6 | [stars.py](stars.py) checks the arithmetic |

For 4–7 the [direct check](small.py) reproduces a known stronger win. All first red edges are equivalent. After each red move reject a red triangle. At a full board also require a blue triangle. Otherwise try Bob's legal pairs, taking all remaining edges if fewer than two are free. Every red triangle with just one edge missing and no blue edge forces Bob to take that edge immediately. Among choices covering those threats, accept one if every possible next red move wins recursively for Bob, or if Bob fills the board with a blue triangle present. Move order affects only speed. Each recursion decreases the number of free edges, and the cache compares both colors exactly. All four initial states pass.

For 8–56 Bob builds his clique first. The remaining risk is measured by a sum over sets containing no blue edge, whose weights triple for every internal red edge. Two successive choices of greatest load pay for the increase on Alice's next move. For larger orders Bob alternates attack and defense according to whether Alice plays inside a shrinking set of vertices. Retirement of vertices limits how many of her red edges can escape the potential calculation.

The new seven-clique proof uses a further property of the small games. The local attack is faster when Alice plays elsewhere. This rules out a red seven-clique among the nonanchors before Bob switches to defense. The two-center proof uses the same local strategies to finish the attack on a smaller board. It also gives another win on 47–56.

## Reproduce the checks for part (ii)

Use Python 3.10 or later and a C++17 compiler (Clang or GCC). No third-party libraries are required. From the repository directory run

```sh
python3 -B verify_all.py
```

[The driver](verify_all.py) compiles the checker in a temporary directory, verifies the three [strategy certificates](certificates) and runs the eight Python checks. These deterministic computations use exact integer or rational arithmetic. The arguments in the notes justify the reductions and the infinite range. The checker reads Bob's choices, reconstructs the targets and checks every necessary reply using full state equality. See [the certificate format](centers.md) for individual commands and counts.

For an independent check of the local games, run `python3 -B replay.py`. This [Python checker](replay.py) visits every edge in the surviving union and a pass. The [research log](RESEARCH.md) also explains how to regenerate the certificates with the optional [heuristic search](search.cpp).

[boundaries.py](boundaries.py) illustrates where the earlier sufficient conditions failed. It plays no role in the proof.

## Prior results and review history for part (ii)

The [July report](https://erdosproblemaday.com/report/778) covered 4–7. The [October report](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed) gave certificates for 8 and 9 and discussed [Didin and Pimenov](https://zenodo.org/records/21813052), who proved a win for sufficiently large orders. The proof here includes its own large-order argument. See the [research log](RESEARCH.md) for further references, unsuccessful approaches and checks.

The [first submission](SUBMISSION.md) covered 8–20. The [second submission](SUBMISSION2.md) added 21–41, 57–71 and every order from 87 onwards. The present notes fill the remaining 30 orders, 42–56 and 72–86. The [combined submission](SUBMISSION3.md) was [reviewed as partial](https://erdosproblemaday.com/submission/wnfcdu).

## Disclosure

OpenAI Codex (GPT-6) and its research agents devised the arguments, searched for prior work and wrote the notes and programs. Separate GPT-6 agents reviewed the strategies and bounds and independently recomputed key steps. No human mathematical review, formal verification or priority determination is claimed.
