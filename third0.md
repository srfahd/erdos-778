# Repeated red contacts with leaf 0

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [third blue move](third03.md) in the marked game of [Erdős 778(iii)](https://www.erdosproblems.com/778). The prefix on the leaves is

```text
57/01 13/02 04/03
```

and Alice now plays $0u$. **Bob wins for every such $u$ except possibly 6.** The proof here does not address $u=6$. Initially the center $a$ is at three, and $a6$ remains available. It is the only free spoke. Before the displayed moves, 0 through 5 start at minus one, 6 at zero and 7 through B at one.

## The moves

Label the four interchangeable leaves 8,9,A,B in order of first use. When two new ones occur together use either order. The following instructions take priority over a finish.

1. Answer $0u$ by **06**. If Alice continues $0v$, play **26**.
2. If Alice then plays $2x$, check whether $x\ge7$ and $`x\in\{7,u,v\}`$. If so play **$6x$**. With this choice, on a further red $6y$ play **16**, or **36** if $y=1$. Here $y$ may also be the center.
3. In the other case of $2x$ play **16**, or **36** if $x=1$.
4. There is a special continuation when $`\{u,v\}=\{7,8\}`$, $x=8$ and $y=7$. After the prescribed 16, answer each successive red edge at 7 with another edge at 7, choosing the least available other endpoint. Only on the first such reply, if Alice has played 78, choose 3 instead.

At every first red departure from these instructions the [checker](third0.cpp) finds a finish. This includes all next red moves when no further instruction applies. The last rule can last at most four rounds because 7 has eight free incidences when it starts.

## The last spoke and the finish

Use [the two types of withdrawal](third7.md) with Bob next. Either take a blue edge joining two leaves and keep their sum at most minus six, or take an edge at a leaf to be kept at most minus four and set aside a disjoint pair with sum at most zero.

As before, concede a free internal edge of the pair and split the two crossings to each common free neighbor. Pair the unmatched crossings among themselves, conceding an odd leftover. Charge each as red at the surviving end. When setting aside a single low leaf as well, next split its remaining incidences with a possible concession, again charging each as red at its other end. Use [the spare rule](adaptive.md#1-a-stronger-game) for interleaving and concessions.

The center always finishes at most four. If the last spoke is still free, count it as follows.

* With 6 in the pair, it is an unmatched crossing.
* With 6 the single low leaf, include it among the remaining incidences of this leaf.
* With 6 still active, keep it as a move affecting only 6 on the reduced board.

The target for the remaining ten or nine leaves with Alice next is a ceiling of four. A maximum in the pair is covered by the pair sum, and a maximum outside is covered by a score at most minus four since all final scores are even.

## Verification

Run the checker with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 third0.cpp -o "$work/check"
"$work/check"
```

The center is numbered 12. The reader permits either endpoint of a red edge to be the first new ordinary label. With two new endpoints they must have the first two available labels. Each departure is tested by trying a blue move and the two types of withdrawal. All costs above count in testing their sums and individual targets.

The [fixed reader](replay15.cpp) verifies the target using the full state key, [fixed storage](first18.md#verification) and the pairing shortcut. Its slack is four minus the charged score. The program checks that the parity rule for an extra move gives exactly the last spoke when still present.

The first three lines count replies and cache misses through the three initial choices of $u$. Our run checked 78,104,200 replies with 7,651,560 cache misses. The remaining rows count the following 18,383 departures and those for which a pair alone was used.

| Next after | Departures | Pair alone |
| --- | ---: | ---: |
| 06 | 92 | 0 |
| 26 | 203 | 203 |
| $6x$ | 375 | 357 |
| 16 or 36 without $6x$ | 1,253 | 1,082 |
| 16 or 36 with $6x$ | 3,284 | 2,726 |
| First reply at 7 | 342 | 102 |
| Second reply at 7 | 1,548 | 1,244 |
| Third reply at 7 | 4,626 | 4,224 |
| Fourth reply at 7 | 6,660 | 6,216 |
