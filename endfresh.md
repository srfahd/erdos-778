# Fresh leaves settle the fourth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed game on thirteen](sixlow.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center $c$ of $U_4$ scores four. Four leaves score one, four score minus one and four are fresh with score zero. Only the spokes to nonfresh leaves are used.

**Bob wins $U_4$.** Take a fresh spoke. Now $c$ scores three, five leaves are negative, four positive and three fresh. Of the 69 possible red moves we already have the following.

* A spoke leads to $U_5$ [with Bob next](third07.md).
* On a red between two negatives take a fresh spoke. On one between a negative and a fresh leaf take the spoke to that fresh leaf. In either case both red endpoints now have score zero with spokes used. Withdraw them and split their edges to each common neighbor. This leaves the [marked eleven after four spoke rounds](fifteen.md#2-responding-to-an-interruption), with Alice next.
* For two positives use [the positive interruption](fourPP.md) and [its finishes](finishPP.md). For opposite signs use [the mixed interruption](fourmix.md) and [its finishes](finishmix.md).

There are $3+10+15+6+20=54$ moves here. This note proves the other 15, with one fresh and one positive endpoint or two fresh endpoints.

## The first two replies

Write the red interruption as **89**. Use 0 through 4 for the negatives, with the fresh leaves labeled as follows. All other leaves score one before the interruption.

| Case | Fresh |
| --- | --- |
| p, one fresh endpoint | 5,6,8 |
| z, two fresh endpoints | 5,8,9 |

Take **01**. As in [the positive interruption](fourPP.md#the-first-two-rounds), name 0,1 so that the next red $g$ misses 0 and choose 2 from the remaining negatives off $g$. Take **02** and write $h$ for the next red.

If both $g,h$ are spokes, take the last spoke in blue. This gives six negatives, six positives and center four before counting the leaf moves. If both endpoints of 89 are positive, use [the extra red between positives](sixplus.md#an-extra-red-edge-between-positives), which starts with 01. The extra blue 02 is harmless by the [spare move rule](adaptive.md#1-a-stronger-game), keeping it free in the simulation. Otherwise exactly one endpoint is negative. Of the two red spokes $g,h$ choose one disjoint from 89. Regard that spoke and 02 as the first round **after** 89/01 of [the fifth-round mixed interruption](mixedstart.md). This is an exact match, since the spoke was to the last fresh leaf there and Bob can choose 2 off it. In either case Alice plays next.

Until leaving the line below, keep all still free spokes available. If at most one red spoke has been used, we may at any time **set the spokes aside**. Split two free spokes and concede a third if present. Then $c$ finishes at most four. Count each of 5 through B at one before adding the leaf moves. These are simultaneous upper bounds. Use interleaving for every split and concession.

If $g,h$ both avoid 1,2 take 12 and withdraw 1,2 at sum minus six. If $h$ misses 0 and one of 3,4 is untouched, call the untouched one 4, take 04 and withdraw 0,4 at sum minus six. Both rules work with the spokes set aside by [the same four-hole proof](fourPP.md#the-first-two-rounds), also when $g$ rather than $h$ is a spoke.

If $h$ misses 0 and neither rule applies, set the spokes aside. Use the same moves and withdrawals as there. Now 5,6,7,A,B are interchangeable. Thus only eight entries need checking, up to exchanging 1,2 and 3,4 separately and reordering $g,h$.

```text
13 with 14 24 34 45 48
34 with 12 15 18
```

As before take $0w$ with $w=4$ for 24 and $w=\mathrm B$ otherwise, B untouched. Withdraw $2,w$ except in 12 where we withdraw 1,2. Leaf 0 finishes at most minus four by splitting its remaining edges. The charges for the nine remaining leaves are unchanged except that all of 5 through B count as positive. We verify the resulting games with no spokes left.

## Two contacts

This leaves $g=1x,h=0y$ with both $x,y$ in 3 through B. If they cover 3,4, name them $x=3,y=4$ and go to the [next section](#both-remaining-negatives-touched). This is the only branch still needing the free spokes.

Otherwise choose 3 off $x,y$. Set the spokes aside and take **03**, interleaving from the next move onward. For the next red among the leaves apply [the two-contact argument](fourPP.md#two-successive-contacts). The four-hole withdrawal applies unchanged. For the nine-leaf tests use the same basic requirements, one at the survivor of 1,2,3, two at 4 and three at all other leaves. The same adjustments apply. With no spokes the representatives for the extra endpoint are 4,5,8.

One case needs a further line. If $x=y$ is one endpoint of 89 and the next red among leaves also meets it, call it 8. While Alice keeps playing at 8, take the first free edge from 8 to
```text
3 2 4 5 6 7 A B
```
as in [the repeated contact at a positive leaf](finishPP.md#repeated-contact-at-a-positive-leaf). Each round restores its charged score to four. At the first subsequent red off 8 use a finish. The checker verifies this line with the spokes set aside.

## Both remaining negatives touched

Keep the spokes free and play **12**, giving the prefix
```text
89/01 13/02 04/12
```
Write $k$ for the next red. Use the specified moves as long as Alice keeps making the indicated contacts. At her first departure, including any red after the last instruction, switch immediately to a [finish](finishPP.md#finishes), with two special cases in z below.

* In p on $29$, take **09**. On a red $0v$ choose the first $w$ in 5,6 different from $v$ and play $0w$. On any further contact at 0 play $2w$.
* For other $2u$ in p choose the first $w$ in 5,6 different from $u$. In z exchange 8,9 to replace 29 by 28 and use $w=5$ for every $2u$ except 25. In both cases take **$0w$** and on any further contact at 0 play $2w$.

### The two special cases in z

For $k=34$ set the spokes aside. Take **23** and split the remaining eight edges at 2 in pairs to keep 2 at minus four. Withdraw 0,1. Their sum is minus four, with 01 already blue. Split 03 with 14 and all other crossings by their surviving endpoints. On leaves 3 through B with red holes 34 and 89 we need two blue incidences at 3 and three elsewhere. Indeed 3 pays at most one for red 13, blue 23 and possibly red 03, and 4 pays at most three for its edges to 0,1,2. The others pay at most one. This is the last nine-leaf test.

For $k=25$ keep the spokes free. The first three leaves 0,1,2 score minus two with all three mutual edges taken. Take **03**. On a red $0x$ take **23**. On a further red $2y$ all four leaves 0 through 3 score minus two and all their mutual edges have been taken.

* If $y\ne4$, play **14** and on a red at 1 take **24**. Reverse the order if $x=y$, playing **24** and on a red at 2 taking **14**.
* If $y=4$, choose the first $w$ among 6,7,A,B outside $x$. Play **$1w$**, on a red at 1 play **$0w$**, and on a red at 0 play **$2w$**.

As before use a finish on the first departure. For instance, if Alice keeps responding on the indicated leaves, 4 in the first case or $w$ in the second drops to minus two and still has its link to 3. Reversing the order in the first case helps when both $0x,2y$ have already raised the same outside leaf. The verifier checks every departure, including a red on that link. In this continuation a verified position can be used again up to permutation, transporting its entire strategy.

## Verification

Run the [nine-leaf tests](barefour.cpp) and the [reader](endfresh.cpp) on [the list of finishes](endfresh.txt), with assertions enabled and a C++17 compiler supporting unsigned 128-bit integers.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 barefour.cpp -o "$work/nine"
"$work/nine"
c++ -O3 -std=c++17 endfresh.cpp -o "$work/read"
"$work/read" < endfresh.txt
```

The first program uses [fixed ceilings](replay15.cpp) with Alice next. In order it checks the nine two-contact tests, the eight tests after the first two replies and the single test after 34. These gave 28,824,040 replies with 2,130,287 stored positions.

The second uses [the same format and finish rules](finishPP.md#verification) with four starting letters.

* e starts after 89/01 18/02 08/03 with the spokes set aside, and only the red openings at 8.
* p and z start after 89/01 13/02 04/12 with the fresh leaves specified at the start of this proof. In z omit 29 by symmetry, 34 by the nine-leaf test and 25 by the next line.
* m starts after 89/01 13/02 04/12 25 in z. Its first recorded move is blue 03.

The remaining history through the red move requiring a finish uses the smaller endpoint first and lowercase a,b,c for ten, eleven and the center. For e the center is isolated at four. In all other lines its score just before the finish is six minus the number of free spokes, as the reader verifies. Every such spoke is playable.

The tables for permutation reuse store the twelve leaf scores, twelve spoke bits and all 66 leaf-edge bits in 127 bits including a leading one. They are cleared between lines. In m the reader can reuse verified open positions before blue instructions as well as positions with a verified finish. Only 84 distinct open positions need expansion there. Every reuse is after a complete check of the representative.

| Line | Finishes visited | Records | Pair in blue | Sum retained | Further pair |
| --- | ---: | ---: | ---: | ---: | ---: |
| e | 32,864 | 243 | 202 | 6 | 226 |
| p | 6,217 | 1,644 | 736 | 8 | 1,577 |
| z | 3,322 | 492 | 201 | 9 | 466 |
| m | 4,439 | 2,070 | 971 | 56 | 1,812 |

The list has 4,449 records. Our run checked 170,956,773 fixed replies with 12,637,385 cache misses.
