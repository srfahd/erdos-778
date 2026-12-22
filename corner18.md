# Removing a corner of the triangle

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [64-move construction](mixed18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The notation in this note is on the reduced board. The three exceptional representatives were A04, A05 and B06. The exchange of 0 with 3 accounts for the other three red moves.

**Proposition.** Bob wins after B06, A04 and A05. This covers the 9A and 89 positions against all play. Thus a win on W10 alone would suffice for eighteen.

## The new withdrawal

Write $X$ for the earlier sum at 2B. Take **23** in blue, writing $P$ for the sum at 2 and 3. Here 3 is a corner of the triangle and 2 an ordinary vertex. Their new sum is minus one. Pair their crossings to all common free neighbors. The two unmatched crossings are 02 and 12, now written $0P$ and $1P$. The third link $3X$ becomes $PX$. In addition $0X$ and $1X$ are free.

The remaining ten vertices have all edges except four. The four holes are
* B06 has 01, 06, 16, 45.
* A04 has 01, 04, 14, 45.
* A05 has 01, 05, 14, 45.

Each of 0 and 1 has score two, with seven free edges in the ten and two more to $P,X$. Each needs four new blue edges to keep its score at most three. At every other vertex the current score plus free degree in the ten is nine, so three new blue edges suffice. Each of $P,X$ requires one new blue edge in its three incidences. This gives bounds zero and minus four on their respective sums. Here and below the common crossing splits have already been accounted for. These bounds suffice by the [withdrawal argument](outside18.md).

## A small auxiliary game

Use the five moves $0P,1P,PX,0X,1X$ together with $2r-1$ more edges at 0, where $r=1$ or $2$. Bob can guarantee $r$ blue edges at 0 and one each at $1,P,X$.

On the first red move take one of $1P,1X$ still free. Only 0 and the unserved member $Q$ of $P,X$ remain to be covered. At least $2r$ of the remaining moves touch 0, at least two touch $Q$, and their union is all $2r+2$ remaining moves. Indeed the only edge outside that union before play was Bob's reply. Assign $2r$ edges to 0 and two to $Q$, possible by these three inequalities. Split them in pairs at their assigned endpoints.

## B06

Use $r=2$, taking 04, 07, 08 as the three additional moves of the auxiliary game. The remaining 38 edges have holes 01, 06, 16, 45, 04, 07, 08. Bob now needs two at 0 and three elsewhere. This is exactly [the verified case 12](first18.md). Send its vertices $1,0,3,4,5,6,2$ respectively to $0,1,6,4,5,7,8$ and its remaining vertices arbitrarily to the unused three. The two independent strategies and all earlier splits can be interleaved by answering in the component where Alice just played.

## A04 and A05

As a preliminary reduction use $r=1$ and add 05 in A04 or 04 in A05. This leaves an identical graph in both cases. It is the complete graph on ten with 01, 04, 05, 14, 45 unavailable. Bob needs three blue incidences everywhere, with Alice first on the forty free edges. This is a sufficient condition for both positions.

The common game is avoidable. Use $r=1$ and **add 07 in both cases**. The resulting two games have forty free moves each, with holes as follows.

| Case | Holes |
| --- | --- |
| A04 | 01, 04, 07, 14, 45 |
| A05 | 01, 05, 07, 14, 45 |

At each vertex three blue incidences suffice, since 0 and 1 already receive one each from the auxiliary game. Bob plays second. The direct verification below proves success in both games. For A04 there is also a [shorter check](isolate18.md).

## Verification

Run the following on a 64-bit platform with assertions enabled.

```sh
python3 -B corner18.py
work=$(mktemp -d)
c++ -O3 -std=c++17 six18.cpp -o "$work/six"
"$work/six"
```

The [small checker](corner18.py) reconstructs the free graph, verifies the demands and checks both allowed blue replies whenever both are available. The [driver](six18.cpp) relabels the unused vertices 10 and 11 as 2 and 3. It tests the two forty-move games by the [direct recursion](tenof12.md#direct-verification) with the fixed array of [the first-move test](first18.md#verification). Both lines must say `verified`. The two tests checked 470,330,671 red choices with 21,503,668 cache misses in all.

## Consequence for eighteen

Use the [uniform reduction](pad18.md) with $m=10$ and the [shorter 46 table](reply46two.md). The [even-order auxiliary games](even14.md) supply the two requirements on twelve and the [wedge lemma](wedge.md) removes the other uses of D. The two positions that needed D in the table are precisely 89 and 9A. In each, use the reply 2B and the [delayed splits](mixed18.md). The earlier [first-move test](first18.md) includes the case when the concession is played before the reduced game. The six remaining first moves follow in pairs from this note. Therefore W10 suffices. This argument makes no assertion about the winner of W10.
