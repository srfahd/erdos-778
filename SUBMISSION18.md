# Three interruptions, two centers and the equality case

Erdős Problem a Day acknowledged receipt under [fnhuu5](https://erdosproblemaday.com/submission/fnhuu5) on 22 December 2026.

**Review of 23 December** · PARTIAL. The listed checks passed and the reviewer read the one-interruption proof. Other all-orders arguments were not fully audited.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [three_even.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/three_even.md)
* [three_even.cpp](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/three_even.cpp)
* [two_even.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/two_even.md)
* [two_odd.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/two_odd.md)
* [starinterrupt.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/starinterrupt.md)
* [double.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/double.md)
* [double.py](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/double.py)
* [steal.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/steal.md)
* [cover.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/cover.md)
* [sameprefix.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/sameprefix.md)
* [irregular.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/irregular.md)
* [pad18.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/pad18.md)
* [even14.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/even14.md)
* [wedge.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/wedge.md)
* [reply46two.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/reply46two.md)
* [extra34.md](https://github.com/srfahd/erdos-778/blob/2393a04f756e9ce0cc62d9b2a30c9f7af3d2bb9e/extra34.md)

## Text sent

Follow-up to sdsahj on Erdős 778(iii), the maximum-degree game. This submission gives partial results for arbitrary orders, with Bob winning ties. The main new results concern interruptions of a star. They use no assumption on who wins the unrestricted game at any smaller order.

Let x be a chosen endpoint of the opening red edge. Count a red move missing x as an interruption while a free edge at x remains. Bob wins against all play with at most two interruptions for every n >= 8. For even n >= 10, he can allow three interruptions. After the star fills, Alice may play arbitrarily. For one interruption the proof is elementary for n >= 6. In even order the three-interruption argument allows one delayed leaf reply and the withdrawal of pairs having equal outside neighborhoods. A finite check retains every leaf touched by a played leaf edge and bounded numbers of other leaves. It explicitly covers the possible changes of the omitted counts. On the final leaf game the key comparison is by a permutation preserving the free board or moving a single endpoint of one missing edge.

A second theorem, double.md, lets Alice alternate between both endpoints of her first edge, arbitrarily often. For n >= 6 Bob can handle one red edge outside these two stars before all their spokes have been taken, with arbitrary play thereafter. Bob can delay a reply so that he has two consecutive blue moves on the leaves with the spoke signs already determined. In the two cases where symmetry breaks, Bob changes which two vertices he withdraws depending on who wins a smaller signed game. This is a proof by cases and needs no computation.

Separate structural results use the equality case of the one-point bound of Cambie and Provoost (arXiv:2505.03497, Proposition 1). In a clique, any fixed winning Alice strategy must allow plays in which she wins by one with a unique maximum at each of at least n-1 different vertices. Nor can that strategy guarantee that a single vertex remains a red maximizer after the first three moves, for n >= 4. See steal.md, cover.md and sameprefix.md. The irregular case and exceptions are in irregular.md.

For unrestricted play the new conditional reduction at eighteen leaves two sufficient games on ten vertices. W has two adjacent preplayed red edges and D has one preplayed red edge with a bonus of two off it. Alice moves next in each. Neither hypothesis is claimed here. The alternative table in reply46two.md uses D only for two types of eighth red move. Additional checked red branches under a different opening at sixteen are recorded in extra34.md. These do not affect the unconditional victories through seventeen.

To check the main results in a checkout of the linked revision, use Python 3.10 or later and C++17 with assertions enabled. Run python3 -B on each of starinterrupt.py, two_even.py, two_odd.py, obstruction3.py and double.py. Compile three_even.cpp with c++ -std=c++17 -O3 and run the executable. It checks 2,022,191 stored positions. For the structural results run steal.py, irregular.py and sameprefix.py. For the new reductions see pad18.md and even14.md, with sh check_even14.sh and python3 -B on pad18.py, wedge.py and reply46two.py. The optional red-branch checks in extra34.md take several hours.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate GPT-6 agents reviewed the arguments adversarially, independently checked the reductions and repeated the main computations. The extra34 red searches were audited by separate traversals and code review. No human review, formal verification or priority determination claimed.
