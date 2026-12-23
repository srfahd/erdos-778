# Interruptions covered by two leaves, one specified

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), let the order $n$ be odd and at least seven. The first red edge is $xy$. Call the vertices other than $x$ leaves, edges at $x$ spokes, and red moves between leaves while any spoke remains free interruptions.

**Theorem.** Choose any second leaf $t\ne y$. Bob may take **$yt$** in blue. He can then win if all interruptions missing $y,t$ have a common endpoint. This endpoint need not be specified in advance. The number of interruptions is unrestricted and once the spokes are full Alice may play anywhere.

In particular, suppose every interruption meets a fixed set of two leaves. It suffices to tell Bob one of them before his first move. He chooses it as $t$, or chooses $t$ arbitrarily if the specified leaf is $y$. This does not require the other leaf to be specified. The two leaves may both occur arbitrarily often.

## Spokes and crossings

Use $+1$ for red and $-1$ for blue. Pair $y$ with $t$ and pair the remaining even set $U$ of leaves arbitrarily. Write $p$ for the involution of partners and $v'=p(v)$. If an interruption joins $y$ or $t$ to a leaf in $U$, answer immediately with its image under $p$. These edges form disjoint two-element orbits and no move below affects them.

Initially promise $xt$ positive. Split the two spokes of each pair in $U$. When Alice takes a promised spoke and there is a split left, open one of the intact splits in blue, promising its mate positive in turn. Thus a single positive promise always remains until Alice takes the last spoke. The final score at $x$ is two. The two positive spokes to $y,t$ are canceled by the initial blue $yt$. Each pair of $U$ has opposite spoke signs.

## Interruptions inside U

All such moves form a star, with hub $v$ determined as soon as two have occurred. Bob always answers in $U$. Apart from the explicit exceptions, take the image of the red edge. When a fixed edge is mentioned it means a pair $aa'$.

**Preventing a fixed red edge.** Until a fixed edge has been played, watch for the first time Alice takes the second of $vw,vw'$ for some pair $w,w'$ outside $v,v'$. Write the second as $vw$. Instead of taking $v'w'$, play $vv'$ blue and leave $vw$ unmatched. The edge $v'w'$ is free, since its image $vw$ was previously free and no prior red move missed $v$. It remains free since Alice in $U$ must continue at $v$. There are no further exceptions.

**A fixed red edge after another interruption.** If $vv'$ itself becomes red after at least one interruption in $U$ and before prevention, $v$ is now known. At most one vertex in each other pair has been joined to $v$ in red. Choose any such pair and a member $w$ with $vw$ free, and take $vw$ in blue. Indeed a blue $vw$ would have required an earlier red $v'w'$, impossible in the star. The image $v'w'$ is free and stays free. No further exception is needed.

**A fixed red edge as the first move in U.** Suppose this is $aa'$. Take $aw$ in blue with $w$ in any other pair. These choices exist since $|U|\ge4$. If the hub proves to be $a$, the image $a'w'$ stays free. If it is $a'$, watch for the first contact with $w,w'$ from $a'$.

* On red $a'w'$ keep $aw$ as its paid image and take $a'w$ blue. The unmatched blue link is now $a'w$.
* On red $a'w$ take $a'w'$ blue. The two edges $aw,a'w'$ form an entire blue orbit. The unmatched edge is now the red $a'w$.

The required links are free until such a contact since every other move in $U$ was red at $a'$ missing this pair, or its image. In both cases the image $aw'$ of the unmatched edge stays free, because $a'$ is the hub. Thereafter use ordinary images.

These rules cover every legal sequence. Only one fixed edge can be involved since any red fixed edge must meet the hub. In each exceptional state there is one unmatched link with its image free. No ordinary move can require an earlier paid edge by injectivity, and the only possible capture of the unmatched link's free image is explicitly handled.

## Terminal comparison

After the last spoke Bob starts on the remaining leaves. Write $c$ for the signed leaf scores. Apart from the exceptional cases, the occupied edges between leaves are invariant under $p$ and $c+p(c)$ vanishes. A fixed red edge and one unmatched blue link to another pair give one on both members of the fixed pair and minus one on both members of the other pair in this sum. In the case with a complete blue orbit and unmatched red link the sum is identical. In the preventive case the signs of both pairs are reversed.

Use the [single-redirection argument](one_repeat.md#comparison). The only discrepancy in the free graph is the free image of the unmatched link, which is redirected to itself in the bijection. In the sum of the two oppositely colored plays each of the two affected pairs receives $+1,-1$ in some order. Thus the two largest entries sum to at most two. The [comparison inequality](two_even.md) excludes two strict red wins since each would contribute at least two by even parity. By strategy stealing, a strict second-player win for Alice would supply both. Bob can therefore force a nonpositive maximum plus minimum on the leaves.

At least two free leaf moves remain. In $U$ every partner pair outside the hub is still free, so this holds for $|U|\ge6$. For $|U|=4$ the six edges within $U$ have lost an even number of moves and at least one partner pair survives, again leaving at least two. The [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) therefore excludes an all-zero ending. Some leaf has score at most minus two, covering the score at $x$.

## Checks

Run `python3 coverodd.py` to enumerate the star plays inside $U$. For $|U|=4,6,8,10,12$ the program visits $29,256,1645,9386,50443$ states respectively, including the empty prefix and both possible changes of correction. It verifies legality, the surviving moves and the bound for both signs of the redirected edge at every state. The proof above applies to every even $|U|\ge4$ independently of this check.
