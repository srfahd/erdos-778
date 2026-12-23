# Two losing continuations after 49

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 49](after49.md) at the second stage. The following path is a **win for Alice** against unrestricted further play.
```text
9A/56 57/36 46/35 38/49 14/39 13/59 15
```

In particular Bob would have to change at least one of the indicated replies on this path. This result leaves open whether he can still win immediately after 49.

## Attacking 1

Vertex 1 scores five with only its links to 6, 7, 8, 9 and A still free. List further moves in the order **blue then red**. Except for the instructions below, Alice has a red reply allowing an immediate commitment.

* On 19 or 1A take 16.
* After 19/16, answer 17 or 18 by 1A. On every subsequent blue move commit after one red reply.
* After 19/16 on 1A take 17. After 1A/16 on 19 take 17 as well. The two histories give identical scores and free edges.
* In this common position answer 18 by 29 and use the last test below.

The common continuation leaves 29 edges with Bob next. Every edge at 1 has been used and the score there is four.

## Another losing reply

In the same position after 14/39 and red 13, a blue 69 also loses. Alice takes 16 and proceeds as follows, again writing blue first and using an immediate commitment on all other blue choices.

* On 17, 19 or 1A take 15.
* If Bob played 17 or 1A, only 19 remains to be handled. If he played 19, only 17, 18 and 1A remain.
* In those five continuations Alice takes 1A if available and 17 otherwise. Every next blue edge admits an immediate commitment.

## Verification

Run the [reader](fatal49.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DMAX_FIXED_STATES=2400000 fatal49.cpp -o "$work/check"
"$work/check"
```

At each commitment Alice uses [the signed margin test](once38.md#testing-an-opening-pair) with Bob playing first on the remaining moves. For an even threshold $t$ in $4,6,8,10$ she can require a single score at least $t$, or two with sum at least $2t-2$, and a floor $2-t$ on the other vertices. In the latter case one of the two reaches $t$ by parity. If the minimum is in the pair its sum with the maximum is at least the sum in the pair. For a joint target charge any free internal edge to blue, merge the two vertices and split any duplicated links. All other margins are the scores minus the required floors. The earlier argument applies on eleven vertices as well.

On the last 29 edges, the reader may also stop when the fixed reader verifies a floor of minus two everywhere, since 1 is fixed at four. Otherwise `force49` tests every possible blue choice. At the last move it checks the actual sum of the extremes. When red moves remain it first tries immediate wins for Alice and then recursively checks red replies until a win is found. A quick test can return an unknown state for later recursion. A rejection using a blue reply or score inequalities can only discard a candidate for Alice.

Each open cache key includes all eleven scores and all 55 edges under a common permutation. The leading bit, six bits per score, the edge bits and three status bits fit in 125 bits. A table collision may overwrite an entry, and reuse requires equality of the full key. The fixed cache is separate.

One run gave 187 commitments at six preliminary stages, 10,810,794 calls on the last board including quick tests, 406,159 floor tests after preliminary filters and 6,868,236 fixed replies through the first proof. The second proof adds nine stages and 281 immediate commitments, bringing the overall number of fixed replies to 21,793,122.
