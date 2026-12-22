# Why waiting for the score certificate to finish can be too late

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the same exterior opening](profiles.md#1-playing-the-exterior-first) of the order-fourteen degree game and the unchanged [score-bound strategy](cap.md) on the core $P_{10}$. Bob wants $\max D_i+\min D_i\le0$, where $D$ includes the bonus of two at vertex zero. All results in this note are conditional on the specified history.

**Theorem.** Following the replies of the cap certificate until all demands are met or covered by reservations, then changing to an unrestricted strategy, cannot guarantee Bob a win. In the example below, changing a single reply immediately before the demands disappear allows a winning continuation.

Use the original labels and the scan order of the verifier. Play the following twelve rounds in the core, each displayed as red/blue.

```text
10/70  20/30  21/40  31/51  32/82  41/61
42/92  65/52  75/71  76/60  85/53  96/64
```

Alice next plays 43. Of twenty available replies, the eleven on the first line leave Bob a winning strategy and the nine on the second leave Alice a winning strategy, with unrestricted play thereafter.

```text
Bob     54 80 84 86 87 90 93 94 95 97 98
Alice   50 62 63 72 73 74 81 83 91
```

After $96/64$ there is one unit of demand left at each of 3, 4, 7, 8 and 9. The cap certificate prescribes **73** after 43. This satisfies 3 and 7, and the reduction covers the other three by reservations. This is a genuine success for the score bound but allows Alice to force a strict win in the degree comparison. For instance, **54** in place of 73 avoids this outcome if Bob follows a winning continuation. That continuation need only guarantee the comparison.

**Checking the history.** Run `sh check_turn.sh`. The optional trace mode in [the cap verifier](replay_cap.cpp) follows the usual depth-first traversal until it reaches the token sequence specified by [turn.py](turn.py) at a leaf with no active demand. This particular path uses only ordinary graph edges, so no choice of the identity of a single is required. The program tests the path down the tree before allowing a match. Its replies occur at the following one-based offsets in the uncompressed cap certificate.

```text
1 2 3 4 5 6 7 32696 34582 34593 34624 34639 34641
```

Trace mode checks the relevant prefix only. Run `sh check_cap.sh` for the full cap proof.

**Checking all continuations.** The script `check_turn.sh` enumerates the twenty legal replies from the history and generates the required winners. [The comparison verifier](replay_switch.cpp) checks the [strategy file](certificates/degree/P10.turn.gz) by the [inductive procedure for both colors](profiles.md#5-checking-the-finite-claims). It accepted 1,428,477 distinct non-leaves, 1,019,841 chosen moves and 888,364 stopping leaves. To regenerate with GCC or Clang, use

```sh
work=$(mktemp -d)
python3 -B turn.py > "$work/roots"
c++ -O3 -std=c++17 make_switch.cpp -o "$work/generate"
c++ -O3 -std=c++17 replay_switch.cpp -o "$work/check"
"$work/generate" "$work/data" turn < "$work/roots"
"$work/check" "$work/data" turn < "$work/roots"
```
