# Why two simultaneous marks on nine can be too much

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed maximum-degree comparison of [Erdős 778(iii)](https://www.erdosproblems.com/778). On nine vertices add two to the signed score at each of two specified vertices. Alice plays first on the untouched clique.

**Proposition.** Alice wins. In fact she guarantees a maximum of at least four and a minimum of at least minus two.

## Proof

Label the marks 0 and 1 and take 01. There are two types of blue reply, according to whether the blue edge meets this red one.

* After blue 02, take 12. Alice can now ensure a score of at least four at 1 and at least minus two elsewhere.
* After blue 23, take 12. There are 33 possible next blue moves. After 1i with i at least three, take 0i and designate 0. Otherwise take 13 and designate 1. In each case Alice can ensure a score of at least four at the designated vertex and at least minus two elsewhere.

The [computation](double9.cpp) checks these 34 fixed claims with [the direct demand solver](audit_cases.cpp). After Alice has made her last displayed move, use the excess of each current score over the corresponding floor as slack. Bob moves next and decreases slack by one at both endpoints. Alice replies and increases both by one. Thus this is exactly [the fixed game](strategy15.md#5-reproduction-and-checks) with colors reversed. The solver checks every blue choice unless the demands have already been discharged by its simplifications. In one run this took 335,249 fixed states and 6,310,664 blue moves with a successful red response.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 double9.cpp -o "$work/check"
"$work/check"
```

Leave assertions enabled.

## An application at order seventeen

From the [line with 15/45](after15.md) consider the following possible history.

```text
01/02 13/14 03/23 15/45 16/12 06/56 07/05 78/79
```

Suppose Bob now withdraws 79, 02, 34 and 56 in this order, splitting both edges to each common free neighbor still present at each withdrawal. In addition suppose he splits 09 with 89, 25 with 26 and 34 with 35. Alice wins against this policy even with unrestricted play on the remaining nine. There is no conclusion about other withdrawals or the unrestricted position.

To see this, Alice plays all the splits first. On the three additional splits she takes 89, 25 and 35. The scores on vertices 0 through 9 immediately before the withdrawals were

```text
2 2 -3 1 -2 -2 1 1 1 -1
```

The numbers of common free neighbors at the four steps are 13, 9, 9 and 8. In these splits Alice takes an edge at the first vertex of the corresponding pair 6, 3, 3 and 4 times respectively. The other red choices go to the second vertex. For each of these splits the neighbor receives zero. The final scores on the four withdrawn pairs in order are therefore (0,0), (−2,0), (−2,0), (0,0). The remaining nine form an untouched clique, with a bonus of two at each of 1 and 8 and zero elsewhere. Alice plays first. The proposition gives a maximum at least four and a minimum at least minus two on the full board.
