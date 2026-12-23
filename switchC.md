# Changing the blue response after 89 in C

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [position C of the triangle game](responses.md#3-c-d-and-e) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The position is reached by 34/56 35/68 06/69 16 and Bob is next. As in the previous policy, take 08.

**After red 89, play 18. Bob wins from here against every continuation.** In contrast, the [earlier response 67](c89.md) loses to 18. The switch leaves one ordered pair of red moves outside the blue proof, among $34\cdot32=1088$. That pair is red 18 followed, after blue 19, by red 89. At that point [all replies lose](after89.md), including [79 against 39](win39.md). Thus a winning strategy through 08 would have to change the answer to 18.

The root stream covers 26 fifth red moves. Of the eight exceptions, the continuations after 36, 58, 78, 28, 38 and 48 already cover every sixth red move. Use the same stream and continuations after 18, with the single exception 89. Replace the old subtree after 89 in its entirety. This also covers the former gaps at the sixth red moves 18, 26 and 36.

## Verification

Run the earlier streams and continuations for their coverage, then use the [variable-threshold checker](switchT.cpp) on the new subtree. In the last command an argument of four digits specifies both the red move and a prescribed blue reply.

```sh
sh check_responses.sh streams continuations
work=$(mktemp -d)
c++ -O3 -std=c++17 -DCHOOSE_REPLY -DFLEX_BLUE switchT.cpp -o "$work/switch"
"$work/switch" --after "34 56 35 68 06 69 16 08" 8918
```

The verifier examined 3,440,930 red choices after 89/18. It used the ceiling one 135 times. For thresholds one, three and five the counts of single and joint goals were respectively (0, 448), (392240, 389354) and (3570, 452). Only the verifying traversal determines acceptance. See [the criteria](responses.md#letting-bob-change-his-target-after-23).
