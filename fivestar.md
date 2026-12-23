# Five further interruptions in the high-center stars

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Start in either [positive interruption position](lowstar.md) $R_2$ or $R_3$ on eleven vertices.

**Theorem.** Bob wins when Alice makes at most five further moves between leaves while a spoke is free. After the last spoke all play is unrestricted.

Use the [same pairing and first response](pendingstar.md#delayed-play) as for three interruptions. The withdrawal cases remain unconditional. Otherwise split the remaining spokes in pairs, so the center ends at two. In the final labeling the positives are $0,1,2,3$ and the negatives $4,5,6,7,8,9$. The preplayed red edge is $01$. As before the first further red edge $f$ has a positive endpoint and the first blue reply $89$ joins negatives avoiding $f$. Name the leaves so that $f$ is $02,04,23$ or $24$. These names can wait until all signs are known.

## Delayed choices

Denote the remaining interruptions by $g,h,i,j$ in order, as far as present. As [before](fourstar.md#delaying-the-replies), if $f$ meets $01$ at $p$ and $g$ joins $p$ to 8 or 9, take the other link from $p$ to 8 or 9 immediately. Call this case urgent. Extend the rule one step. If $g$ did not trigger it and $h$ joins $p$ to 8 or 9, also take the other link immediately. It is still free since neither $f$ nor $g$ touches it and the only blue leaf edge is $89$. The two moves $g,h$ then enter the leaf calculation in the opposite order, with exactly the urgent response. This decision uses only known edges.

Defer all other payments. In particular an urgent response at $h$ leaves one earlier unpaid move. On a red spoke in an intact pair take its mate. On a new deferred payment or a red mate left to Alice, open a fresh spoke pair in blue if possible, otherwise pay once on the leaves. On Alice turns the number of unpaid moves equals the number of outstanding mates. Both are at most two because there were at most two intact pairs. All signs are therefore known as soon as any delayed payment must be made. From then on, whenever all payments have been made there are no spokes left, and Alice starts the unrestricted leaf continuation.

Write $t,u,v,w$ for the second through fifth blue leaf payments. A delayed $t$ can be required after $g,h$ or $i$, since a fourth unpaid move is impossible. A delayed $u$ can be required after $h,i$ or $j$. If a payment is made when a later interruption is already known, it must avoid that red edge. We describe how that requirement is met.

## Accepted positions on the leaves

With fixed signs, count only the red and blue moves between leaves. Let level $k$ consist of certain verified positions with $k+1$ red moves including the preplayed one, and $k$ blue moves, with Alice next. Allow any relabeling preserving signed scores and the graph of free edges.

* Use positions verified in the [K401 transcript](split17.md) after one through four rounds.
* Add [eight games at level four and six at level five](fivestar_cases.h), each with an independent transcript check using [the same reader](replay15.cpp).
* At level four also accept a direct threshold-four commitment with one low leaf or a low pair whenever [the Hall test](fifteen.md) alone suffices. For a low pair use the ceiling $-6$ on its sum, charge two for a free internal edge and split duplicate links.

All these games give an unrestricted win covering the center. We may also set one known red edge aside, reach a verified position where it is free and then treat it as the next red move. Bob pays for this last move from the verified strategy. This only reorders known moves. The resulting scores and free edges are exactly the same. Even $01$ can be the edge set aside.

## Finite properties

Here are the tests in [the checker](fivestar.cpp), starting with the last possible payment conflicts.

1. With $01,f,g,h,i$ red and $89,t,u$ blue, call $u$ **robust** if there is a fourth payment $v$ reaching level four and the following condition holds. Either there are at least two such $v$, or when Alice takes the sole $v$ as $j$ there is a different fourth payment reaching level four after setting one red aside. Thus $v$ can always be chosen with or without a fifth interruption, and $w$ if needed comes from that level.
2. Given the same reds with only $89,t$ blue, call the position **ready** if a robust $u$ exists, and either there are two such choices or the sole choice can be replaced as follows. If $j$ takes it before $u$ is paid, Bob can take three further blue edges reaching level five, or two reaching level four with one red set aside. In the latter case the answer to that red is the last payment. Once $j$ has occurred, no further interruption is possible.
3. With only $01,f,g,h$ red, call $t$ **safe** if after $89,t$ some third payment reaches level three and every possible fourth interruption $i$ leads to a ready position. The urgent $t$ is safe. In the other cases there is a safe $t$ with one extra property. If $i$ has taken it before it is paid, Bob can instead choose a different second payment giving a ready position at once. The replacement is allowed to depend on $i$.

With just $f$ the reply $89$ reaches level one. With $f,g$ some $t$ reaches level two, and the urgent one does so when prescribed. For each further interruption the preceding tests provide exactly the required payments. In particular $h$ is already known when selecting a safe nonurgent $t$, and $i$ is known when selecting a robust $u$. If a payment is made before the relevant later interruption and leaves no debts, that later interruption cannot occur and the verified lower level suffices. This proves the claimed turn order without anticipating any red choice.

## Verification

Run the following in the repository root with assertions enabled and a C++17 compiler supporting 128-bit integers.

```sh
work=$(mktemp -d)
gzip -dc certificates/split17/K401.gz > "$work/data"
gzip -dc certificates/split17/F5.gz > "$work/extra"
c++ -O3 -std=c++17 fivestar.cpp -o "$work/check"
"$work/check" "$work/data" "$work/extra"
```

The two files contain 36,507 and 5,746 bytes, verifying 16,856 and 2,464 replies, with 9,583 and 1,603 targets. The checker retains 5, 32, 471, 1,617 and 6 positions at the five levels before accepting any additional direct commitments. For each $f$ it counts all legal ordered $(g,h)$ and checks them up to permutations preserving the two sign classes and each of $01,f,89$ as an unordered edge. The urgent column counts triggers at $g$. If $h$ triggers the rule instead, exchanging $g,h$ gives one of these checked cases. Every isomorphism used for reaching a level compares the scores and every adjacency exactly.

| $f$ | Ordered choices | Urgent | Representatives |
| --- | ---: | ---: | ---: |
| 02 | 1720 | 80 | 227 |
| 04 | 1720 | 80 | 280 |
| 23 | 1722 | 0 | 92 |
| 24 | 1722 | 0 | 299 |

To regenerate the additional transcript, compile [the generator](make_fivestar.cpp) with `-O3 -std=c++17 -DRECORD15` and set `TRANSCRIPT15` to a new uncompressed file before running it. Use that file directly as the second input to the checker.
