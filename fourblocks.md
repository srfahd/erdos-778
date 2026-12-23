# Declaring groups of four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778), with a red edge contributing one at each endpoint and a blue edge contributing minus one. Alice plays first in red. Let $n=4r+s$ with $r\ge3$ and $0\le s\le3$. Suppose that before play Bob declares $r$ disjoint groups of four and guarantees nonpositive final score sum on every group against every red strategy. There is no requirement on the remaining $s$ vertices, called extras.

**Theorem.** Under this restriction Alice can force
```math
    \max d+\min d\ge2.
```
In particular Bob cannot win using a fixed partition with this guarantee. A partition chosen at completion is outside the result.

At any Alice turn no group can have positive score sum. In fact, a positive sum on one group could be preserved by always taking a free edge with as many endpoints as possible in that group. Each blue reply would cost at most the preceding red gain. A possible final red edge can only help.

First Alice plays only on the $4r$ grouped vertices. Bob must reply to each move by touching exactly the same groups with the same multiplicities. Indeed, starting from all group sums zero, a different reply would leave one of the groups just touched with positive sum. This proves the rule inductively and leaves all the extras untouched. Thus Alice can finish the sixteen edges between any two groups as one block. Similarly she controls the order of the internal blocks.

## Crossing two groups

During this stage Alice plays only complete blocks between two groups of four. Measure scores in units of two, since each completed block changes every score by an even number. Write the four scores in increasing order as $d,c,b,a$. Their sum is zero. Call $a$ the height. Maintain the conditions
```math
       a+d\ge0,\qquad a+c\ge1\quad\text{if } a>0.
```
At height zero all scores are zero. Say a group is good if $a+d\ge1$ or $a+c\ge2$.

**Crossing lemma.** Alice can maintain the conditions in both groups. Neither height decreases. The sum of their heights increases by at least one, or at least two when both groups started at zero. If the greater of their two heights rises to at least two, some group at the new greater height is good. This last guarantee holds also if the greater height stays unchanged at a value at least two and some group at that height was already good.

We prove the lemma by a finite reduction. In each group put $x=\min(a,2)$. The following list is sufficient, giving the scores for the reduced calculation.

| $x$ | Profiles |
| ---: | :--- |
| 0 | $(0,0,0,0)$ |
| 1 | $(-1,0,0,1)$ |
| 2 | $(-2,-1,1,2),\ (-2,0,0,2),\ (-1,-1,0,2)$ |

For $a\le1$ the profiles are exact by the conditions and sum zero. At $a\ge2$ a group that is not good has profile $(-a,1-a,a-1,a)$ and uses the first entry of the last row. For a good group with $a+d=0$, use the second entry. The three numbers $a+d,a+c,a+b$ are at least $0,2,2$ respectively. For any other good group use the third entry. The same numbers are at least $1,1,2$, since they are increasing in the weak sense and sum to $2a\ge4$. Thus in either good case each of these three margins is bounded below by the corresponding reduced one. Retain the identity of the last vertex in each list.

Here are the exact terminal tests for the reduced calculation. Apply the crossing moves to the two reduced profiles, adding the number of red edges at each vertex less two. In each group define a provisional height $A$ as the new maximum if the group was not good, or the new score of its original last vertex if it was good. With $d',c'$ the two smallest new scores, require a nonnegative gain $t=A-x$ and
```math
        A+d'\ge0,\qquad A+c'\ge1\quad\text{if }A>0.
```
Call the result strong if $A+d'\ge1$ or $A+c'\ge2$.

Order the groups by decreasing original height, using either order for a tie. Write $x,y$ for their reduced heights, $t,u$ for their gains and $g$ for the original height difference truncated at three. Require $t+u\ge1$, or $t+u\ge2$ when $x=0$. The provisional rise of the greater height is $v=\max(t,u-g)$. Neither gain can exceed two, so truncation does not affect the rise or which groups attain it. If $x+v\ge2$ and either $v>0$ or some group at the original greater height was good, require a strong result in at least one group attaining this rise.

