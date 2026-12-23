# Completing the mixed interruption at the fourth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position with red 48](fourmix.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $c$ has score three, leaves 0 through 4 start at minus one, leaves 5,6,7 are fresh and 8 through B start at one. Only the spokes to the fresh leaves are free.

**Bob wins this interruption.** Here are the two branches left in the preceding proof.

## A third negative touched

The two reds after 48 are incident to 1 and 0, with at least one of their other endpoints equal to 3. Take **12**. As all three edges of 012 are now blue, exchange 0 and 1 if necessary, giving the position after
```text
48/01 13/02 0x/12
```
with $x$ in 3 through B. Up to permutation of 5,6,7 and of 9,A,B use $x=3,4,5,8,9$. The scores of 0,1,2 are now $-2,-2,-3$. Write $k$ for the next red.

### If $k$ misses 2

Use the [same board of nine leaves and three spokes](fourmix.md#verification) on $`W=\{3,\ldots,\mathrm B\}`$ and $c$. This time **increase the requirement at 3 to three**. The resulting demands are three at every leaf of $W$ except two at 4, and one at $c$. The first verification below allows red 48 and any one further red edge on this board.

Let $T$ consist of the leaves of $W$ reached by a red edge from 0,1. Thus $T$ contains 3 and $x$, possibly equal, and at most one more leaf from $k$. Take **$2t$**, choosing $t\in T$ outside 3 if possible. Split the eight remaining edges at 2 in pairs, keeping 2 at minus four. At each leaf of $W$ this costs at most one, with a saving of two at $t$.

Withdraw 0,1. Split their two crossings to each common free neighbor. At each member of $T$, charge the crossings from 0,1 as two red incidences, even if one of them will be blue. Thus the total additional cost from 0,1,2 exceeds one only on $`T\setminus\{t\}`$ and is at most three there. The increased demand at 3 covers that leaf.

* If $|T|\le2$, pair the unmatched crossings and concede any last one. The sum on 0,1 was at most minus three after $k$, so finishes nonpositive. There is at most one red besides 48 on the board, namely $k$ if it belongs to the board. Concede another edge if necessary to reach two.
* If $|T|=3$, write $z$ for the third member besides $3,t$. Each member has one unmatched crossing. Split those at $3,t$ with each other. Split the one at $z$ with **a free edge $zv$ inside $W$**, kept out of the board as its second red hole. Such an edge exists because $k$ is a crossing. This last split costs at most one in the sum on 0,1. At $z$ it provides a saving of two against the charge for two red edges, exactly covering the excess there.

Interleave the splits and the game on the board with Alice next. Bob keeps all surviving scores at most four. The score of 2 covers a maximum there or on the board, and the sum on 0,1 covers a maximum in that pair.

### If $k=2y$

Use these instructions, switching to a [finish](finishPP.md#finishes) at the first departure, including any red after the last instruction.

* If $x=y=8$, take **18**. On a red $1z$, choose the first $w$ in 5,6,7 other than $z$ and take $1w$. On any further red at 1 take $0w$.
* Otherwise choose the first $w$ in 5,6,7 outside $x,y$. If $y=8$ take $2w$ and on any red at 2 take $0w$. For every other $y$ take $0w$ and on any red at 0 take $2w$.

## Repeated contact at 8

On the second branch the prefix is
```text
48/01 18/02 08/03
```
and the next red meets 8. While Alice plays at 8, take the first available edge from 8 to
```text
3 2 5 6 7 9 A B
```
There are eight free edges at 8 initially. Each such round restores its score to four. At the first subsequent red off 8 switch to a finish.

## Verification

Run the [increased-demand test](boostmix.cpp) and the [reader](finishmix.cpp) on [the list of finishes](finishmix.txt). Keep assertions enabled and use a C++17 compiler supporting unsigned 128-bit integers.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 boostmix.cpp -o "$work/boost"
"$work/boost"
c++ -O3 -std=c++17 finishmix.cpp -o "$work/check"
"$work/check" < finishmix.txt
```

The first program verifies all twelve types of additional holes up to permutation of 5,6,7 and of 9,A,B, exactly as in [the earlier checker](fourmix.cpp) with the changed demand at 3. It checked 93,383,919 fixed replies with 5,109,602 cache misses.

The second checks all red moves after each displayed prefix, counting the 270 cases of $k$ missing 2 separately as covered above. Its [finish rules and format](finishPP.md#verification) are those of the positive interruption. A first-branch history starts with the two labels of $0x$, a second-branch history with e. The remaining characters are the edges played after the corresponding displayed prefix, smaller endpoint first. As before all free spokes remain playable at $c$. The reader skips a record only for a position already verified up to permutation. The center score at each departure is six minus the number of free spokes.

| Departure | Histories | Records | Pair in blue | Sum retained | Further pair |
| --- | ---: | ---: | ---: | ---: | ---: |
| After 18 | 54 | 16 | 0 | 0 | 6 |
| First move to $w$ | 2,754 | 775 | 0 | 3 | 739 |
| Second move to $w$ | 20,167 | 2,160 | 1,206 | 19 | 1,904 |
| One round at 8 | 440 | 73 | 46 | 1 | 69 |
| Two rounds at 8 | 2,640 | 137 | 126 | 0 | 135 |
| Three rounds at 8 | 10,560 | 194 | 183 | 0 | 191 |
| Four rounds at 8 | 21,120 | 128 | 126 | 0 | 122 |

The list has 3,483 records. The [fixed recursion](replay15.cpp) in this run checked 56,811,089 replies with 4,217,954 misses on the first branch and 56,991,692 replies with 4,233,175 misses in total.
