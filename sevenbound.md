# A restriction on the remaining mixed interruption

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after Bob's sixth blue spoke](sixplus.md). Suppose Alice now joins a positive leaf to a negative leaf. Consider the policy that concedes the last spoke and thus allows the center to finish at four. On the twelve leaves Bob moves first with all edges free except one red edge 56. Before counting this edge, leaves 0 through 5 have score minus one and leaves 6 through 11 have score one.

**For every designated seven leaves Alice can keep their final scores at least minus two.** Thus when conceding the last spoke in the sense of playing this reduced game, Bob cannot guarantee the comparison by requiring one of seven prescribed leaves to reach minus four, even if he may wait until the end to decide which one. In particular he cannot require a pair among those seven of sum at most minus six. Unrestricted play remains a different question.

## Verification

Consider a set of seven and ignore all moves avoiding the set. Each crossing counts only at its endpoint in the set. Protecting the floor of minus two with Alice second is equivalent to [a fixed demand test](fifteen.md#3-what-constitutes-a-winning-continuation) with the colors interchanged. The slack at each protected vertex of current score $d$ is $2+d$. Each blue incidence spends one and each red incidence gains one. Pair off crossing moves at a vertex up to a possible single. Interleave the projected strategy with these pairs. Moves outside both tasks permit a spare red move, which can only help the floors.

The [reader](sevenbound.cpp) tries every seven-element subset, builds the induced free graph, checks the parity of singles and uses the [direct fixed recursion](replay15.cpp) without the Hall shortcut. Keep assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 sevenbound.cpp -o "$work/check"
"$work/check"
```

All 792 choices pass. In our run there were 562,293 checked replies and 31,795 stored states.
