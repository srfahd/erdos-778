# Late 18 in the continuation after three negative neighbors

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

From [the preceding reduction](second213.md), Bob wins after
```text
13/9A 14/15 16/17 07/08 18
```
allowing prior splits of rows 0 and 1 on 9 and A. This handles the second of its two exceptions.

## The policy

If row 1 was split, name the orientation 19/1A. On 18 answer 5A if row 0 is still intact, 23 if it split 09/0A and 25 if it split 0A/09. Use the stronger withdrawal below in each case.

Otherwise take 19. If row 0 was split, choose the names before answering so it split 0A/09. Use the six stages of the [reader](late213.cpp), each named by the history after 18 beginning with 19. Record any prior split on row 0 just after that reply, since interchanging the rounds gives the same scores and free edges. The second string at each stage contains ordinary exits, each specifying a red move, a blue reply and a pair withdrawn as in [the earlier tables](fork213.md#how-to-read-the-tables). The third string lists the remaining red moves. Handle these as follows.

| History | Remaining moves |
| --- | --- |
| 19 | 09/25, 0A/59, 1A/59 all with stronger withdrawal. On 25 take 1A and continue |
| 190A09 | 25/29 with stronger withdrawal |
| 19251A | 09/0A or 29/2A up to exchanging 9 and A |
| 19251A090A | 2A/29 |
| 19251A292A | 0A/09 |
| 19251A090A2A29 | None |

In the third line both 9 and A score minus two with identical neighbors outside the pair. In the fifth line after 0A/09 exchange 9 and A and commute the two splits to reach the last line.

## Stronger withdrawal

Withdraw 0 and 1, each of which can finish at most four even if all its free edges go to Alice. As in the ordinary withdrawal, split double links, retain lone links as single moves and concede any free internal edge. On the nine survivors Bob ensures maximum at most four and minimum at most minus four by the threshold-four check, so the two withdrawn vertices cannot spoil the win. If the check uses a pair of sum at most minus six, each member still scores at most four since the other scores at least minus ten from its ten incidences.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 late213.cpp -o "$work/check"
"$work/check"
```

The [verification rules](fork213.md#verification) apply, clearing the open cache before the stronger withdrawals. One run gave 199 ordinary exits and seven stronger withdrawals with 17,424 open entries, 36,662 calls and 13,569 fixed replies.
