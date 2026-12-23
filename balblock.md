# Balancing every crossing block cannot guarantee a win

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), give a red edge $+1$ and a blue edge $-1$ at each endpoint. Alice starts red. Consider the following rule for Bob.

* After the first red and blue moves he declares a partition into pairs of vertices, with one singleton for odd order. He may use both moves in choosing the partition.
* He guarantees that at completion the four edges between any two pairs split two red, two blue. In odd order he also guarantees a split of the two edges between each pair and the singleton.

There is no prescription for how Bob achieves the splits. In particular his replies and the colors of the internal edges of the pairs can depend on the entire history. The final scores need not be paired according to this declaration.

**Theorem.** For every $n\ge6$ Alice can force
```math
 \max d+\min d\ \ge\ 2
```
against any strategy obeying the rule. For a partition declared before play the same holds for $n=4,5$. Thus even a strategy aiming only for a symmetric score distribution with a possible exception, and a nonpositive comparison, cannot rely on these guarantees throughout. A partition chosen only at completion or a strategy allowing unbalanced crossing blocks is outside the theorem.

## How to change one pair

Write $m=\lfloor n/2\rfloor$. Call the four or two edges of each required split a block. The $m$ internal edges of pairs form their own set. These must contain $\lceil m/2\rceil$ reds because each crossing block divides evenly.

At the start of any Alice turn no block may already have more red than blue edges. Otherwise Alice could violate the guarantee by repeatedly taking a remaining edge in that block until it is full. For the same reason a set of internal edges of even size that must divide equally cannot have a red surplus. In particular when Alice starts a fresh block, each red move there must receive an immediate blue answer in that block until it fills.

Every completed crossing block contributes scores of sum zero on each pair it touches. Write the total from completed blocks on a pair as $h,-h$, in a fixed order of its vertices. Its height is $|h|$. The singleton always gets zero from completed blocks. A singleton block changes $h$ by one in the direction Alice chooses if she starts the block.

For a fresh four-edge block between pairs $A,B$, Alice specifies one direction of change at each pair by taking the edge joining the two endpoints that would increase. She can now always obtain a change of two at one pair, in the chosen direction, leaving the other unchanged.

* If the reply is disjoint from her edge, choosing her second red edge decides which pair changes.
* If the reply shares an endpoint, that endpoint's pair stays unchanged. Alice can either change the other pair as indicated or leave both unchanged.

Thus she can also protect one designated pair, directing a change to the other pair if available and otherwise leaving both unchanged.

## Obtaining one high pair

First consider the game on fresh blocks of size four with all heights zero. Choose any two pairs and play their block, obtaining a pair $X$ of height two and a pair $Y$ of height zero. The choice of $X$ may depend on the blue reply. Among all other blocks missing $X$, protect $Y$ whenever it occurs and direct all changes toward zero, taking either direction at height zero. This keeps every height except that of $X$ at most two.

Now play every remaining block at $X$. For each other pair currently of height two, direct the change outward at $X$ and toward zero at the other pair. Either the height of $X$ increases or the other height falls to zero. At an opposing height zero protect that pair. Each pair that was at height two was different from $Y$ and therefore had its block with $X$ available. Consequently at completion **$X$ has height at least two more than every other pair**.

This procedure still works with a block missing between two pairs different from $X,Y$. For an odd order, after the four-edge blocks Alice can add one outward at $X$ in its singleton block and leave height at most one at every other pair. The resulting separation is again at least two. Alternatively, if the singleton blocks have all been played first, all initial heights are one. In that case the first four-edge block raises some pair to three, and directing the remaining changes inward elsewhere keeps all other heights at one.

As soon as a pair $X$ of greatest height $H$ has red internal edge and every negative pair (one with blue internal edge) has height at most $H-2$, Alice wins by at least two. Indeed the maximum is $H+1$ and every score is at least $1-H$, including the possible singleton since $H\ge1$.

## Using the opening

If the partition is declared in advance, Alice starts in a four-edge block and uses the procedure above. Then she takes the internal edge of $X$ and the remaining internal moves may be arbitrary. The same works for a declaration after the first round if the initial red edge was in a four-edge block. The direction of its first change was immaterial. If the first red was in a singleton block, finish the other singleton blocks first and apply the height-one version. In either case the first reply was forced into the same block.

Now take $m\ge3$ and suppose Alice's opening lies inside pair $A$. If Bob replied inside pair $B$, use two pairs different from $B$ to start the height procedure. The internal edge at $X$ is either already red or available to Alice at the end of the blocks.

The only remaining case is a blue move in a crossing block $D$ after the internal red opening. Here $m$ must be odd, since at even $m$ Alice could violate the red quota on internal moves. Leave $D$ unfinished until the very end. All fresh blocks still get their mandatory replies.

If $D$ is a singleton block, start with a four-edge block avoiding its pair. Play the height procedure and the other singleton blocks. When the four-edge blocks are finished, $X$ leads every other pair by at least two. Alice adds one outward there. The final edge of $D$ can change its pair's height by only one. Take the internal edge at $X$ if still free and finish the other internal moves. Bob must reply in that set, since its remaining $m-1$ moves must split equally. The final move belongs to Alice in $D$.

Suppose $D$ is a four-edge block and $m\ge5$. Start the procedure with two pairs outside $D$. Play the other four-edge blocks and, at odd order, all the singleton blocks. Alice then secures a red internal edge at $X$ and at least one of the pairs of $D$. Indeed the $m-1$ remaining internal moves must split equally and Bob must answer in that set whenever Alice opens a round there. If needed, take the internal edge at $X$ first. After Bob's response at least one of the two in $D$ must still be free unless one is already red.

There remain three moves in $D$. Alice can leave the height of either designated pair unchanged. With $a_1b_1$ the original blue edge, take $a_1b_2$ in red to protect the pair of $a$ labels, or $a_2b_1$ to protect the pair of $b$ labels. Either possible blue response followed by Alice's last move gives the stated protection. In particular she can protect the negative pair if any. This leaves $X$ at least two above all negative pairs, and any increase of a positive pair to a new maximum only helps.

## Three pairs and a delayed four-edge block

Write $D$ between $U,W$ and let $V$ be the third pair. The two fresh four-edge blocks are $UV$ and $VW$. In $D$ the initial blue edge determines the only possible direction for a nonzero change at each pair, toward the endpoint it missed.

Start with $UV$, obtaining height two at a pair $X$ in this block. Direct any change at $U$ in the same direction as its possible change in $D$.

* If $X=V$, protect $W$ in $VW$ and direct any change at $V$ outward. Thus only $V$ has positive height.
* If $X=U$, select a pair $Z$ among $V,W$. Choose $A$ if it belongs to these two, and otherwise either one. Protect the other pair in $VW$. If $Z=W$, specify the same direction as in $D$. Thus before resolving $D$, the only possible nonzero heights are at $U$ and $Z$.

At odd order play the singleton blocks, increasing every nonzero height and directing any contribution at $U,W$ consistently with a possible change in $D$. The two remaining internal moves must split. In the first case Alice secures $V$ and at least one pair of $D$ with a red internal edge. In the second she secures both $U,Z$, since one of them is $A$. Finish $D$ by protecting its negative pair if present. All nonzero changes there reinforce the chosen directions. The positive pair $X$ retains height at least two in even order or three in odd order, while negative heights are zero or one respectively. This completes the proof.
