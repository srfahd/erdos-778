# Triangle-free interruptions and two columns

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use either opening of [the ten-move argument](tenmoves.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), with the same order bounds. Thus there are $m=n-2$ leaves and two centers at $n\ge8$, or $m=n-3$ leaves and one center at odd $n\ge9$. The involution $p$ exchanges partners, fixing a possible singleton. Assume the graph of interruptions between leaves is triangle-free. This assumption only concerns red play while a spoke remains free.

Use [grouped payments](lastmany.md) up to the stop before the first single correction or when no debt remains. Let $R_0$ denote the graph of interruptions at this stop. A red edge joining partners marks their pair.

**Theorem.** Bob wins except possibly in the following case, which requires all of the conditions below.

1. There is just one marked pair $A=aa'$ and one last promised spoke $S$, missing $A$.
2. Except for isolated vertices, $R_0$ is bipartite with dominating edge $aa'$. In particular every nonisolated vertex outside $A$ is joined in red to exactly one member of $A$.
3. Each nonsingleton partner pair outside $A$ consists either of two isolated vertices or of two neighbors of the same member of $A$. In the second case all four links to $A$ are already played.
4. Bob takes $S$ in blue after all links from $A$ to other leaves are played. Every initially isolated vertex has by then received one red link from $A$.

In particular **two or more marks at the stop always suffice**, even if the eventual graph of interruptions has a dominating edge. When the stop has at least two marks, or Conditions 2 or 3 fail, the conclusion also follows under much more local restrictions specified in the proof.

## Two columns with a red edge

Take a loose pair $A$ as in Section 1 of [the ten-move proof](tenmoves.md#1-at-the-last-promised-spoke). A column at $z$ outside $A$ consists of $az,a'z$. Suppose $z,w$ are joined by a red interruption and their columns are completely free. They need not be partners.

Use these four links and $S$ in the first play. In the second play use the columns of $p(z),p(w)$ and $S$. Relabel the second play by $p$ so that the two sets of four links coincide in common labels. We use two restrictions on local play while the respective spoke is free.

* In both copies, Red can use at most one entry per column since $aa'$ is red.
* In copy I, Red can also use at most one entry per row since $zw$ is red. We do not need this in copy II.

There is no other condition needed from this point. In particular $p(z)p(w)$ need not be red.

Apply [the ten-move strategy](tenmoves.md#2-a-game-on-ten-moves), opening the outstanding blue type **in II** both initially and at every renewal before the first red spoke. The case of an early red spoke works as before. After three red links without a spoke, the copy with two red links cannot take a third. If the third red has just taken the outstanding mate, the two remaining links are in different copies, so at least one is forbidden.

Otherwise one of the two remaining links is the outstanding mate, in I. If both were legal they would both be in I and I would have just one red link. But the row and column of this red link are both forbidden in I, leaving only one possible red move there. Thus exactly as before Blue can leave a forbidden link, force a red spoke, and finish with three split types and a double blue. The [scheduling proof](tenmoves.md#3-scheduling-two-complete-plays) applies unchanged, since it only needs identical exterior sets in common labels.


## Reduction to the exceptional shape

The procedure up to the stop is valid. Two links from different orbits between two marked pairs would give a triangle with one of their marks. This provides the needed orbit at each grouping and switch. The [terminal move counts](tenmoves.md#4-comparing-scores) require only that two marked pairs in different groups have an orbit left free, which holds for the same reason. With no loose pair use signed symmetry.

Suppose $A$ is loose. If exactly one red link $az$ joined $A$ to a nonsingleton pair, then its blue image $a'z'$ is present and $a'z,az'$ are free. Alice cannot take $a'z$ before $S$ since $aa',az$ are red. Reserve $a'z$ as the [single protected payment](tenmoves.md#1-at-the-last-promised-spoke). No other restriction is needed until $S$ is taken.

Thus every nonsingleton pair outside $A$ with red links to $A$ can be assumed to have two, with their two blue images. Both reds must be at the same member of $A$ since neither column permits two. At the singleton, if present, either both links are free or one is red and its mate blue.

Call a column covered if it already has a red link. All other columns are now completely free. If an edge of $R_0$ joins two free columns, use the two-column argument. If an edge $zw$ of $R_0$ goes from a covered column at $z$ with $az$ red to a free column at $w$, then $aw$ is a protected payment because $az,zw$ are red. Its image is free as well. This works even if $w$ is a singleton.


Consequently all vertices of free columns are isolated in $R_0$. The covered columns attached to the same member of $A$ form an independent set by the triangle condition. These are precisely the two parts of the nontrivial component after adding $a$ to the part containing the neighbors of $a'$ and $a'$ to the other part. No other nonsingleton pair can be marked, since its two members are both isolated or in the same part.

In this remaining case apply [the linked strategy](degreeduel.md#an-online-version). Its equality argument requires blue $S$ off $A$ with all links occupied and exactly $m-2$ red links. It still works with no initially free link, by taking $S$ immediately. The move-count provision needed there for a possible terminal exchange is available directly from the counts above. Since no column can have two red links while $S$ remains free, every column must now have one. This proves the theorem.

## Check

Run `python3 -B twocolumns.py`. The [local check](twocolumns.py) applies the column condition in both copies and the row condition in I alone. It finds 6,496 terminal histories, with 368 early spoke decisions and 192 decisions after three red links. The proof does not depend on these counts.
