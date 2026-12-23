# Completing the 26 branch after 27 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 26](other26.md). Bob wins after
```text
13/9A 27/14 24/25 26/23
```
and red 57 with or without an earlier 07/08, allowing previous splits of rows 0, 1 and 2 on 9 and A. This completes the 26 branch.

Use the six stages of the [reader](last26.cpp), recording moves after the displayed opening and omitting prior row splits. The second string gives ordinary withdrawals of 9 and A as in [the earlier tables](twored213.md), avoiding blue moves touching these vertices. Skip red moves already unavailable. The third string lists all red moves outside those exits.

Take 28 on 57. Split row 2 if listed. Without 07/08 the remaining possibility is red 07. Answer with 08 and record this split before 57/28. Then play 17/18 78/37 or 78/37 17/18. These give the same board, recorded in the first order.

* On 47 compare the scores of 9 and A. If equal take 79, otherwise take 67. Then [strongly withdraw](late213.md#stronger-withdrawal) 0 and 2.
* On 38 take 47. The only remaining move outside the exits is 15. Interchange the reds 15 and 57. Reordering the earlier 07/08 then gives 15/28 07/08 17/18 78/37 38/47 followed by red 57, [already covered](other26.md#the-policy) for every status of the earlier row splits.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last26.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the stronger tests. One run gave 194 ordinary withdrawals and 27 strong withdrawals with 76,341 open entries, 116,304 calls and 58,827 fixed replies.
