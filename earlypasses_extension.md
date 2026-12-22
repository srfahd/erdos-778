# Three early spokes with unrestricted blue replies

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the test of [earlypasses.md](earlypasses.md), including the requirement of an ordinary favorable core coloring before any extra blue moves. **For every $m\ge5$ the least early budget that defeats this test is three.**

With at most two early moves use [early2.md](early2.md). For even $M$ its two replies are spokes. For odd $M$ the second reply can be any fresh core edge. After those two early rounds Alice starts on the remaining $M-2$ core edges, so Bob resumes the spokes. For every allowed core result the position then agrees with the one-spoke finish just after Alice opens the final spokes with her actual second early move. In either parity the guarantees at earlier stopping points still apply.

## The attack for $m\ge8$

Write $M=\binom m2$, $k=\lfloor m/2\rfloor$ and let $e=01$ be Bob's first core edge. Attack $x0$ and, if its mate is taken, $x1$. Stop if both rows were completed. Otherwise double the first missed row $u$ in red and stop after Bob's reply. Let $d$ be the number of extra blue core edges. For $d=0$ use [the immediate-reply proof](earlysharp.md). In the missed case its matching construction works here with up to two blue-only rows in either parity, since $k\ge4$.

Suppose $d>0$. There is one blue-only row $v$ for $d=1$, and none for $d=2$. Alice starts on the remaining $M-1-d$ core edges. Relative to the ordinary counts Bob has
```math
 \epsilon=\lfloor M/2\rfloor-\lfloor (M-d)/2\rfloor\in\{0,1\}
```
extra core edges. The prescribed blue set $P$ consists of $e$ and the $d$ extra edges played during the block.

Partition the leaves into $A,B$ of sizes $k,m-k$, with $u$ in $A$. For $d=2$ put the component of $u$ in the graph of $P$ in $A$ and all other nonisolated vertices in $B$. Each prescription uses at most four places, since $e$ meets $u$ and there are three edges. For $d=1$ put $v$ in $B$ and arrange that at most one edge of $P$ crosses. Indeed the graph has just two edges. If $u,v$ lie in different components place each component in one part. If they are adjacent, only their edge need cross. If their distance is two, place their common neighbor in $A$. Fill the parts with the unused vertices.

Start with all crossings red. Delete a matching of $\lceil k/2\rceil+\epsilon$ crossings avoiding $u$ and, if present, $v$. This is possible since $\lceil k/2\rceil+1\le k-1$. If a prescribed crossing $ij$ with $i\in A$ and $j\in B$ remains red, replace $ij,ab$ by $ia,jb$, preserving all degrees. Here $`a\in A\setminus\{i\}`$ and $`b\in B\setminus\{j\}`$ must avoid creating a prescribed red edge. There are at least two candidates on each side because at most one other edge is prescribed. Some $ab$ is still red since the missing crossings form a matching.

The red count is $\lfloor(M-d)/2\rfloor$. For $\epsilon=1$ restore any deleted matching edge outside $P$ in the comparison coloring. There is such an edge since at most one prescribed edge crossed, and the switch added only internal edges. This gives the ordinary degree counts of [the bipartite construction](corefirst.md#a-compatible-core) and preserves all prescribed blue edges. The actual coloring only decreases scores. In both colorings $u$ has score $t=1+(m\bmod2)$ and all scores lie between $-t$ and $t$. If present, $v$ has score $2-t$.

Alice answers the first blue spoke in each untouched row with its mate. On any free turn she may instead protect a row by starting it herself. Thus each untouched row has at least one red spoke at the end. Even with two blue spokes $v$ finishes at least $-t$. The doubled $u$ reaches $t+2$. The two centers together have score $2+2\epsilon$ because every extra blue edge in the core replaces a blue spoke by a red one. Each group has strictly positive maximum plus minimum, so Alice wins.

## Small orders

Run `python3 -B earlypasses_small.py`. For five leaves the checker lets Alice stop or play one more spoke, then tries every available reply including core edges. For six and seven it checks the strategy above. At each stopping point it enumerates ordinary favorable core colorings avoiding all prescribed blue edges and all choices of the required changes from red to blue. It accepts if one resulting coloring gives a strict Alice win by minimax on the remaining spokes. Leaves with both spokes free, or just one spoke free at a specified center, are interchangeable at the same score. For completed leaves only the extreme scores matter.
