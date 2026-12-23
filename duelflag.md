# One possible final link at even order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two-center setup](doublemany.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778) with $n=2r+2$, $r\ge3$. There are $r$ partner pairs on the leaves. Between any two pairs require all red interruptions to lie in a single ordinary orbit. This permits **both** links of that orbit. There is no bound on the number of internal interruptions. All restrictions cease once the spokes are full.

**Proposition.** Bob wins with at most one further excluded interruption in the entire game. It can only occur with one spoke left and after at least $2r-3$ earlier ordinary interruptions during this last-spoke period.

Use [grouped payments](lastmany.md) and stop immediately before the first single correction as in [the linked proof](duel.md#the-last-loose-pair). With no loose pair the ordinary comparison suffices and there is no exclusion. Otherwise there is a loose pair $A$, precisely one promised spoke $S$, and Bob moves next.

The following conditions are all necessary for any exclusion.

* Neither member of $A$ has participated in an ordinary interruption.
* With $S$ counted red, the spoke scores on $A$ are two and minus two.
* The leaf $s$ at $S$ lies outside $A$.

If they hold, count the ordinary red links from $A$ to all other pairs during the remaining time with $S$ free. Exclude only the red move completing $2(r-1)$ such links. At $2r-3$ links there is just one block with one red link, the other blocks having two each. Its mate in the same orbit is the unique candidate. The candidate cannot change. If it is already blue, no exclusion is needed.

In particular the policy wins without this extra rule if at most $2r-3$ ordinary interruptions occur with one spoke left. It suffices that every pair has at most $2r-3$ ordinary red contacts in that period.

## Proof

Suppose Alice could win strictly against all blue play obeying these rules. Use the [two-play schedule](duel.md#scheduling-the-moves), relabeling the second board by the partner permutation. There is at least one free orbit from $A$ to each other pair, since $A$ took no grouped payment and all earlier ordinary moves there were mirrored. The schedule itself does not use a numerical restriction on red moves.

Write $u,v$ for the final leaf scores. Their sum is bounded above by two at both members of $A$ and zero elsewhere. Two strict wins force equality at both members of $A$ and require the maximum and minimum in each play to occur on $A$ with sum two, by [the equality argument](duel.md#the-contradiction). In particular no link can be blue in both plays. The first play must therefore have exhausted all the links of $A$ while $S$ was free, then taken $S$ in blue.

Each other pair contributes at most zero to the sum on $A$ in the first play. Indeed at most two of its four links were red. The red internal edge contributes two, and the provisional spokes cancel across $A$. Equality forces $S$ off $A$ and exactly two red links per other pair. There could not have been an ordinary interruption incident to $A$ before the linked game began. Its mate would already be blue and the other orbit forbidden.

Within each block the two reds form an orbit, so the four links contribute zero at each endpoint separately. If the two spoke scores on $A$ are zero, both final scores there are one. These would be both the maximum and the minimum on the leaves, making all leaf scores one. But the centers sum to zero after blue $S$ and the total score on the whole board is at most two. This is impossible. The only remaining spoke pattern is the one in the statement, and reaching equality then required the excluded last red link. This proves the proposition.

## A further test before excluding the link

In the sole case requiring an exclusion, the two extrema in the first play must be three and minus one. The second play has the reverse pair of scores by equality. Every vertex outside $A$ therefore has score at least minus one in both plays and at most one because its linked sum is nonpositive. Both plays must have score minus one at $s$ since blue $S$ in the first play lowers its linked bound to minus two.

Thus one may allow the candidate red link whenever the following feasibility test fails. Count it red, $S$ blue and every remaining link from $A$ blue. Require a coloring of the remaining exterior edges giving scores in $`\{-1,1\}`$ there, with minus one at $s$, and the correct final color counts on the whole graph. Even ignoring move order and any remaining interruption restrictions gives a necessary test. For instance, if any exterior score cannot reach either allowed value with the remaining incidences, the link is safe to allow. The proof uses the test only on the first play.

Alternatively, instead of waiting for the last link, one can name **any** one link from $A$ at the start of the linked game in the three exceptional conditions. Forbid that link only while $S$ remains free. In the proof start the first play with a blue link in the other orbit of the same block. Neither orbit can then supply two red links, again excluding equality.

## Changing the link correspondence late

One more observable test can remove the exclusion for the rest of the play. Write $a,a'$ for the leaves of $A$ with provisional spoke scores $2,-2$, respectively. Consider a red link $az$ while $S$ remains free. If it brings the red link count at $a$ to at least $r-2$ and $a'z$ is still free, Bob need not exclude the last link. This applies even when $az$ itself would have been excluded.

To prove this refinement, run the schedule with the following priority from its first blue move. Whenever using a fresh link in the first play, prefer one whose image in the second play meets $a$ in common coordinates. Do so while one exists. If the test never occurs, the proof above is unchanged.

At its first occurrence interchange the images of $az$ and $a'z$, matching the new red $az$ to blue $a'z$ in the second play. Both edges were free there by containment. Keep this changed correspondence through the end. Use it also in maintaining the free-set difference $D$ and the priority just stated. The schedule remains valid since the correspondence still maps links to links.

First compute $u+v$ pretending that each link has opposite colors in its two occurrences. Each double blue can only decrease this estimate, by two at the endpoints of its second occurrence. If $a'z$ is red in the first play the estimate is unchanged and the original proof applies. Indeed, if $S$ is blue in the first play then all links there preceded it, so $az,a'z$ could not both be red by the orbit condition. If $S$ is red in that play there is a double blue link.

For $a'z$ blue in the first play, the new linked upper bound is four at $a$ and zero elsewhere. If a link with second endpoint in $A$ at $a$ is blue in both plays, this drops to two at $a$ and the comparison is won. Otherwise every link at $a$ in the first play must have been taken before $S$ there. This is automatic for blue $S$. For red $S$, recall that a member of $D$ is taken in blue in the second play at that moment. Choose one at $a$ if possible. Before the interchange, $D$ always contained a link at $a$ whenever there was still a free link at $a$ in the first play, by the priority. At the interchange $D$ retains that member. From then on the priority keeps at least one such member until no free first-play link maps to a second-play link at $a$. By then all first-play links at $a$ are exhausted, since the only one mapping elsewhere is the already played $az$.

Thus $a$ receives at most $r-1$ red links by the orbit condition and at least $r-2$ by the test. Its final first-play score is one or three. But in any two strict wins, at least one maximum must occur at $a$, since all other linked scores are nonpositive. Both maxima must be at least three, since each leaf sum is at most two and all scores are odd. If $u_a=3$, then $v_a\le1$, so $u_a$ must be a maximum. All the other $u$ entries are then at least minus one, forcing all $v$ entries at most one. If $u_a=1$ the same argument applies with the plays exchanged since $v_a\le3$. Both cases are impossible.

## Checks

Run `python3 -B duelflag.py`. The [test](duelflag.py) checks 19,600 red link patterns at three through six pairs. It explores 7,252 projected states of the link priority through nine pairs, allowing the two plays to make their next link moves in any order. It also checks the last score comparison on 561 possible strict first-play vectors on six leaves with magnitudes at most five. These checks illustrate the proof and do not limit its range of orders.
