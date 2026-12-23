# An exact exterior test after the last ordinary spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case II of the three-vertex transfer](lastv.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778). The unresolved move in that argument takes the last ordinary spoke in red with the core still unfinished. Immediately afterwards Bob is to move. The exterior scores at $v,p,q$ are
```math
 3,\quad -1-T,\quad -1+T.
```
Interchange $p,q$ if necessary so that $T\ge0$. Every unfinished row has exactly its edges to $p,q$ free. Denote the number of positive rows by $a$ and of negative rows by $b$, according as their edge to $v$ is red or blue. Completed rows have contribution one. Put $j=1$ if $pv,qv$ are still free and $j=0$ otherwise. Call these two edges when present the special pair. Put $N=b+j$. Since $p$ has odd final score,
```math
 T+a+N\equiv0\pmod2.
```

## Criterion

Consider the separate exterior game with Bob first. Test these requirements at completion.

1. Every row contributes at most one to its core vertex.
2. With the core scores all replaced by zero, maximum plus minimum on the entire board is nonpositive.

For arbitrary nonnegative counts and $T$ of the indicated parity, when $N\ge1$ Bob can meet both requirements **if and only if**
```math
 N+T>a.
```
When $N=0<a$ the criterion is $T\ge a$. When $N=a=0$ the empty board passes precisely for $T>0$.

This criterion tests a particular method. It permits a strategy in the full game on the successful side, with arbitrary interleaving from this position. Failure does not rule out using the location of the core minimum, loosening the row bounds or interacting differently with the core.

## Blue strategy

Suppose first $N\ge1$ and $N+T>a$. Consider the special pair first if present, then the negative rows in any order. For each of these $N$ pairs, open with its edge at $p$ in blue.

* Whenever Alice opens an untouched positive row, take its other edge. This does not change the ongoing pair.
* If Alice takes the other edge of the ongoing pair, proceed with the list.
* If Alice opens a different negative row, finish the ongoing pair in blue. This gives either score one at $v$ or contribution minus three on a negative row. From now on split the untouched positive rows, playing arbitrarily elsewhere.

The last instruction can always be implemented. Answer a red opening of a positive row immediately. If Bob himself must open one, it already has a blue edge. Every negative row contributes at most one whatever happens. If the third rule applies to a negative ongoing pair, then the special pair is absent or was already split. The score of $v$ is then three. If the third rule never applies, finish any positive rows by the same splitting rule. The final score at $p$ is at most
```math
 -1-T-N+a\le-3.
```
In every branch $p,q$ have sum minus two since the exterior board has even size and each move touches exactly one of them. Thus they cover each other. The score at $v$ is at most three and either it is one or a score at most minus three covers it. This proves both tests.

For $N=0<a$ open a positive row in blue at $p$ and keep the positive-row bound. The score at $p$ is at most $-1-T-1+(a-1)\le-3$ if $T\ge a$. The empty case follows directly by parity.

In the actual game keep the strict first-player strategy on the core and this independent strategy outside it. Each core red gets its core reply. If Bob needs to pass on completing the exterior game, use the [extra blue move convention](adaptive.md#1-a-stronger-game). In the simulation the two requirements settle a light core by monotonicity. For a heavy core the minimum was at most minus four, and maximum plus minimum was at most minus two. Increasing each score by at most one leaves a nonpositive comparison on the core and a minimum at most minus three. Our strategy also gives $v\le3$ and $p+q=-2$. This proves the claimed transfer.

## Necessity for the two tests

Assume $N\ge1$ and $a\ge N+T$. After Bob's first exterior edge there are at least $T$ untouched positive rows. Alice opens $T$ such rows successively in red at $p$. Each time Bob must take the other edge immediately or Alice can give this row contribution three. These splits add $T$ at $p$ and subtract $T$ at $q$.

Set aside the very first blue edge only for the purpose of counting. There are now $a-T$ positive rows to organize, at least $N$ and of the same parity. Match every negative row and the special pair if present to a different positive row. Match leftover positives to one another. Within each match pair the two edges at $p$ and separately the two at $q$. Alice starts by taking the mate of the first blue edge and then answers each blue move by its mate.

Now $p=q=-1$ in score. Neither a negative row nor the special pair can be blue twice without a positive row being red twice. Thus if the first test holds, $v$ scores at least three, and every row contributes at least minus one. The second test fails.

For $N=0<a$ on the losing side we have $a\ge T+2$. The same construction works, with only positive rows.

**Spending the initial blue move inside the core.** If the exterior game starts with Alice instead, she chooses the same $T$ rows before any other exterior play. On the remaining matched edges she can still split every pair. Open a pair red, answer any blue opening by its mate and renew the red opening when Bob takes its mate. There is an even number of moves. This also applies if Bob spends one turn inside the core later while Alice is playing only outside. A skipped forced reply loses the row bound. A skip during the matched play changes Alice from answering to opening with one outstanding mate. Thus this single change of initiative cannot overcome a failed exterior test. In the actual position at least two core edges remain, since the core started in blue, was played in red-blue rounds and is unfinished. One such skip cannot complete it before Alice finishes playing outside.

## Specializing the counts

With $m$ core vertices as in [the opening](lastv.md), each paired ordinary spoke created one negative and one positive row. No such negative row has had a further contact, by the immediate-win rule there. Write $c$ for the number of completed positive rows, counting the two original special core rows if completed. Then
```math
 b=(m-3)/2,\qquad a=b+3-c.
```
Consequently the only possible defeats in this continuation have
```math
 c+T+j\le3.
```
This leaves at most three early positive-row splits, with the smaller bound two if $pv,qv$ are still free.

Run `python3 -B lastfight.py` to check the criterion on small boards. The checker uses up to six pairs and $0\le T\le a+b+j+4$, retaining the indicated parity. It visits 260,921 states over 238 positions, 38 of which fail both with and without a single optional blue skip. It also checks the Alice-first game at these 38 positions. The proof is independent of this enumeration.
