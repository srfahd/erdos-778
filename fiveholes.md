# The exact five-hole threshold on ten vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

This strengthens the [four-hole lemma](paths18.md#four-holes) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Start with the edges of a ten-vertex clique except five distinct unavailable edges called holes. Alice takes the first free edge, then Bob, and they alternate until the end.

**Theorem.** Bob can obtain at least three edges at every vertex if and only if the graph of the holes has maximum degree at most three and its nonisolated part is not a diamond (two triangles sharing an edge).

This is a computer-assisted classification for a simultaneous degree condition. The original maximum-degree comparison may allow a different winning strategy.

## Necessity

With at least four holes at a vertex, Alice can take its free edges whenever possible, leaving Bob at most two of the five or fewer available there. For the diamond Alice starts with the remaining edge among the four corners and uses the [two consecutive attacks](tight.md#the-diamond-of-five-holes).

## Sufficiency

The [enumerator](fiveholes.py) grows the hole graph one edge at a time, keeping one representative per isomorphism class and discarding anything of maximum degree greater than three. Deleting any edge from a target at the next size gives a graph at the preceding size. The endpoint images can be extended over isolates, so testing all extensions of a representative suffices. The isomorphism test matches nonisolated vertices bijectively and checks every adjacency. There are 22 classes at size five, including the diamond.

* Eleven classes reduce to [the tests on 38 moves](first18.md#verification). In test $j$ the holes are 01, 03, 13, 14, 16, 45 and $j$, with Bob needing two incidences at 1 and three elsewhere. In each reduction the actual five holes are isomorphic to the seven holes of the test with two edges incident to 1 restored. Split these two moves, giving 1 the missing incidence. The enumerator prints the relabeling as a list of holes and the two edges to split.
* Two more classes are the [40-move tests](corner18.md#verification) 0407 and 0507. They already require three everywhere.
* The remaining eight classes other than the diamond use the [direct verifier](fiveholes.cpp) below.

Each split and the corresponding subgame can be played independently by answering Alice in the same part. The script checks that the classes in the three groups and the diamond are disjoint and exhaustive.

## Consequence on twelve

Suppose there are four holes on twelve vertices, counting as red, of maximum degree at most two and not forming a four-cycle. After one more red move the five holes have maximum degree at most three. They cannot form a diamond. Deleting one of its edges gives either a four-cycle or a triangle with a pendant edge, which has degree three at one vertex.

Join two still untouched vertices in blue. They exist since five edges touch at most ten vertices. Set them aside, splitting the two crossings to each other vertex. The withdrawn sum is minus two, and each other vertex gets one blue incidence plus at least three more from the theorem. Thus Bob can achieve at least four blue incidences everywhere except on a pair with nonpositive signed sum. No claim is made here about the four-cycle.

## Reproduction

Run the following with assertions enabled, Python 3.10 or later and a 64-bit C++17 compiler supporting unsigned 128-bit integers.

```sh
python3 -B fiveholes.py
sh check18.sh ten
work=$(mktemp -d)
c++ -O3 -std=c++17 six18.cpp -o "$work/six"
"$work/six"
c++ -O3 -std=c++17 fiveholes.cpp -o "$work/five"
"$work/five" 0112152324 0112153467 0104122435 0103122434 0112153446 0112344657 0112345678 0123456789
```

Read an argument as five consecutive pairs of decimal digits. The driver initializes each slack as free degree minus six. The [direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md#verification) checks every red choice until the obligations are satisfied and needs one successful reply to each. The complete position key must match for cache reuse, including between inputs. All eight results must be `verified`. One run checked 6,934,146,340 red choices in total, counting repeat visits, with 317,903,540 cache misses. The last matching case required only 40 further checks because its children can already occur in the preceding case.
