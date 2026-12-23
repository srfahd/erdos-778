# One active row when two fresh leaves remain

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Work in [the third star stage](lowstar.md) $R_3$ for [Erdős 778(iii)](https://www.erdosproblems.com/778). The center is 0, the positive leaves are $1,2,3$ with 12 red, the negatives are $4$ through $8$, and the fresh leaves are $u,v$. Let Alice take $f$ in the core of nine vertices $0$ through $8$. The cases here are $13,14,34$ up to symmetry. **Take $uv$ in blue.**

**Result.** In 334 Bob now wins against 42 of the 44 next red choices, with no restriction thereafter. The remaining two are 13 and 23, equivalent by symmetry. A single move in the core also answers certain row attacks in 313 and 314.

The [complete proof for 334](tree334.md) now covers the remaining two choices.

A row is the pair of links from a core vertex to $u,v$. Use the following table to designate active rows. Ignore any earlier openings of other rows, replying by the mate. On the first move in an active row or in the core the table specifies the cases covered. After such a move and the indicated blue answer all later play is unrestricted.

| Case | Active rows | Red core moves covered |
| --- | --- | --- |
| 313 | 4 through 8 | None by this table |
| 314 | 3 through 8 | All missing 1 and 2 |
| 334 | 1 through 8 | All except 13 and 23 |

Name an opening of a row $i$ by $ii$ and a core move by $ij$ with $i<j$. Let $z$ be the first of $5,6,7$ distinct from both $i$ and $j$.

* In 313 play $1z$.
* In 314 play 13 if $i=3$, otherwise $1z$.
* In 334 play $3z$ if $i=3$. Play 23 if $i=2$, and 13 otherwise.

Continue to split all other rows. If Alice opened row $i$, add one to its score and keep its remaining link as a single free move there. The score sum on $u,v$ is at most zero, since it starts at minus two and at most one row can be wholly red. Thus we can play on the core alone using [interleaving](adaptive.md#1-a-stronger-game), with the single if present.

## If the center row was opened first in 334

The table gives 24 covered red core moves and 16 covered red openings at leaves. If Alice plays either spoke at 0, take the other. The table still covers the same 40 moves if one is chosen next. It remains to handle the two exceptional moves **after the spoke split**.

Suppose Alice plays 13, interchanging 1 and 2 for 23. Take 15 blue. Now withdraw **6 and 7**, two negative leaves untouched except at the center. Split their two edges to every other leaf and concede their internal edge to red. The sum on the two is at most zero. Relabel the two originally fresh leaves as 7 and 8 with 7 positive, moving the original 8 to 6. The surviving board has the center at two, positive spokes $1,2,3,7$, negative spokes $4,5,6,8$, red $12,34,13$ and blue $78,15$. Alice moves next in the reduction. The concession uses the [spare move rule](adaptive.md#1-a-stronger-game).

## Verification

Run the [checker](freshrow.cpp) with assertions enabled in the repository root.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 freshrow.cpp -o "$work/check"
"$work/check"
```

All reduced starts are on nine vertices with even final scores. A free single is detected by the opposite parity of the current score and the remaining ordinary degree. The open recursion accepts a state if even giving all remaining moves red suffices, if a [single or joint target](joint.md#3-operations-used-in-the-certificate) at two or four passes the [fixed-margin reader](replay15.cpp), or if every legal red move has a verified blue response. A joint target has ceiling $2-2t$ on the sum, with any free internal edge conceded to red or paired with a crossing as in the earlier proof. The code only tries these targets at current maximum at most $t$. This restriction and rejecting open scores above four can lose candidate strategies. They cannot certify a false win.

The cache uses the full open key of the margin reader in a separate table. A quick test of blue responses considers already proved wins and immediate stopping criteria. Failed quick tests may still be searched recursively. A positive entry is recorded only on a successful stop or after all red moves have passed.

The three rows of the table give $5+0$, $6+15$ and $8+24$ starts respectively, followed by the separate continuation after the spoke split. One run gave 811,996 open cache entries and 574,542 fixed replies, including branches explored while trying blue moves.
