# One repeated leaf with no numerical bound in odd order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** For [Erdős 778(iii)](https://www.erdosproblems.com/778) in every odd order at least seven, Bob wins if the interruptions before his chosen star is exhausted form a matching with at most one two-edge path added on separate vertices. There is no bound on their number beyond this condition. The rest of the game is unrestricted.

Use the rules and notation of the [one-repeat argument](one_repeat.md).

The odd-order initialization uses the special positive pair $s,t$ with blue internal edge. Keep its extra blue payment convention. With any number of interruptions, the even pool may now be exhausted by an interruption on its last two leaves. Assign those two to each other, splitting their spokes if necessary. Call this a pool interruption. The other way to get a fixed interruption is the ordinary assigned-pair case, which consumes the repetition. There is at most one of each type, since the pool stays empty once exhausted. All choices in ambiguous blocks and all two-red orbit repairs with four distinct leaves are unchanged.

On the first fixed interruption $aa'$ use the usual $g=as$, with $p(g)=a't$ free. If it is on a previously assigned ordinary pair, no later red interruption can touch $a$ or $a'$. If it is a pool interruption, Alice can still use the repetition on one of them.

* If she takes $a't$, keep $as$ as its ordinary paid image. Pay $a's$ as the new exceptional blue edge, whose image $at$ stays free. Indeed $a,a'$ were unused before the pool interruption and neither has been used again in the meantime, since the new red $a't$ itself creates the sole repetition. The only other occupied edges at these vertices are $aa'$ and $as$. This restores exactly the one-exception situation, with the names of $a,a'$ exchanged. No further fixed interruption is possible.
* Any other reuse of $a$ or $a'$ is handled as an ordinary interruption. Its image cannot equal $g$ or $p(g)$. No two-red repair can involve the pair, since it would require red edges touching both endpoints in addition to $aa'$. Again no second fixed interruption can then occur.

Suppose instead that there is a second fixed interruption $bb'$. It must be of the other type, so the sole repetition has been spent on one of the assigned-pair endpoints. In particular there has been no capture or reuse of the pool-interruption pair. Respond with $f=a'b$. Both $f$ and $p(f)=ab'$ are free before this response. Indeed in either order of the two fixed interruptions the pool pair had no previous red neighbors outside itself, and no ordinary image or earlier repair joins the two pairs. Its only possible exceptional blue edge is $g$, which touches the special pair instead. Thereafter no future interruption touches any of $a,a',b,b'$. Add $f$ to the targets. The number of targets is still exactly one more than the interruption count. The timing proof is unchanged.

At completion, if there are fewer than two fixed interruptions, use the original comparison. Otherwise write $c$ for the current leaf scores. In $c+p(c)$ the entries on $a,a'$ are zero, those on $b,b'$ are one, those on $s,t$ are minus one, and all others are zero. Put $e=p(g)=a't$ and $d=p(f)=ab'$. Map free moves by $p$ **except that $e$ and $d$ are exchanged with each other**. This gives a bijection.

If Bob cannot win the leaf comparison as first player, Red can force a strictly positive maximum plus minimum as second player. She can also force it as first player **with the prescribed opening $e$**. Start with that particular spare and use the same strategy-stealing proof, which works with any spare. Link the two plays through the color-reversing bijection, relabeling the second final score vector by $p$.

The move $e$ is red in the first play. Its contribution to the linked sum is the incidence of $e$ minus that of $p(d)=f$, hence $+1$ at $t$ and $-1$ at $b$. The move $d$ gives, in either sign, the incidence of $d$ minus that of $p(e)=g$, hence $+1$ at $b'$ and $-1$ at $s$, or the reverse. All other moves cancel. Thus the two largest entries of the linked sum add to at most two. The two strict strategies would give two values of at least two by parity, a contradiction by the [comparison inequality](two_even.md).

Finally, even at this increased bound there are at most $\lfloor(m+1)/2\rfloor=m/2$ red interruptions because at most one leaf repeats and $m$ is even. At most $m+1$ leaf edges have been used. Thus at least two edges remain, and the [last exchange](starinterrupt.md) excludes all zero scores as needed to cover the center.

## Checks

Run `python3 -B odd_free.py` with assertions enabled in this directory. The [simulation](odd_free.py) enumerates 87,872 continuations at seven for one deterministic policy and samples 3,300 more at larger odd orders. It checks the targets and both signs of the correction on the second exchanged edge.
