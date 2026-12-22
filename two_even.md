# Two interruptions of the star in even order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) with red degree minus blue degree at each vertex. A spoke is an edge at the chosen center. Call a red move between two leaves an interruption if any spoke is free at that time. The [odd-order argument](two_odd.md) treats the other parity.

**Theorem.** For every even order $n$ at least eight, Bob can select an endpoint $x$ of the first red edge and win against all play in which at most two red edges avoid $x$ while a spoke at $x$ is still available. After the last spoke there is no restriction on Alice.

## A comparison up to one edge

Write $F$ for maximum plus minimum. For vectors $a,b$ of length at least two,
$F(a)+F(b)$ is at most the sum of the two largest entries of $a+b$.
Indeed choose distinct coordinates containing a maximum of $a$ and a maximum of $b$. If the two choices coincide, take the common coordinate and any second coordinate.

On a set of $m=n-1$ leaves suppose Bob is to move first. Let $H$ denote the occupied graph and $c$ the current signed scores on these leaves. Assume the completed scores will all be odd and $\sum_i c_i=1$. Either of the following certificates suffices.

* A permutation $f$ preserves $H$ and $c_i+c_{f(i)}$ belongs to $`\{0,2\}`$ for every $i$. The sum condition gives a single two.
* The graph $f(H)$ replaces a single edge $ab$ of $H$ by $ad$, preserving every other edge. For each $i$, $c_i+c_{f(i)}$ equals one if $f(i)$ belongs to $`\{b,d\}`$ and zero otherwise.

In the second case map free moves by $f$, except that the move mapped to $ab$ is redirected to $ad$. This gives a bijection of the free board. For any two complete plays in which the bijection reverses colors, the sum of their final vectors after relabeling one by $f$ is two on one vertex and zero everywhere else. Indeed the only discrepancy in the second case is plus or minus the difference of the unit vectors at $b$ and $d$. The same conclusion is immediate in the first case.

Suppose Bob cannot win as first player. Then Red moving second can force $F$ at least two. Red can also force this as first player by the [spare move argument](adaptive.md#1-a-stronger-game), as $F$ only increases on converting a blue edge to red. Play the Red-first strategy against the Red-second strategy on separate copies linked through the color-reversing bijection. Each strategy supplies the opposing moves on the other copy. Both final values would be at least two, contradicting the comparison inequality. Thus Bob can force $F$ at most zero. Since final scores are odd, a leaf reaches at most minus one and covers a center of score one.

## The first interruption

Answer red spokes by blue spokes until interrupted. The last spoke is red and Bob then starts on the leaves. There are $j$ positive and $j$ negative leaves before the first interruption, $j$ at least one, and an odd number of untouched spokes. A plus or minus denotes the color of a spoke, $o$ an undecided one. Bob may reserve one untouched spoke to finish positive. To implement this, answer a different spoke with a different nonreserved spoke. If Alice takes the reserved spoke while others remain, take one spoke of a planned pair and make its mate the new reserved positive. When the reserved spoke is the very last, the star is complete. Its intended sign may be counted in advance since the replies to interruptions are leaf edges.

On the first red leaf edge 01 play a disjoint blue leaf edge 23. Include a reserved positive among the signs once it is specified. Bob can obtain one of these six types on 0,1,2,3.

1. For a red edge `++` or `--` take the opposite signs, giving `++--` or `--++`. Reserve a positive off the four.
2. On `+-` take another mixed pair, giving `+-+-`, and reserve a positive off the four. The exception $j=1$ gives `+-oo`, with all remaining spokes outside the four undecided.
3. For `+o` or `-o` when at least three untouched spokes remain, take a leaf of the opposite decided sign and another fresh leaf. Reserve a positive off the four. This gives `+o-o` or `-o+o`. With only one untouched spoke, reserve it positive and use the fully signed cases, possible since then $j$ is at least three. If its endpoint is in 01, the physically reserved spoke is inside the four. The excess positive outside the four then belongs to a leaf whose spoke has already been colored.
4. For `oo` reserve one of these two as positive and take a negative and a third untouched leaf. This gives `+o-o`.

In the two types with undecided leaves on opposite edges, split their spokes with one another. Otherwise split undecided spokes outside the four in pairs. A reserved positive taken early is replaced as above. If Bob opens the special split within the four this way, the signs on the four become fully determined. Hence until the second interruption the state remains one of the first five types with the outside signs balanced except for one surplus positive. In type `+-oo`, if the next red move is a spoke of 2 or 3 take the other and reserve an outside positive. If it is a spoke outside the four, take the spoke of 2 and reserve the spoke of 3 positive. Either choice gives the third fully decided type. Thus the sixth type appears only with every leaf outside the four untouched.

If there is no further interruption, each red leaf edge is matched to its blue counterpart with opposite signs at corresponding ends. Pair all other leaves through opposite signs, fixing the one spare positive. This gives the first certificate. With no interruptions at all the same proof pairs all opposite signs.

## The second interruption

Let Alice's second red interruption be any available leaf edge. The finite check in [two_even.py](two_even.py) gives a blue leaf edge, a positive singleton if still needed, and a pairing of all remaining undecided spokes. A previously reserved positive is already counted as positive in the template. If its spoke is still free, keep that reservation even when the program reports no new singleton. All other unplayed spokes can be paired afresh since no prior split is partly played. It checks every orientation of these pairs, finding one of the two certificates each time. All future red moves until the star fills are spokes by hypothesis. All splits and the positive singleton are implemented as before, so the verified certificates apply at completion.

It suffices to check $m$=7 and 9 leaves. Before answering the second interruption, discard an outside pair of already determined opposite signs or a pair of untouched leaves, avoiding both ends of that interruption. When $m$ is at least eleven, at least five leaves outside the first four avoid both ends. Among those at most one could be untouched if there is no removable pair. All remaining signs would then be equal, but their imbalance is at most three since it was at most one before excluding two ends. This is impossible. Repeat until $m$ is nine. The discarded fresh pairs receive opposite signs by splitting their spokes. At the final comparison extend the permutation by transposing each discarded pair. No occupied leaf edge meets them and every new coordinate sum is zero. No leaves are physically removed from play.

The script tests all 209 second red choices across the signed templates of size seven and all 544 across size nine. It uses no earlier finite game certificate.

Run `python3 -B two_even.py` from the repository root with assertions enabled.
