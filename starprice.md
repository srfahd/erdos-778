# A cost for repeated withdrawals from the marked game

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the marked game](adaptive.md#1-a-stronger-game) $P_N$, add two at $a$ and let Alice play red first. The ordinary signed comparison applies. Suppose Alice plays only at $a$ for $t$ rounds, Bob's replies arbitrary. Write $k$ for the number of replies off $a$ and $d$ for the current scores.

**Theorem.** If Bob can win from this position, then
```math
 k < \sqrt{2N\log N}+18.
```
Here $N\ge2$ and the logarithm is natural. This bound concerns arbitrary future play, even if no withdrawal is made.

Suppose further that $r$ disjoint pairs, possibly chosen at different times, are now guaranteed nonpositive final sums against every continuation. Write $U$ for the remaining vertices and $S=\sum_{i\in U}d_i$. Then $a\in U$ and
```math
 r\le k+S-2.
```
For the following sharper bound Bob need only guarantee **one** additional coordinate. Suppose he can also ensure that all future edges from $a$ to removed vertices contribute at most $c-d_a$ at $a$. Put $C=S+c-d_a$. Then
```math
 r\le k+\left\lfloor\frac{C-2}{2}\right\rfloor.
```
The last two inequalities do not require a winning strategy on the survivors.

## Why this obstructs an induction

In particular, suppose the residual games allow upper scores $u_i\ge d_i$ for the survivors, where $u_i$ includes the current score, any future exterior allowance and, for example, one unit for each free link at $i$ to a removed pair. Suppose $u_a\le M$ and $\sum_{i\in U}u_i\le H$. If the exterior allowances are guaranteed simultaneously with the pair bounds, the last inequality with $c=u_a$ gives
```math
 r\le M-2+\left\lfloor\frac{H-2}{2}\right\rfloor.
```
This uses no restriction on the free graph of the reduced game. It permits arbitrarily many occupied spokes and arbitrarily many marked vertices. Even dropping the exterior allowance at $a$ and the bound $M$, a winning strategy with $S\le H$ must have
```math
 r< H+16+\sqrt{2N\log N}.
```

Thus a chain of such reductions cannot keep $H=o(N)$ while retiring linearly many pairs during a forced star opening in $P_N$. For example, suppose a rule starting in $P_N$ always removes at least one pair within $L$ complete rounds on the surviving vertices, then repeats the rule above a fixed base order. Require that every remaining free spoke to a survivor is an available move, that choosing one plays a whole round, and that all earlier pair guarantees persist. At the end of each reduction require only $S\le H=o(N)$. For fixed $L$ these requirements cannot give a winning strategy for all large $N$. Indeed Alice can play $\lfloor N/8\rfloor$ red spokes on the current survivors. After any completed reduction only $o(N)$ vertices have been removed, while at most $N/4$ spokes have been played. Thus neither the supply of spokes nor the order condition can fail. The number of completed reductions would grow linearly with $N$, a contradiction.

The same applies if $o(N)$ further spokes are unavailable for the rule during this opening. It does not exclude taking arbitrarily many rounds before a reduction, using a large positive total on the survivors, or dropping earlier pair guarantees. The [occupied-edge obstruction](star.md) instead controls the number of reds left in the core.

## Counting removed pairs

Alice, moving next, can always preserve the current signed sum on any chosen pair of vertices by repeatedly taking a free edge of greatest weight, where weight counts ends in the pair. Each following blue move costs at most the preceding red gain. Moreover a pair with a free internal edge must have current sum at most minus one for a pair guarantee. Alice can play that edge first, gaining two, and Bob can recover at most one before she continues greedily. The current score at $a$ is $2+k$ and every other score is at least $-1-k$, so $a$ is not in a removed pair.

Write $D=S-2$ for the negative of the sum of removed scores. Each pair with free internal edge accounts for at least one unit of $D$. Every other pair uses a distinct blue reply off $a$. This proves $r\le k+D$.

For the refinement let $j$ pairs have their internal edges occupied. Among the remaining $r-j$ pairs, let $q$ have sum minus one. The others have sum at most minus two. Of these $q$ pairs at most $2(k-j)$ can touch any blue reply off $a$. Each of the others has precisely one blue spoke, one free spoke and no other played incidence. Let $p$ count these latter pairs. Each is a one-vertex tree in [the charging argument](star.md#charging-the-components). The same argument gives $p\le c-d_a$. Indeed the slack there is the allowance for **future** exterior edges at $a$, exactly $c-d_a$ here. Hence
```math
 2(r-j)\le D+q\le D+2(k-j)+c-d_a,
```
which proves the sharper bound.

Both pair counts are sharp as statements about exterior play alone. Choose any nonnegative $k,D$ and take $t\ge\max(2k,k+D)$ and $N\ge1+2t-k+D$. Answer the first $t-k$ red spokes with fresh spokes. On each later round join two unused red leaves in blue and set them aside together. When making the $i$-th such choice there have been $t-k+i\ge2i$ red leaves. These $k$ pairs have sum zero and all crossings outside $a$ are free.

* To attain the first count, also set aside $D$ blue leaves each with a fresh leaf. In each such pair split its internal edge with its only free spoke. This costs at most one against a sum of minus one.
* To attain the sharper count with $c=d_a$, take $D$ even and instead group $D$ blue leaves in pairs. Concede each internal edge against minus two. This gives $S=2+D$ and the stated bound with equality.

In either construction split both crossings to each other survivor, and put the four edges between two removed pairs into two splits. [Interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) gives all claimed exterior guarantees.

## Too many blue moves off the center

Set $L=\sqrt{2N\log N}$ and suppose $k\ge L+18$. In particular $N\ge19$ since $t\le N-1$. Write $l_v$ for the number of the $k$ blue moves incident to leaf $v$, so $\sum l_v=2k$. Choose a leaf $b$ with largest $l_b$. For every other leaf $v$,
```math
 2l_v\le l_b+l_v\le k+1,
```
since at most one of the $k$ edges is counted twice.

First protect $a$ and $b$. If $ab$ is still free, take it at once. Pair remaining spokes at $a$ arbitrarily and do the same at $b$, leaving at most one edge at each. Pair two leftovers with one another. If there is a single leftover and $ab$ had already been played in the opening, Alice uses her first turn to take the leftover. If she has just played $ab$ she can concede that leftover. Securing a red move in each pair thus keeps the final sum at $a,b$ positive. It was at least one, and any concession here follows a gain of two. Vertex $a$ itself finishes at least at $k+1$.

Call another leaf exceptional if $l_v>k/4$, and let $h$ count these exceptional leaves, excluding $b$. We have $h\le6$ since if any are exceptional then $b$ meets the same inequality. For each exceptional leaf pair its remaining free edges to the ordinary leaves, leaving at most one unpaired. Charge all edges within the exceptional set to blue for lower bounds. Each exceptional $v$ therefore finishes at least at
```math
 -1-l_v-2-h.
```
The first two terms cover the opening, the next covers both links to $a,b$, and the last covers the other exceptional leaves and the possible unpaired edge. Adding $k+1$ gives at least $(k-5)/2-h>0$.

On the ordinary leaves play greedily as below. The priorities are compatible. After any prescribed first move, answer a blue opening of an untouched pair by its mate. At every other red turn take a greedy edge among ordinary leaves when possible and any free edge otherwise. If the opening rules require no first move, start with a greedy edge when possible. This guarantees a red edge in each pair. The play among ordinary leaves has at most one initial blue edge, which we charge separately, and thereafter no two successive blue edges. Indeed a blue choice there cannot require a red reply in a reserved pair.

## Greedy play among ordinary leaves

For an ordinary leaf $v$ the total losses already charged are at most $1+l_v$ from the opening, $2+h$ from the protected and exceptional vertices, and one from a possible initial blue edge among the ordinary leaves. We show that Alice can keep the remaining blue-minus-red gain at $v$ strictly below
```math
 B_v=k-3-h-l_v.
```
Adding $k+1$ to the resulting final score then gives a positive sum.

Use the [exponential potential](sparsemirror.md#an-exterior-estimate) with a different parameter $\lambda_v=B_v/N$ at each leaf. For current blue-minus-red gain $z_v$ in this last game and $f_v$ free incidences there put
```math
 W_v=\exp(\lambda_v(z_v-B_v))(\cosh\lambda_v)^{f_v}.
```
Initially $W_v\le\exp(-B_v^2/(2N))$, by $f_v\le N$ and $\log\cosh x\le x^2/2$. Alice takes an edge maximizing the sum of $W_v\tanh\lambda_v$ at its ends. Her move decreases the total weight by that sum. Since no weight increased, the next blue edge can add at most that much. A total initially below one gives $z_v<B_v$ at the end.

To bound the initial total write $K=k-3-h\ge k-9$. On $0\le x\le k/4$ the function $f(x)=\exp(-(K-x)^2/(2N))$ is convex, since
```math
 K-k/4\ge 3L/4+9/2 > \sqrt N.
```
Use its chord and $\sum l_v\le2k$ to bound the total by
```math
 \begin{aligned}
 N f(0)+8 f(k/4)
 &\le e^{-9L/N}+8N^{-9/16} e^{-27L/(8N)}\\
 &\le e^{-3L/N}(1+8N^{-9/16}) < 1.
 \end{aligned}
```
For the last inequality, $8N^{-1/16}<3\sqrt{2\log N}$ at $N=19$ and thereafter by monotonicity. This proves the claimed bound simultaneously at every ordinary leaf.

Vertex $a$ now has positive sum with every other vertex. If it is a minimum it is itself positive, and otherwise compare it with a minimum. This proves Alice's strict win, establishing the theorem.

## The one-edge game

The same argument gives a dichotomy for [the game Q](starq.md), with one red spoke at $a$ already in place and no bonus. Assume Bob wins after $t$ further rounds of red spokes and arbitrary blue replies, including $k$ replies off $a$. Then
```math
 k<\sqrt{2N\log N}+20
```
unless there is a blue spoke $ab$ and every blue edge off $a$ also meets $b$.

Indeed $d_a=1+k$ and every other score is at least $-1-k$, with equality requiring precisely the indicated exception. If all the sums with $a$ are positive, repeat the attack above for $k\ge L+20$. The protected final score at $a$ is now at least $k$. The sum with each exceptional leaf is at least $(k-7)/2-h>0$. Use $K=k-4-h$ and $B_v=K-l_v$ on the ordinary leaves. We still have $K\ge L+9$ and $K-k/4\ge 3L/4+9/2$, so the same potential gives a strict win for Alice.

Consequently any $r$ pairs guaranteed nonpositive sums still satisfy
```math
 r<S+18+\sqrt{2N\log N},
```
where $S$ again counts current scores outside those pairs. Without the exception the proof of $r\le k+S-2$ is unchanged. In the exceptional case the only possible partners of $a$ lie on blue spokes and meet every blue edge off $a$. Thus at most one removed pair can have an occupied internal edge, whether or not $a$ is removed. Every other pair still costs at least one unit of $S-2$. In contrast to the marked game, removing $a$ itself can stop the run of red spokes.
