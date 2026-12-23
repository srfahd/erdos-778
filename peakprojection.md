# Reducing the comparison to a few vertices after a large lead

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use a position of [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_n$, $n\ge4$, with either color next. Alice wins if her final maximum degree is strictly greater than Bob's. A tie goes to Bob. Let $d_i$ be red minus blue degree so far. Define
```math
      M=\max_i |d_i|,\qquad D_n=2a_n-(n-1),
```
where $a_n$ is the [first-player guarantee for a single maximum](singlepeak.md). Let $t$ count claimed edges of **both** colors. Set $r=\lfloor\sqrt{2t}\rfloor$. Assume $r+2\le n$.

**Theorem.** If $M>D_n+2r+1$, the following small game has **exactly the same winner** as the full position.

* In the graph of previously claimed edges, remove vertices one at a time until the number removed plus the remaining maximum degree is at most $r$. Use the rule below. Write $H$ for the removed set.
* Keep only the set $P$ of vertices in $H$ with $|d_i|\ge M-2r$. Retain their scores and the current player to move.
* Keep all free edges inside $P$. At each retained vertex with an odd number of free edges to the complement, give one additional move affecting that vertex alone.
* Play to exhaustion, adding one on the affected vertices on a red move and subtracting one on a blue move. Test maximum plus minimum on $P$ alone, with Alice needing a positive sum.

In particular
```math
      |P|\le \frac{2t}{M-2r}.
```
The winner can guarantee that some vertex of $P$ witnesses the win against **all** opposing vertices. The choice of witness may depend on the entire game. When $|P|=1$, the sign at this vertex decides the winner.

In the opposite direction, for any integer $s\ge1$ with $r+s+2\le n$, if $M<D_n-2r-3s-2$, neither player can name $s$ candidate vertices, or fewer, and guarantee against every continuation that one of them witnesses a win.

Here a witness for Alice has red degree greater than every blue degree. A witness for Bob has blue degree at least every red degree. In particular the low-lead assertion excludes even a strategy that could choose among the named vertices on the last move. It leaves open strategies making no commitment.

## Protecting the winner of the reduced game

After $h$ removals, if the current degree of some vertex exceeds $r-h$, remove any such vertex. We cannot remove $r+1$ vertices, as this would account for at least $(r+1)(r+2)/2>t$ distinct edges. Thus the removed set $H$ has size $h$ and the remaining maximum degree $q$ satisfies $h+q\le r$. Every vertex outside $H$ originally had degree at most $q+h\le r$. Thus $P$ contains every vertex attaining $M$ in absolute value. Counting incidences on $P$ gives the stated size bound.

Use one real free edge to realize each of the additional moves in the reduced game. Split all other free edges from $P$ to its complement in pairs at their endpoint in $P$. For every vertex in $H$ outside $P$ split its remaining free edges going outside $H$ in pairs with at most one leftover. Leave the other free edges inside $H$ outside $P$ unrestricted. On the $m=n-h$ vertices outside $H$ use the [cap with previous moves](starrace.md#a-cap-on-a-board-with-previous-moves) against the opponent of the reduced winner.

The strategies are compatible. Play the reduced game in the given starting order. On any opening of a reserved pair reply on its mate. Answer in the outside clique after an opposing move there, and pass when necessary on unrestricted moves or at the end of a board. Each pass can be implemented by the [spare rule](adaptive.md#1-a-stronger-game), keeping the extra move free for the simulation. A spare requested later is replaced if possible. Finish any simulated play hypothetically on exhaustion, giving real moves in the winner's color whenever the simulation requires them, with any opposing moves a superset of the real ones. Thus the bounds below in favor of the reduced winner carry over to actual play.

In the simulation each score in $P$ changes by at most $|P|$, counting only the projected moves. Some final absolute score there is at least $M-h$. Since the projected winner wins the comparison there, this player has an excess in their own color of at least $M-h$ there.

Each vertex of $H$ outside $P$ started at magnitude less than $M-2r$ and changes by at most $h$ in either direction under the splits. At any vertex outside $H$ the opposing excess is at most
```math
                  D_m+2q+h\le D_n+1+2r-h<M-h .
```
Indeed the old opposing degree in the outside clique is at most $q$ and all $h$ crossings may be charged against us. We used $D_m\le D_n+1$ from [the transfers](singlepeak.md). This proves the winner assertion and the promised localization.

## Defeating a proposed list when the lead is small

Let a player propose a set $S$ of size at most $s$. The opposing player splits all free edges from each vertex of $S$ to the rest in pairs at that vertex with at most one leftover there. Thus the declaring player's excess anywhere on the list can be kept at most $M+s$, allowing every remaining edge internal to $S$ to go to that player.

On the vertices outside $S$ use the same removal rule on the graph of previously claimed edges in the declaring player's color alone. We can even replace $t$ in $r$ for this direction by the number of these edges. Exclude both $S$ and the removed vertices, $h$ in total, so the remaining maximum degree $q$ in the declaring player's color satisfies $h+q\le r+s$.

On the other $m=n-h$ vertices the opponent plays for $b_m$, the individual guarantee going second on an empty clique. Use the same interleaving and simulation, with the old edges kept free virtually. Every simulated acquisition lies among real acquisitions or old edges of the declaring player, since all new moves by that player are accounted for. Thus the opponent loses at most $q$ in degree at a maximizing vertex in the simulated clique.

At this vertex the opposing excess on the full board is at least
```math
  2b_m-(m-1)-2q-h \ \ge\ D_n-2h-2q-2 \ \ge\ D_n-2r-2s-2 .
```
Here $b_m\ge a_m-1$ and $D_m\ge D_n-h$. Under the low-lead hypothesis this strictly beats $M+s$. Hence no listed vertex can witness a win.

## Using the structure of the earlier moves

More generally in the high-lead test one can take **any** set $H$ and integer $r$ with $h+q\le r$, where $h=|H|$ and $q$ is the maximum degree in the graph of previously claimed edges outside $H$. Skip the removal step and use this $H$ directly. The inequality $h+q\le r$ is all that was used after that step. This can be much smaller than the square root estimate. For example, [two centers and one additional edge](switchpeaks.md) allow $r=3$.

## Scope of the transition

For $t=o(n)$ and $s=o(\sqrt n)$ the error terms are $o(D_n)$, since $D_n$ is at least a positive constant times $\sqrt n$ by [the degree guarantee](walkpeaks.md). The high-lead case retains $O(t/D_n)$ vertices. In particular with $t=O(\sqrt n)$ this is a bounded game, when the high-lead inequality holds. The proof gives no winner when the largest lead is small or lies in the transition range. In particular it gives no winner from the initial position.
