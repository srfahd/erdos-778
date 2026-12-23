# The 15 continuation after 78 and 24

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the position for 213](split19.md) Bob wins after
```text
13/9A 78/14 24/25 15/16
```
allowing prior splits of 0 and 1 on 9,A. With these splits temporarily omitted, vertices 0 and 1 both have score two and remaining neighbors 7,8,9,A. Vertices 4 and 5 both have score minus one and have all links to the other vertices of 3 through A. Neither has a free link to 0,1,2. Thus either pair can be interchanged. Also 7 and 8 are interchangeable. Carry any previous splits through the permutations.

## The fifteen stages

The first string in each stage of the [reader](close78.cpp) records the history after the displayed opening, omitting splits of 0 and 1 on 9,A. Use the second string first, skipping unavailable red moves. Its six-character entries give red, blue and an [ordinary withdrawal](fork213.md#how-to-read-the-tables) of 9 and A. None of these blue replies uses a link at 9 or A. Thus the omitted splits only remove double links and preserve the sum at 9 and A and every surviving score.

The third string lists all remaining red moves. If one of these opens a row of 0 or 1 on 9,A, split the row and stay at the same stage. Otherwise use the following rules.

* At the first stage use 07/08 or 67/27 after permuting 0,1 and 7,8 as needed. For 26/23 use [the symmetric continuation](sym78.md).
* After 0708 play 17/18. After 07081718 use 27/67 or 67/27. The second choice transposes to 672707081718.
* After 070817182767 use 26/23. Move that last round immediately after the displayed opening. Interchanging 3 and 6 there gives the fourth stage 070817182737 of [the symmetric continuation](sym78.md) with the earlier splits.
* After 6727 play 07/08 or 08/07, permuting 0 and 1 as needed. After 67270708 play 17/18. After 67270807 play 18/17.
* After 672707081718 use 37/47 or 47/57, interchanging 4 and 5 if needed. After 3747 red 57 reaches group a below. After 4757 red 37 does too, by interchanging 4 and 5 and then exchanging those last two red moves.
* After 672708071817 use 28/48, 68/48 or 48/58, interchanging 4 and 5 if needed. After 4858 red 28 or 68 transposes to 2848 or 6848 followed by red 58, by interchanging 4 and 5 and then exchanging those last two red moves.
* After 6727080718176848 red 58 reaches group b. After 6727080718172848 use 58/68 and then red 26 reaches group c.

## Three final groups

Encode the earlier splits of 0 and 1 on 9,A in ternary order starting with row 0 least significant. A digit zero means intact, one red to 9, two red to A. In group b at code 0 reply 8A and at codes 5 and 7 reply 89. In these three cases ordinarily withdraw 6 and 7.

In all other cases use the first, second or third string of `table` for groups a, b and c respectively. Read the corresponding two characters for blue, indexing from zero, then [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1.

## Verification

Run the [reader](close78.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 close78.cpp -o "$work/check"
"$work/check"
```
Use [the two earlier recursions](late213.md#verification), clearing the open cache before the stronger test. One run gave 474 ordinary withdrawals and 24 strong ones, 128,166 and 19,443 open entries, 294,486 calls and 78,339 fixed replies.
