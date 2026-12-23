# Starting inside the unfinished core

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after the last ordinary spoke](criticalrows.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778). The exterior scores at $v,p,q$ are $3,-1-T,-1+T$ with $T\ge0$. There are $b\ge4$ open negative rows, $a=b+3-c$ open positive rows and $c$ completed positive rows. The pair $pv,qv$ is still free if $j=1$ and already split if $j=0$. Each open row has just its edges to $p,q$ left. Bob moves next, and the core has a positive even number of free edges.

**Proposition.** Choose up to $b+T-3-j$ open positive rows to protect. Let $P$ consist of the other open positive rows. Suppose Bob **playing first on the remaining core** can ensure a strict win, with the following extra guarantee on heavy outcomes $z$.
```math
 F(z+2\mathbf1_I)\le-2\qquad (I\subseteq P,\ |I|\le r).
```
Here $F$ is maximum plus minimum. A strict win has $F(z)\le-2$. It is heavy if its minimum is at most minus four, and light otherwise. Take $r=1$ except when $j=1$ and $c=T=0$, when $r=2$ suffices. Then Bob wins the full continuation.

For $r=1$ this asks that no allowed row attain the maximum or be the unique minimum in a heavy outcome with $F=-2$. The [earlier criterion](adaptivecrit.md) uses a second-player core strategy. Here Bob can choose the first edge in the core even when he cannot guarantee a heavy outcome there.

## An exterior strategy with Alice first

Answer on the special pair and on each protected row by its mate. A split on the special pair leaves $v=3$ and costs at most one at $p$. Ignore these paired rounds. Set $f=|P|$. We have
```math
 f\ge6-c-T+j.
```
Alice opens either a negative row or a row in $P$. Let $\delta$ be one in the former case and zero in the latter. Keep the unplayed mate available. Each negative row contributes at most one to its core vertex even if both edges are red.

Bob opens the $b-\delta$ still untouched negative rows one at a time in blue at $p$. If Alice fails to take the mate of one, finish it in blue. The contribution at that row is minus three. Up to this point Alice has played at most two moves in $P$. We describe below how to limit the number of rows with two red edges.

Otherwise every opening was captured, and Bob moves next. Secure at least
```math
 k=\max\{0,(5-c-T+j+2\delta)/2\}
```
edges at $p$ on rows in $P$. The number inside the maximum is integral since $T+a+b+j$ is even. When $k>0$ the lower bound on $f$ gives $f\ge 2k-1+(1-\delta)$. Hence Bob can take the $k$ edges on consecutive turns. Alice has taken at most $1-\delta$ such edges before the first turn and at most one more before each later turn. This gives
```math
 z_p\le -1-T+j-b+2\delta+a-2k\le -3.
```
The term $2\delta$ allows for the entire first negative row going red. Each protected positive row is already included in the term $a$.

## Finishing the rows

When Bob has just taken the last of the $k>0$ edges, Alice has taken at most $k-\delta$ moves in $P$. This is at most two unless $j=1$ and $c=T=0$, when it is at most three. For $k=0$ the bound is one. The earlier finish with a negative row blue twice used at most two.

In all cases, from now on split every untouched positive row. Each row in $P$ already containing blue is safe. Suppose $x$ rows in $P$ are already red twice and $y$ more have one red and no blue. Pair their $y$ remaining moves arbitrarily, allowing Alice the last one if odd. Thus the number of positive rows all red is at most
```math
 x+\lceil y/2\rceil\le r
```
since $2x+y$ is at most two or three as appropriate. Play freely on the other unpaired moves. If Bob must start among pairs he opens one, answering new openings by their mates and opening another pair when needed. This cannot increase the stated upper bound.

## Combining the boards

The exterior board has even size and every move touches exactly one of $p,q$. They finish with sum minus two and cover one another. We have $v=3$ and either a negative row contributes minus three or $p$ scores at most minus three.

Open in the core, then answer in the part just played. If Alice takes the last core edge with exterior moves left, use a [spare move](connected.md#combining-strategies) there. The exterior simulation can be completed with exactly the same colors since its remaining size is even.

A light strict core win has all scores nonpositive, so on its vertices the overall maximum is at most three and a score at most minus three is available. For a heavy win let $I$ be the set of positive rows red twice on the exterior board. Every core score is bounded above by its entry in $z+2\mathbf1_I$ plus one. Thus the full core comparison is nonpositive. Before the increase by one the modified vector has maximum at least two, since a heavy core of sum minus two has a positive even score. Consequently its minimum is at most minus four by hypothesis. This covers $v$ and proves the proposition.

## Arithmetic check

Run `python3 -B startcore.py` with assertions enabled to check the arithmetic independently of the core. The [script](startcore.py) loops over even $b$ from 4 to 100 and both opening types, using the largest possible protected set and all signed shifts compatible with the earlier splits. It checks 199,871 combinations, including 49 with $k=4$. The proof above has no upper bound on $b$.
