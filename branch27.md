# Answer 27 with 17 on eighteen vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Proposition.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on eighteen vertices Bob wins after

```text
01/02 13/14 03/23 15/45 46/16 27/17
```

with red before blue. This replaces the whole 27 branch of the [46 table](reply46two.md), including 277819 and 277849.

We use the [signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices). A pair can be withdrawn if its two scores will sum to at most zero. Treat each withdrawn pair as one coordinate recording this sum. A move has type given by its unordered pair of endpoint coordinates. Split free exterior moves of the same type in pairs, responding on the mate. Each split contributes zero at every coordinate. A concession counts the indicated edge as red. Mixed splits below work in either orientation.

Use the [marked ten](joint.md) and [marked twelve](win16.md), denoted by P10 and P12, and the [one-red-edge ten](sixteen.md) and [one-red-edge twelve](even14.md), denoted by Q10 and Q12. The ordinary ten follows by decreasing the bonus in P10. In all these games Alice has the next move.

## Four links

Withdraw 02 and 17, both of sum zero. Keep the four links 37, 47, 57, 67 to the coordinate 17. All other free exterior edges have even type counts, including the split of 07 with 12. This sets aside 24 splits. The remaining fourteen vertices have all edges free except 45 and 46. Their scores are one at 3, minus one at 4 and zero elsewhere. Write T for the ten vertices outside 0 through 7.

### A clique move

If Alice plays in the fourteen, take 35, except that on 35 itself take 36. Withdraw 35 and 46, interchanging 5 and 6 in the withdrawals if the red move was 35. Split the links according to their new types, two per withdrawn pair.

* For red 34, 35, 36 or 56 both sums are zero and the remaining exterior counts are even. This leaves the ordinary ten.
* For red ix with i in 3 through 6 and x in T, the pair containing i sums to zero and the other to minus one. Write j for the partner of i. Split jx with 56. This preserves the first sum and adds at most one to the other. The score at x is at most two, giving P10.
* For red xy in T both sums are minus one. Concede 56, giving Q10.

In the last two cases every remaining exterior type has even count. Indeed the only odd type between 35 and 46 is represented by 56, and a single red ix creates the one extra unmatched crossing jx.

### A link

On 37 take 57 and withdraw 46. On 57 take 37 and withdraw 46. On 67 take 37 and withdraw 45. In each case concede 56 and split the two remaining links together. The withdrawn sum is zero after the concession. The twelve survivors give P12 marked at the clique endpoint of Alice's link.

On **47 take 37**. All fourteen scores and the sum on 17 are now zero. The remaining links are 57 and 67.

* If the next move is one of 56, 57, 67, take a free link u7 and concede the third move of the three. Write v for the other vertex of 5 and 6. Withdraw 4u with sum zero. Its two vertices have identical free neighborhoods in the twelve. This leaves P12 marked at v.
* Otherwise take 56 and split 57 with 67. Each of 5 and 6 then has adjusted score at most zero before counting Alice's latest move. If it meets 4, withdraw 56. Otherwise withdraw 4 and a vertex of 5 and 6 missed by that move. The withdrawn pair has identical free neighborhoods in the twelve and nonpositive sum. Alice's latest move survives, giving Q12.

## Verification

Run `python3 -B branch27.py`. The [checker](branch27.py) counts all 93 first active red choices and all 91 continuations after 47/37, checks the free moves, tries both mixed-split orientations and tests the withdrawn sums and residual scores. Its 183 terminal rows consist of 4 ordinary tens, 40 P10, 45 Q10, 6 P12 and 88 Q12. These checks use the previously established games linked above.
