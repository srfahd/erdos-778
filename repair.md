# Changing the pairs at the first possible round on one branch

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the marked game $P_{10}$ and the [eleven-round history](profiles.md#2-a-prefix-of-the-actual-score-bound-certificate) from the order-fourteen game. Alice plays red first. Bob plays blue and wins if the final signed scores, including the bonus of two at vertex zero, satisfy $\max D_i+\min D_i\le0$.

**Theorem.** On that history, round ten is the earliest completed round at which Bob can pair the remaining edges so as to win **and** keep every score at most three. He can also do it at round eleven. Thus a change of pairs alone eliminates all three loss profiles on this branch. The theorem does not say that Bob can force this history.

A pairing divides the remaining edges into pairs and one singleton. Bob takes the mate of Alice's choice. It suffices to check colorings with one edge of each color in every pair and the singleton red. Alice can realize each such coloring by leaving the singleton for last. If she takes the singleton earlier, Bob takes any other edge and makes its mate the new singleton. This gives the same splitting property.

## A pairing for Bob

After ten rounds the scores $D$, free degrees $f$ and required numbers $q_i=(D_i+f_i-3)/2$ are as follows.

```text
i   0  1  2  3  4  5  6  7  8  9
D   2  1  1  2  2  0 -1 -2 -2 -1
f   3  2  2  3  5  5  8  7  7  8
q   1  0  0  1  2  1  2  1  1  2
```

Pair the following edges and leave 85 as the singleton.

```text
(60,80) (63,83) (54,74) (64,84) (75,95) (62,65)
(76,96) (71,72) (87,98) (90,91) (93,94) (86,97)
```

Each of the first eleven pairs guarantees a blue incidence at its common vertex. Their counts give exactly the row $q$, so every final score is at most three. The last pair guarantees a score at most minus three as follows.

* If 86 is blue, consider vertices 6 and 8. Their initial sum is minus three. The singleton adds one, all first eleven pairs contribute zero to their sum, and the last pair subtracts two.
* If 97 is blue, consider vertices 7 and 9. Their initial sum is minus three. The singleton adds zero, the pair $(54,74)$ adds at most one, the other ten initial pairs contribute zero and the last pair subtracts two.

In either case two odd scores sum to at most minus four, so one is at most minus three. No single vertex has to be chosen as the witness beforehand. The eleventh round $74/54$ splits one prescribed pair, so the remaining eleven pairs still work after that round.

## Why an earlier switch cannot suffice

After $r$ rounds there are $45-2r$ free edges. Let $c_i$ count pairs centered at $i$, meaning that both edges touch $i$. The largest final score Alice can obtain at $i$ is $D_i+f_i-2c_i$. Indeed she can take the edge touching $i$ in every pair with just one such edge. Therefore $c_i\ge q_i$ is necessary for the cap. Summing and using $\sum D_i=2$ gives

```math
 22-r\ \ge\ \sum_i c_i\ \ge\ \sum_i q_i=31-2r.
```

This excludes $r<9$. For $r=9$ every pair has to be centered and $c_i=q_i$ everywhere. The following argument applies to **any** ninth-round position in which all but at most one score are at least minus one, the exceptional score is at least minus two, and at least two scores are at least two. The actual ninth-round scores are

```math
 (2,1,1,2,2,-1,-1,-1,-2,-1).
```

Construct a loopless multigraph $H$ on the ten vertices. A pair $xa,xb$ contributes the edge $ab$, directed toward the endpoint of the blue edge other than $x$. Alice can choose each direction. The final score at $i$ is $3-2d^-_H(i)$. Its undirected degree in $H$ is

```math
 f_i-2c_i-[i\text{ meets the singleton}]=3-D_i-[i\text{ meets the singleton}].
```

Thus all degrees are at most four with at most one exception of degree five. There are at least two vertices of degree at most one. Choose such a vertex $z$ so that it is not the unique vertex of degree at most one in the component of a degree-five vertex. This is possible even if there is no degree-five vertex, in which case either choice works.

Alice can give $z$ indegree zero and every other vertex indegree at most two. To see this, give every vertex except $z$ two slots. Match each edge of $H$ to an endpoint slot and direct it there. By Hall's marriage theorem it is enough that each vertex subset $S$ span at most $2|S|-2[z\in S]$ edges, by taking $S$ to be the endpoints of any collection of edges.

If $z$ is absent the degree sum on $S$ is at most $4|S|+1$, which suffices by integrality. If $z$ is present it is at most $4|S|-2$. To violate the desired bound there must be exactly $2|S|-1$ internal edges. This forces equality in the degree sum and no edges leaving $S$. In particular $S$ contains the degree-five vertex, $z$ has degree one and every other vertex in $S$ has degree four. Since $S$ is a union of components, the component of the degree-five vertex must contain a low-degree vertex for this to contradict the choice of $z$. If that component contains none, its degree sum would be odd, with one five and all other degrees four. Hence it contains $z$ as its only low-degree vertex, a contradiction.

With these orientations Alice reaches three at $z$ and all scores are at least minus one. This proves a strict win against any pairing keeping the cap at round nine, and completes the proof.

Run `python3 -B repair.py` to reconstruct the prefix and check every orientation of the proposed pairing. The proof above is independent of the enumeration.
