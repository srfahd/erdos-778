# Keeping the last link in the 27 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Let P denote a clique with two added at a chosen vertex and Q a clique with one red edge already played. Alice moves next in each. Bob needs a nonpositive sum of maximum and minimum. A link from a vertex to an exterior pair adds a signed incidence at its vertex and in the sum of the pair. Every exterior pair must finish with nonpositive sum.

**Proposition.** Fix $m\ge 2$ and $n=m+8$. Assume Bob wins P and Q at order $m$ and Q at order $m+2$. Then he wins after

```text
01/02 13/14 03/23 15/45 46/16 27/17
```

on $n$ vertices. This covers the 27 branch also at **nineteen and twenty**. Use [P11](fifteen.md), [Q11](win17.md) and [Q13](q13.md) for nineteen, [P12](win16.md) and [Q12 and Q14](even14.md) for twenty. These are branch results only.

## One link

On $m+2$ vertices start with the whole clique free and a single link $bY$ to a pair of sum minus one. The scores are those of P marked at $a$ less one at $b$, allowing $a=b$. Bob wins using P and Q at order $m$.

* On a clique edge off $a$, concede the link. Take $aw$ with $w$ off the red edge and withdraw $aw$. The sum is zero, the crossings split and Q remains.
* On $at$ when $a\ne b$, take $au$ so that $b$ belongs to $t,u$. Withdraw $tu$. Its sum is minus one. Split its free internal edge $tu$ with $bY$. This adds at most one to each withdrawn sum. Both edges to $a$ are occupied. The remaining crossings split, giving P at $a$.
* On $at$ when $a=b$, take $tu$ with $u$ fresh. Withdraw $tu$, of sum minus one. Split $au$ with $aY$. This preserves the score two at $a$ and adds at most one to each withdrawn sum. The remaining crossings split, again giving P.
* On the link take any $aw$. This is the [marked game with one blue edge at the mark](q13.md#3-m15). For completeness, on $av$ take $at$ for a fresh $t$, withdraw $wt$ and concede $wt$ against its sum of minus two, giving Q. On $wv$ take $av$ and withdraw $wv$, leaving the ordinary clique. On $tv$ missing both $a,w$ take $at$, withdraw $aw$ and concede $wt$, giving Q. The ordinary game follows by decreasing the bonus in P.

## Two and four links

On $m+4$ vertices the only missing edges are $cu,cv$. Write $X$ for an exterior pair of sum zero. Unspecified scores are zero.

**Two links.** Suppose $uX,vX$ remain and all clique scores are zero. If the first edge is one of $uv,uX,vX$, take a free link, say $uX$, exchanging $u,v$ if necessary. Withdraw $cu$ and keep the third edge of the three. When it is $uv$, the sum on $cu$ is minus one and the link from $v$ goes to this pair. When it is $vX$, the sum on $cu$ is zero and that on $X$ is minus one. In either case all other crossings split. The one-link result applies at $a=b=v$.

On every other edge take $uv$ and split the links together. The two leaves now have adjusted score at most zero before counting Alice's edge. Withdraw $uv$ if the edge met $c$, otherwise withdraw $c$ with a leaf off the edge. In either case the pair sums to at most zero and has identical free neighborhoods outside it. The original edge survives, giving Q.

**Four links.** Now take a fourth vertex $a$ with scores $+1,-1$ at $a,c$ respectively and links $aX,cX,uX,vX$. On $cX$ answer $aX$ to get the two-link game. On $aX$ take $uX$ and on $uX$ take $aX$, interchanging $u,v$ when necessary. Withdraw $cv$ of sum minus one, split its two links together, and keep $uv$ as the last link. All other crossings split. The one-link result applies with $b=u$ and the mark at the vertex whose link was red.

On a clique opening take $au$, interchanging $u,v$ before the choice if Alice took $au$. Withdraw $au,cv$ and split each pair's two links together. Use both free crossings to a survivor as a split whenever possible. Write $T$ for the other $m$ vertices.

* If the opening misses $T$, both pair sums are zero and there are two free edges between the pairs. Split them, leaving the ordinary clique. Apply P with its bonus decreased to zero.
* If the opening joins $i$ to $t\in T$, let $j$ be the partner of $i$. The pair of $i$ sums to zero, the other to minus one. Split $jt$ with $uv$. This preserves the first sum and adds at most one to the other. The score at $t$ is at most two, giving P.
* If both endpoints belong to $T$, the sums are both minus one. Concede $uv$ to give Q.

In the last two rows the two other free edges between the pairs form a split.

## The opening

As in [the order-eighteen argument](branch27.md), remove 02 and 17, both of sum zero. Retain the four links 37, 47, 57, 67 to the pair 17. Split 07 with 12. Make all common-neighbor splits from each removed pair to each survivor. This gives $2m+4$ initial splits, with one additional split per removed pair for each extra vertex. The remaining scores and moves give the four-link game with $a,c,u,v=3,4,5,6$. This proves the proposition without prescribing any particular initial reply in P or Q.

Run `python3 -B lean27.py` for direct [checks](lean27.py) from order ten through twenty. In the order listed below, the terminal counts for the ordinary game, P, Q at order $m$, and Q at order $m+2$, are
```math
4+6m,\qquad 4m+6(m+1),\qquad \binom{m}{2}+6m(m+1),\qquad \binom{m+4}{2}-3.
```
The checks compare the outcomes to their targets. They do not assume or verify those targets on arbitrary orders.
