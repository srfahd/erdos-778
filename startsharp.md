# Exact bound on the number of protected rows when Alice starts outside

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the hypotheses and notation of [the improved first-player core test](startone.md). Play the exterior board alone with Alice first and all final core scores provisionally zero. Require a nonpositive sum of maximum and minimum, and an upper bound of one on each of $d$ specified positive rows.

**Theorem.** Bob can force these two tests if and only if
```math
 d\le D=\max(b-2,b+T-3-j).
```
When he can, he can also ensure that at most one positive row is red twice. This is a result about the exterior tests alone.

Sufficiency follows from [the exterior policy](startone.md). In its third outcome, with all core scores provisionally zero, the columns have sum minus two and one of them scores at most minus one. This covers the other vertices whose scores are at most one. For necessity we need only consider $d=D+1$ when this many open positives exist. Forgetting protection on any additional rows can only weaken Bob's task. Call the other $f=a-d$ rows permitted.

## Three base cases

The following three cases all have $d=b-1$. They are specified by $(T,j)$.

* For $(0,0)$ Alice opens a negative row in column $q$.
* For $(1,0)$ and $(1,1)$ she opens a negative row in column $p$.

The scores at $p,q$ are now minus one and zero. Match the other $b-1$ negative rows to the protected positives. In the case with a special pair, match it with one permitted row. There is such a row since $f$ is odd in this case. For each match, split the two moves within each column.

There are now an even number of unpaired moves at $p$ and an odd number at $q$. Indeed for $(0,0)$ we have odd $f$ and one additional move at $p$, the mate of the first red. For $(1,0)$ and $(1,1)$ we have even $f-j$ and one additional move at $q$. Pair these moves within columns except for one singleton in column $q$.

Bob moves next. Alice splits all pairs and leaves Bob the singleton. If Bob takes the singleton while pairs remain, Alice opens a pair, answers new openings with their mates and renews her opening whenever Bob completes it. Thus the columns both finish at minus one. The first negative row cannot be blue twice. If another negative is blue twice, its protected mate is red twice and Bob fails. Otherwise no score falls below minus one. Either $v$ scores at least three, or the special pair is blue twice and its permitted mate scores three. This proves impossibility in all three cases.

For $j=0$ and $T>1$, we have $d=b+T-2$. First open $T-1$ protected positives at $p$. Each forces the immediate blue reply on its other edge, since otherwise Alice can complete it in red. This leaves $b-1$ protected positives and shift one, the second base case.

## The free special pair

The remaining cases have $j=1$ and either $T=0$ or $T\ge2$. For $T\ge2$, we have $d=b+T-3$. Start with $T-2$ forced splits of protected positives as above. Thus $b-1$ protected positives remain and the shift is two. For $T=0$ we already have $b-1$ protected positives. Write $T'$ for the present shift, either zero or two.

Alice takes $pv$. If Bob takes $qv$, the absolute shift is one. Relabel the columns if necessary and apply the $(1,0)$ case.

Otherwise Alice takes $qv$ too. This gives five at $v$. Ignore Bob's intervening move temporarily. The columns have scores $-T',T'$ and each has an odd number of positions still to account for. Indeed the parity condition $T'+a'+b+1$ even holds for the remaining positive count $a'$ just before the two special moves.

Count Bob's intervening move and his next move as two initial blues. Alice can ensure net contribution minus one in each column. If those blues are in different columns, regard both as singletons and pair within each column elsewhere. Alice can split all pairs even starting first among them. If both blues are in the same column, designate one as its singleton, designate a free position as the other column's singleton, and pair the rest within columns including the second blue. Alice takes its mate and splits all remaining pairs as in the base cases.

Thus the final column scores are $-T'-1,T'-1$. Neither is below minus three and no row can score below minus three. They cannot cover $v$. This is the last contradiction.
