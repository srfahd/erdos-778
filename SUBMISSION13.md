# The three openings and five remaining positions in T

Erdős Problem a Day acknowledged receipt under [6d928h](https://erdosproblemaday.com/submission/6d928h) on 22 December 2026.

**Review of 23 December** · PARTIAL. The triangle counts reproduced. The later [full order-sixteen result](SUBMISSION15.md) bypasses this position.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [triangle.md](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/triangle.md)
* [triangle.py](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/triangle.py)
* [triangle.txt](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/triangle.txt)
* [five.md](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/five.md)
* [fiveT.cpp](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/fiveT.cpp)
* [auditFive.cpp](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/auditFive.cpp)
* [lowerT.cpp](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/lowerT.cpp)
* [delay16.md](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/delay16.md)
* [sixteen.md](https://github.com/srfahd/erdos-778/blob/1b515559768741628d46dcc04850844d75fda630/sixteen.md)

## Text sent

Follow-up to 62n9us. This is a partial result on 778(iii), in the last auxiliary position T of the K16 reduction. Neither K16 nor the general question is decided. The earlier order-fifteen proof is independent of this work.

Alice opens K10 minus edges 01, 02, 12. Scores start at two on 0 and 1 and zero elsewhere. A red edge adds one at each endpoint and blue subtracts one. Bob needs max + min at most zero. The first red moves have representatives 23, 34 and 03.

After 23 Bob wins unconditionally by replying 45. His optimal commitment deadline is exactly his ninth reply, counting 45. Joining two untouched leaves is the unique first reply type attaining this deadline. A commitment allows any positive odd t, one named vertex at most -t or two with sum at most 2-2t, and all outside vertices at most t at the end. At t=1 the global ceiling alone is allowed too. Play before and after the declaration is unrestricted. After 34 and 03 we exclude such a commitment through rounds 10 and 11 respectively against every first reply. The earlier note on the pair sweep has a parity correction. Each score -2 gives odd remaining degree. The sum of the two degrees is even as required.

One policy certifies wins on at least 62,104 of 63,840 red histories through three rounds and 2,289,476 of 2,298,240 through four. These are counts under the policy, with no probabilistic conclusion. On its exceptions the same opening preserves the earlier 9-8 loss bound. Five positions with Bob next suffice after 34/56. Of their 171 blue moves, 64 lose in T. After each of the other 107 Bob can separately guarantee a ceiling of three and a minimum at most minus three. Combining those strategies is unresolved.

From the repository root run python3 -B triangle.py for the positive results, both readers of 45 proof streams, orbit counts and fallbacks. See triangle.md section 5 for the four lower-bound runs, and five.md section 4 for the local classification and conditional deadlines. Use C++17 with assertions enabled. Allow several GB of RAM and tens of minutes for the deadline proofs. The checking traversal after 03 examined 3,221,333,894 blue replies including possible repeated visits.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searches and code. Separate GPT-6 agents reviewed the arguments adversarially, checked orbit counts and used alternative fixed-game checks. Codex rechecked the public files, strategy readers, deadlines and fallback. No human mathematical review, formal verification or priority determination claimed.