**Verification.** Run the [finite check](fourblocks.cpp) with

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra fourblocks.cpp -o "$work/check"
"$work/check"
```

It prints `verified 54 10914847`. For each ordered pair of profiles with $x\ge y$, the check tests $g=x-y$ if $x<2$ and every $g$ from $x-y$ to three otherwise. It asks for some red choice, then success against every blue choice, alternating until all sixteen edges are colored. Two bit masks retain both colors. The cache uses a distinct ternary digit per edge and is cleared between cases. The counts give the number of tests and total number of distinct nonterminal positions evaluated across the tests.

**Lifting the check.** For an original group of height $a$, use $a+t$ as the provisional new height. When the original profile was exact the tests apply directly. For a reduced group that was not good, the two lower entries of $(-2,-1,1,2)$ can finish at most at one. Thus $A\ge2$ is attained by one of the two higher entries. Raising both of these by $a-2$ and lowering both lower entries by $a-2$ increases the maximum by exactly $a-2$. Every score plus the provisional height is at least its reduced counterpart. For an originally good group this last inequality holds by the margin bounds and by using the same last vertex for the gain. Here the actual maximum may exceed $a+t$. In that case the group is automatically good, since all its scores are at least $-(a+t)$ and the scores are integral. Thus the conditions and strong results persist. If the actual greater height exceeds the provisional one, every group at that new height is good. This proves the crossing lemma.

## Finishing

Begin with $\lfloor r/2\rfloor$ disjoint pairs of groups and play their crossing blocks. Then play all other crossing blocks. The sum of the heights is at least
```math
   \binom r2+\lfloor r/2\rfloor.
```
The greatest height $H$ is therefore at least $\lceil r/2\rceil\ge2$. As soon as the global maximum height reaches two, there is always a good group at that maximum. Indeed a strict increase supplies one by the lemma. If the maximum stays unchanged, an existing witness either remains outside the block or is preserved or replaced inside it.

Return to ordinary signed scores. In each group the two lowest scores are at least $-2H$ and $-2H+2$, respectively, and the third is at least $-2H+4$. For the third bound, otherwise the total would be at most $3(-2H+2)+2H<0$. Alice can therefore ensure every final score after internal play is at least $-2H+1$. Start the internal block on the two lowest vertices and take a second incidence at the lowest after Bob replies. The third red move can be arbitrary.

In a good group of height $H$, Alice can in addition raise the highest vertex to at least $2H+1$. Start on the highest and lowest vertices. If the lowest was at $-2H$, the second lowest is at least $-2H+4$. Alice needs one more incidence at each of the two vertices of her first edge. Their two remaining sets of two edges are disjoint. After Bob takes from one set, take its mate and then an edge of the other set. If Bob first misses both sets, take one edge in each on the next two turns.

If the lowest was above $-2H$, only the second lowest might still need one incidence besides the extra incidence required at the highest. Take the edge joining those two if possible. If Bob already took it, take the remaining edge at the highest and then an edge at the second lowest, which had two left after the first blue reply. This finishes the internal blocks with the desired strict comparison.

## The extras

So far the highest score is at least $2H+1$ and the lowest at least $-2H+1$. If there are extras, all and only edges incident to them remain free, and Alice plays next.

With one extra, start by joining it to the high vertex. The high score rises by one and every other grouped score falls by at most one. Bob must reply in the same four-edge block each time, since no other free edge meets the group just touched. Thus the extra finishes at zero.

With two extras $u,v$, first claim $uv$. To each blue $iu$ or $iv$ respond with its mate at $i$. This keeps all grouped scores unchanged, and the extras have sum two. If the minimum belongs to the extras their own sum gives the result. Otherwise the high vertex does.

With three extras, play each block of twelve edges from a group to the extras in turn. Again Bob must reply inside that block. Starting from zero group sums he must touch the same group to prevent a positive sum there, and no edges between grouped vertices are left. Thus each completed round restores all group sums.

Each block has four rows, one per grouped vertex, and three columns, one per extra. Start with a group containing the high vertex. Two small local checks give the following red strategies.

1. In the first block take at least two edges of the high row, at least one of each other row and at least one of every column.
2. In each later block take at least two edges of each of the two columns currently lowest in score and at least one in the other column. Simultaneously take at least one edge in each of any three specified rows.

In the second rule specify all rows except one whose score is nonnegative, available by the zero group sum. The omitted vertex can fall by at most three. Hence all grouped scores stay at least $-2H$ after their blocks, since $H\ge2$ and every protected row drops by at most one. The high score rises to at least $2H+2$.

The three extras have sum zero after each block and stay at least at minus two. Indeed each gets at least one red edge in the first block. In each subsequent block the two lowest do not decrease, and the greatest starts nonnegative and drops by at most two. The remaining triangle receives two red edges and one blue, so no extra loses points there. This again gives the strict comparison.

The [two local checks](fourthree.cpp) use the same alternating search and ternary keys as for the crossing lemma, with twelve moves. Rows 0 through 2 and all columns must get a red edge. In the first test row 3 must get at least two, in the second columns 0 and 1 must each get at least two. The following prints `verified 2 50275`.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra fourthree.cpp -o "$work/check"
"$work/check"
```
