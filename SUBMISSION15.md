# Unconditional win on sixteen vertices and sharp star bounds

Erdős Problem a Day acknowledged receipt under [bqfyx6](https://erdosproblemaday.com/submission/bqfyx6) on 22 December 2026.

**Review of 23 December** · VERIFIED. The reviewer checked the reduction, the enumeration, the main reader and all groups of `sh check16.sh win`. The two readers rejected truncation, appended data and two tested byte changes in the Q certificate. A further change was accepted with the same counts, consistent with an equivalent choice. The Linux linker issue in the auxiliary `redT.cpp` is separate from the order-sixteen proof.

**Portability update.** [The auxiliary program](redT.cpp) now allocates its three largest inherited tables dynamically. An x86-64 Linux cross-link that previously failed with an out-of-range relocation succeeds with the default code model. The executable was tested natively on macOS with GCC 13.4 and Apple Clang 21. The Linux executable was linked only.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [win16.md](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/win16.md)
* [check16.sh](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/check16.sh)
* [path16.py](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/path16.py)
* [openings16.py](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/openings16.py)
* [make16.cpp](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/make16.cpp)
* [replay16.cpp](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/replay16.cpp)
* [audit16.cpp](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/audit16.cpp)
* [joint.md](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/joint.md)
* [spokes8.md](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/spokes8.md)
* [star.md](https://github.com/srfahd/erdos-778/blob/be860ca03fa8c510ba23d5cc3903595408206e00/star.md)

## Text sent

Follow-up to 62n9us, 6d928h and rzs7rf on Erdős 778(iii). This is a partial result for the full question. Bob wins unconditionally on K16, extending the range in this repository to every order from 4 to 16. The all-orders question remains open here.

More strongly, Bob wins P12. On the twelve-vertex clique Alice plays first. Red adds one at each endpoint and blue subtracts one. Add two to the signed score at a vertex a designated in advance. Bob can guarantee max + min <= 0 even with this bonus. The four-vertex transfer gives the ordinary game on sixteen vertices.

The new strategy changes the answer to an interruption before the earlier triangle T is reached. After one or two split rounds at a, let Alice take bc between a red neighbor b and a blue neighbor c. Bob takes cd, where d is fresh after one round and is the other red neighbor after two rounds. He delays withdrawing vertices. A further red move, or two in one case, now leads to a known game or one of seven new tasks on ten vertices. Four have a single red edge with signed adjustments of plus two and minus two. In all seven Bob can choose a pair during play, bound its sum by minus four and hold every other score to at most three. Odd parity gives the required comparison. This avoids T altogether, so the proof does not require the winner of the 34 or 03 opening in T.

The proof is in win16.md. From the repository root run sh check16.sh win with Python 3, gzip and a C++17 compiler supporting 128-bit integers. Keep assertions enabled. The script checks 11,040 exterior transitions and 36,025 paths in the marked game, replays the marked eight-vertex certificate and generates and checks every required ten-vertex strategy with two readers. Allow several GB of RAM and tens of minutes in serial. The default run without win checks only the previous reduction.

Separately, in T after 34/56 and red 05, we classify all 40,320 orders of the eight remaining edges at 6 with unrestricted subsequent play. Bob wins in 9,792 orders. Alice can force a red win if Bob insists on staying at 6 until that star is exhausted. See spokes8.md and run python3 -B spokes8.py.

The supplementary note star.md proves an exact restriction for every marked order N. Suppose Alice plays only at the mark for t rounds. Bob then sets aside disjoint pairs, guaranteeing simultaneously a nonpositive final sum on each and an exterior adjustment at the mark at most two including its bonus. His later play may be arbitrary. The maximum possible number of pairs is min(t, floor((N-1+t)/4), N-1-t), over openings in which Bob allows these t rounds. If he chooses when to declare his pairs within the rounds Alice can force, the minimum core size is N-2 floor((3N-2)/8). The construction can be tested with python3 -B star.py. These bounds concern the reduction. The game in general remains unresolved.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searches and code. Separate GPT-6 agents reviewed the opening, all withdrawals, seven new roots, proof readers and combined proof adversarially. Codex reproduced all required tasks from public repository archives. No human mathematical review, formal verification or priority determination claimed.
