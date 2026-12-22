# The full marked star on thirteen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), the four-vertex reduction from order seventeen leads to the marked game on thirteen. Suppose Alice and Bob have taken six edges each at the marked vertex and have played no other edge there or between the leaves. **Bob wins from this position against any continuation.** This does not decide the other openings.

The center has final score two, including its bonus. Each of six leaves has score one, and each other leaf has score minus one. Alice opens the unplayed clique on twelve leaves. Call these two classes positive and negative, using their initial signs.

After her opening choose two positive leaves off her edge and join them in blue. Set these two leaves aside. Their score sum is zero. Split their two edges to each remaining leaf. There are ten leaves left, four positive and six negative, and one red edge has been played on them. Alice plays next.

* If the opening joined two positive leaves, use the ten-leaf proof K401 below.
* Otherwise, choose two negative leaves untouched by the opening. Set them aside, splitting their two edges to each survivor. The sum of their scores starts at minus two, so their unplayed internal edge can be conceded to Alice. Eight leaves remain, four positive and four negative. If the opening joined opposite signs use proof 415. For two negatives use proof 456.

Each split contributes zero to the removed sum and to the relevant survivor in either orientation. Use the [spare-move argument](adaptive.md#1-a-stronger-game) for interleaving and to concede a move. Every removed pair passes the comparison by itself.

The three proofs use the [order-fifteen checker](replay15.cpp) and its [verification rules](fifteen.md#4-checking-the-finite-proof). K401 tracks only the ten leaves. It guarantees a witness or a pair with threshold two or four, so the center also meets the threshold. In particular with ten vertices this checker forbids an early finish by the comparison alone. In 415 and 456 an additional isolated vertex of score two represents the center explicitly. The adaptive replies and commitments cover all red choices, with no restriction on later play by Alice.

| Proof | Uncompressed bytes | Open replies | Targets |
| --- | ---: | ---: | ---: |
| K401 | 36,507 | 16,856 | 9,583 |
| 415 | 86,140 | 39,683 | 21,331 |
| 456 | 24,919 | 12,076 | 5,757 |

Run `sh check_stars17.sh` to verify the stored proofs with C++17, Python 3, assertions enabled, and gzip. The readers [for ten leaves](check_k12.cpp) and [for eight leaves](replay_preload.cpp) run without the search programs. To rebuild with [the first generator](make_k12.cpp) and [the second](make_preload.cpp), run `sh check_stars17.sh build`. The same command checks the [additional star positions](high17.md) on eleven. This can take several minutes.
