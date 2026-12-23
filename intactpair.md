# The two rows of links survive intact

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the three unassigned moves lemma](nopending.md), with $r\ge7$. Assume its hypotheses, including the two strategy assumptions there, **without any condition on the maximum deficiency**.

**Lemma.** Exactly two vertices $A,B$ still have positive demand. The free graph contains every link from either to the other $m=r-2$ vertices. The original graph has just one unordered pair with this property.

There must be two demanded vertices since a single list would require $2r-6>r-1$ moves. By the cited lemma, of the $2r-3=2m+1$ remaining edges at most one misses $A,B$. Suppose a link is missing. Then precisely one is missing and both $AB$ and an edge $cd$ avoiding $A,B$ are free.

Write $a,b$ for the remaining demands at $A,B$, with $a+b=m-1$. Write $t_A,t_B$ for their current slacks, the free degrees minus twice these demands. They are nonnegative by the assignment and sum to three. Bob must open with $AB$, by the clearing argument of [the lemma](nopending.md#clearing-the-eligible-edges). Indeed any other move lets Alice take $AB$ to save a third move.

If both slacks were positive, after this blue opening assign $2a$ links at $A$ and $2b$ at $B$. Alice takes $cd$ and splits the pairs, leaving the last unassigned link blue. Both centers finish at minus two with no heavy outcome possible, contradicting strictness.

Otherwise label the centers so $t_A=0$ and $t_B=3$. Alice takes $Av$ at any common neighbor. This leaves $2a-2$ links at $A$ and $2b+2$ at $B$. She splits the remaining links at $A$ into pairs and answers any blue opening there by its mate until Bob plays elsewhere.

* If the first such blue move is at $B$, Alice takes $cd$. She splits all outstanding pairs at $A$ and $b$ fresh pairs at $B$, leaving one link blue. Again both centers finish at minus two and every demand is met.
* If Bob takes $cd$, Alice takes $Bv$. Every demand can still be met by pairing, since $2b+1$ links remain at $B$ for a demand of $b-1$. But the two red links at $v$ give it a final score at least two, as its demand was already met before the blue opening on $AB$. This also contradicts strictness.

These contradictions prove the link assertion. Originally there were $2m+4$ edges. If a second pair with all links kept $B$ and replaced $A$ by $C$, the original graph would also contain $AB$ and all $m-1$ edges from $C$ to the other vertices outside $A,B$. These are $m\ge5$ additional edges, impossible. A disjoint second pair would require $2(m-2)\ge6$ additional edges. This proves uniqueness.
