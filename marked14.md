# Bob wins the marked fourteen and the one-edge sixteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed maximum-degree comparison for [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice starts on the remaining edges. All preplayed edges include their
signed contributions. Bob wins all five of these games.

* P14 has a bonus of two at one vertex. Bob can prescribe a fresh blue
  spoke against a first red spoke at that vertex.
* Z14 has two unavailable edges with a common endpoint. Only their two
  leaves have nonzero scores, both one.
* Q16 has one preplayed red edge.
* M18 has a bonus of two and one preplayed blue edge anywhere.
* N16 is [the pending game](q13.md#3-m15) inside M18, on sixteen
  vertices with scores one and minus one and one pending link at
  each to a common withdrawn part. That part must receive a
  nonpositive sum from the two links.

These statements are unconditional. They do not settle order twenty.

## Closing the marked game

Follow [the one-round rule for fourteen](upto21.md#one-round).
It gives Q12, H01 or the mixed triangle with Bob next. The
[two-leaf game](upto21.md#one-round) gives Q12 or the same triangle.
The reply in the triangle reduces to the following cases on twelve.

* Z reduces to the [marked ten](joint.md).
* Both [the star S and the path P](other12.md) hold. The remaining
  interruption of the path is [the second center interruption](y2.md),
  settled by [two adaptive finishes](tenY2.md).
* All four transferred games H hold. Indeed use [the alternative
  reduction](upto21.md#an-alternative-on-twelve) on the 2,145
  unordered pairs of red edges. The transfer lemma there leaves
  100 pairs. Of these 45 give [R](twins12.md), now proved using
  [game L](twelveL.md). The other 55 lead to the two high-center
  families.
  They use V, which is a continuation of R, and the second
  and [third center interruptions](sevenY.md), all now proved.
  The only use there of W in getting the path P may be replaced
  by its direct proof.

Together with [Q12](even14.md) this proves P14 and Z14. No
assumption about W, D or X is needed.

## Larger games

Use [the five cases for Q](oneround.md#q15) with one more vertex.
Two incident red edges immediately give P14 by joining the leaves.
Against disjoint 01 and 23 take 02. For the next red edges of
types 03, 13, 14, 04, 45 the tasks after the indicated replies
and withdrawals are P14, P14, P14 after its prescribed spoke
reply, Z14 and Q12. This proves Q16.

For M18 use [the M strategy](q13.md#3-m15) with three extra
vertices, now with the ordinary [sixteen](win16.md), Q16,
[Q14](even14.md) and P14. Every additional vertex in the
withdrawals has both crossings available so they split with
zero contribution. In N16 opening a link gives either the
ordinary sixteen or the transfer of two points. A first clique
edge different from the edge between the two special vertices
permits that edge in blue and withdrawal to P14 or Q14, even
with the links still pending. On the edge between them use
Q16 if the links are still free and P14 if the points have
already been transferred, exactly as in the cited proof.

## Checks

Run `python3 -B oneround.py 14` with assertions enabled, or use
`sh checkgroups.sh` for the combined checks including both
[ten-vertex finishes](tenY2.md) and [the other cases](other12.md).
The [transition script](oneround.py) gives 1,079, 143 and 13
paths to Q12, H01 and the mixed triangle from P14 and 88 paths
to Q12 and one to the mixed triangle from Z14. After the disjoint
red edges in Q16 it checks 2, 1, 24, 24 and 66 choices in the
order above. It checks all 152 first reds in each M18 case and
all 120 first clique edges in N16. The earlier finite lemmas have
their own reproduction instructions at the linked proofs.
