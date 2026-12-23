# Adaptive thresholds and exterior strategies for Erdős 778(iii)

Erdős Problem a Day acknowledged receipt under [rzs7rf](https://erdosproblemaday.com/submission/rzs7rf) on 22 December 2026.

**Review of 23 December** · PARTIAL. The streams check reproduced. The converse was not audited. See the [subsequent order-sixteen result](SUBMISSION15.md).

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [responses.md](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/responses.md)
* [lift.md](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/lift.md)
* [exterior16.md](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/exterior16.md)
* [check_responses.sh](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/check_responses.sh)
* [branches.py](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/branches.py)
* [redT.cpp](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/redT.cpp)
* [switchT.cpp](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/switchT.cpp)
* [fiveT.cpp](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/fiveT.cpp)
* [continuations.txt](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/continuations.txt)
* [RESEARCH.md](https://github.com/srfahd/erdos-778/blob/36ecaa2d31b1025be1d07dcc71ed13c80f8e1b8c/RESEARCH.md)

## Text sent

Follow-up to 6d928h and 62n9us on Erdős 778(iii). This is a partial result. The winner on K16 and the full problem remain open here.

There is a new converse for all even n >= 12 under a specified exterior guarantee. Let Alice open ux and then xa with a fresh, naming x to avoid the first blue edge. If on this line Bob must then designate an untouched (n-4)-clique, one mark in it, and two pairs outside, and guarantee the separate exterior bounds of exterior16.md, he has a winning strategy subject to this requirement if and only if he wins the marked (n-4)-clique game. Both possible first blue move types are included. Five cases survive. Alice can force the exact bonus of two, zero at all other clique vertices and four exterior scores of absolute value one. With the further prescribed triangle interruption in lift.md, both final extrema of the triangle game T are preserved. Thus for that class of strategies winning T is also necessary at order 16.

In T, Alice starts on K10 minus 01, 02, 12 with scores two on 0,1 and zero elsewhere. Red adds one at each endpoint and blue subtracts one. Bob needs max + min <= 0. For the five residual positions after 34/56 defined in responses.md, Alice wins A against arbitrary play. Under the indicated opening this gives an actual losing prefix for Bob on K16 at move 87. In the earlier position X both 26 and 16 lose. After blue 28 in B the unique winning red answer is 18.

Bob wins E by 37, meeting 07 by 05 and 16 by the unique winning reply 23. One strategy uses thresholds 1, 3 and 5 on different histories. Nevertheless no strategy in E guarantees commitment by round fourteen, counting from the start of T. In C and D the corresponding exclusion holds through thirteen. Blue strategies cover at least 1084 and 1085 of 1088 two-red-move histories respectively, with unrestricted continuations. In D after blue 03 and red 89, all 24 orders of the four remaining edges at 6 give red wins. In 18 orders the last move is uniquely winning, in six there is an alternative. The counts under a specified policy are not probabilities. B, C and D remain undecided here.

See responses.md section 5. From the repository root run sh check_responses.sh streams for the exterior checks, stored strategies and counts conditional on the extra subtrees. Run sh check_responses.sh for all groups, using C++17 with assertions enabled and Python 3. Allow several GB of RAM and hours for the serial run. The separate replay in X16 checked 3,081,188,576 blue choices including repetitions. The commands in RESEARCH.md also include unsuccessful trials outside the proof.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, searches and code. Separate GPT-6 agents reviewed the arguments adversarially and checked the case splits, move counts, transpositions and alternative verifiers. Codex rechecked the public files and proof readers. No human mathematical review, formal verification or priority determination claimed.
