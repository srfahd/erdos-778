# A four-clique and an extra edge on ten vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](joint.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice adds one to both scores on a free edge, Bob subtracts one.
Bob wants the final maximum plus the final minimum to be nonpositive.

**Lemma.** On ten vertices let the only unavailable edges be the
six inside 0123 and the edge 04. Give score one to vertices 1 through
4 and zero to the others. With Bob next he wins by playing 05.

After 05 there are 37 free edges. Write $d$ for current score, $f$
for free degree, $b=(f+d-3)/2$. In vertex order 0 through 9 these are

```math
d=(-1,1,1,1,1,-1,0,0,0,0),\quad f=(4,6,6,6,8,8,9,9,9,9),\quad b=(0,2,2,2,3,2,3,3,3,3).
```

If Bob obtains $B_i$ further incidences at vertex $i$, its final
score is $3+2(b_i-B_i)$. A blue move lowers each of the two remaining
requirements by one, and a red move leaves them unchanged. At the
start of one of Alice's next four turns Bob specifies targets.

* For a chosen vertex he adds three to its remaining requirement.
  Meeting all requirements then gives a score at most minus three
  there and at most three elsewhere.
* For a chosen pair he adds five to the sum of their remaining
  requirements and uses a joint target, keeping every outside
  requirement. This gives a score sum at most minus four in the
  pair. One score is at most minus three by odd parity. This suffices
  for maxima outside the pair. For a maximum inside, the other score
  in the pair suffices.

Run `sh check_tenL.sh` with a C++17 compiler. The [driver](tenL.cpp)
compiles twice. The search uses [makeT.cpp](makeT.cpp), starting
before 05. The reader starts with the eight unavailable edges after
05 and the displayed scores. It uses [replayT.cpp](replayT.cpp) with
no exceptions, depth three, and [the joint-target reader](replay_joint.cpp)
for the fixed demands. As in [the proof on fourteen](joint.md), pairs
of crossings to a common neighbor can be split, guaranteeing one
incidence there and one for the joint target. An unused internal edge
can be conceded. The reader verifies each free red choice and a legal
reply until it can certify the remaining requirements, reusing only
proved states. The generator is outside the proof.

| Completed rounds after 05 | Distinct states before deciding | Single | Pair |
| --- | ---: | ---: | ---: |
| 0 | 1 | 0 | 0 |
| 1 | 5 | 0 | 0 |
| 2 | 56 | 40 | 10 |
| 3 | 74 | 23 | 51 |

The 3,590,043-byte strategy regenerated in the check gave 410 red
choices before commitment and 3,589,497 checked replies in the fixed
part, with 172,595 stored fixed states. No reservation was used. The
script also tests rejection of a partial file and trailing data.
This proves the lemma used in [the twelve-vertex game L](twelveL.md).
