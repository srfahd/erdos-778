# The 68 continuation after 47

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](split19.md) after the following exact history, without any extra splits.
```text
13/9A 78/14 47/07 18/15 28/58 25/26 68/5A
```
Bob wins.

## Five stages

The first string in each stage of the [reader](last59.cpp) gives the history after the displayed opening. Use the second string first. Its six-character entries give red, blue and an [ordinary withdrawal](fork213.md#how-to-read-the-tables) of 9 and A. The third string lists the remaining red moves exactly.

At the first stage use the following rules.

* On 35, 57 or 59 answer 1A and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1.
* On 56 answer 2A and ordinarily withdraw 2 and 5.
* On 45 answer 59.

After 4559 answer 35 or 57 by 56, or answer 56 by 35. This leaves only one free edge at 5. If Alice takes it next, answer 69 in the first two cases and 39 in the third. For clarity the three endings from the displayed opening are
```text
45/59 35/56 57/69
45/59 57/56 35/69
45/59 56/35 57/39
```
Use a direct test on eleven vertices after each of these endings, requiring maximum at most four and minimum at most minus four.

## Verification

Run the [reader](last59.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last59.cpp -o "$work/check"
"$work/check"
```
Use [the earlier recursions](late213.md#verification) with `cap213` for direct tests and strong withdrawals. Clear the open cache between groups. One run gave 146 ordinary withdrawals, three direct tests and three strong withdrawals, respectively 73,063, 30 and 238,616 open entries. There were 621,516 calls and 44,678 fixed replies in total.
