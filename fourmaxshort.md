# Direct check for nonpositive row sum

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [transfer by four](fourmax.md) and its notation. Here only exterior scores matter. Label the four exterior vertices $0,1,2,3$. Pair the free crossings with a common exterior endpoint, leaving one singleton at each vertex with an odd number of free crossings. Write $i$ for such a singleton and $ij$ for the internal edge $ij$.

If $\ell=1$, then $k=s-1$ and the only occupied internal edge is red, say 23. The two other exterior vertices each have at most one red crossing, and the number of blue crossings equals the number of red crossings. Up to exchanges within $01$ and $23$ this gives the first five score vectors below. If $\ell=2$ then $s=2$, with red 01 and 23 and one exterior blue move. By symmetry this is a crossing at 0 or the edge 02, giving the last two rows. These exhaust $q\le0$ since $s+\ell\le4$, $k\le s-1$.

Alice starts with the first move in her column and answers either move of a slash-separated pair with the other. The table covers all remaining moves, in addition to the crossings already paired.

| Occupied internal | $d$ | Even $m$ | Odd $m$ |
| --- | --- | --- | --- |
| 23 | $(0,0,1,1)$ | 01 02/03 12/13 | 0 01/1 02/03 12/13 2/3 |
| 23 | $(-1,1,1,1)$ | 01 0/02 03/1 12/13 | 01 02/03 12/13 2/3 |
| 23 | $(1,1,-1,1)$ | 01 0/03 02/12 1/13 | 02 01/12 03/2 13/3 |
| 23 | $(1,0,0,1)$ | 01 0/13 02/03 12/2 | 01 02/12 03/1 13/3 |
| 23 | $(1,1,0,0)$ | 01 0/1 02/12 03/13 2/3 | 01 02/12 03/13 |
| 01,23 | $(0,1,1,1)$ | 0 02/03 12/13 | 02 03/1 12/13 2/3 |
| 01,23,02 | $(0,1,0,1)$ | 03 12/13 | 03 0/1 12/13 2/3 |

In each case add one at every endpoint of the opening, then add the difference of the incidence vectors in each split in either sign. Every outcome gives $F>0$. Run `python3 -B fourmaxshort.py` for the [check](fourmaxshort.py) of the moves and all orientations.
