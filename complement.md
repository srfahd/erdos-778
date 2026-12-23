# Complementary plays can be disconnected

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778) with $n=4q+2$ and $q\ge1$. Suppose Alice opens $xy$. There are an even number of moves left. Now Blue plays first on the remaining board $H$, with Red replying. For a fixed strategy of Red let $C$ be its possible final red sets in $H$. Put
```math
 D=\{A\in C:H\setminus A\in C\}.
```
We identify $H$ with its edge set.

The [one-edge simulation](steal.md) gives complementary outcomes. Equivalently, on any even set of moves, feed a first blue move into one copy of the red strategy and feed its reply as blue into the other copy. Keep sending red replies to the opposite copy. If the second copy selects the initial spare, the two boards are synchronized. Start again with any remaining move. This gives a member of $D$.

**Motivation.** If the strategy wins after $xy$, take any complementary pair in $C$. Write $z$ for red minus blue on $H$ in one play, so the two full signed vectors are $\mathbf1_{xy}+z$ and $\mathbf1_{xy}-z$. For both to win, the maximum and minimum of $z$ must each be increased by one on adding the opening to $z$, and likewise to $-z$. Indeed each comparison can increase by at most two and both must reach at least two. Thus $\max z+\min z=0$. All maximizers and minimizers of $z$ are in $x,y$. The leaf degrees in $H$ are odd so $z$ is nonconstant. Consequently
```math
 z_x=-z_y,\qquad |z_x|\ge2,
```
using the even degree at $x$. If $D$ were connected by single exchanges, a path from $A$ to its complement would contain $z_x=0$. A single exchange changes $z_x$ by at most two.

## An exact test with interchangeable moves

Write $m=n-2$. Each leaf $i$ gives one column with entries $x_i=xi$ and $y_i=yi$. Partition the edges between leaves into classes. Enlarge $C$ by all simultaneous permutations of the columns, exchange of the two rows, and arbitrary permutations of moves within each exterior class. Define $D$ using this enlarged family.

**Theorem.** Red can arrange for **every** member of $D$ to give a strict win in the degree game after adding the opening $xy$ if and only if some exterior class has odd size. In that case Red can even ensure
```math
 z_x=-z_y,\qquad |z_x|=m
```
on all of $D$. Thus $D$ can be disconnected under single exchanges even after the enlargement.

This assertion is about the plays whose complements also occur. It gives no guarantee for other plays. Furthermore, in the actual game permuting a column generally requires relabeling its leaf in the exterior graph as well. The enlarged family need not consist of winning plays even if the original family does.

## Even classes

If every class is even, Blue pairs the moves within each class and within each row separately. To split every pair while playing first, open any pair. Answer every new pair opened by Red with its mate. If Red takes the mate of the outstanding blue, open another untouched pair if any.

Red therefore takes exactly half of each row and each class. There are equally many all-red and all-blue columns, and the two types of split column occur equally often. Complementation preserves the counts of all four column types and all exterior class counts. A permutation of columns and separate permutations within classes thus realize the complement. This supplies a member of $D$ with $z_x=z_y=0$.

## Construction

Take one odd class $I$ and let $J$ be the union of the other classes. Both have odd size since $m$ is divisible by four. Pick one move $e$ in $I$ and one $f$ in $J$. Divide the remaining moves into pairs within $I$ and within $J$ and split them by answering either edge with its mate. Focus on the remaining $2m+2$ moves. Seek this terminal condition.

* Red takes both $e,f$, or
* Red takes only $e$ of these two and every column splits, or
* Red takes only $f$ of these two and there is a red double column or a whole red row.

On a first blue move $f$, take $e$ and split all columns. If Blue instead starts in a column, take $e$ immediately. Pair the other entry of that column with $f$ and split all other columns. Either Red gets both designated edges or the columns all split.

On a first blue move $e$, take $f$, arrange all columns in one cycle and pair $x_i$ with $y_{i+1}$ in cyclic order. Split these new pairs. There are exactly $m$ red column entries. Unless a red double appears, each column has one red entry. Then the color of $x_i$ equals the color of $x_{i+1}$ for every column of the cycle. Red takes the same row throughout.

## What survives enlargement

The resulting outcomes lie in an invariant family. Red has either a strict majority of all exterior moves or exactly half. In the latter case the following conditions hold.

* With a red majority in $I$, every column splits.
* With a red majority in $J$, at least one column has two red entries or a whole row is red.

Indeed after the prescribed pairings Red has a majority in $I$ exactly when Red has $e$, and similarly for $J$ and $f$. Arbitrary permutations within classes preserve these majorities. Row exchange and column permutations preserve the two column conditions. Each class must be preserved individually.

Complementary outcomes in this family have exactly half the exterior moves each, with opposite majorities in $I$. One of the two outcomes therefore splits every column and so does its complement. The other condition now forces a whole red row. Thus the center scores before the opening are $m,-m$ in some order. Every leaf gets zero from the two spokes, so its score is between $1-m$ and $m-1$. Adding the opening gives maximum $m+1$ and minimum $1-m$. This proves the theorem.

Even distinguishing the exterior edges incident to one particular leaf gives an odd class of size $m-1$. Permutations that move this class are not included.

## Check

Run `python3 -B complement.py` with Python 3.10 or later. This checks the [odd-class construction](complement.py) after setting aside the exterior pairs. For eight columns it covers 185,794,560 possible orders of Blue's choices by caching 118,099 states. Of the 1,536 distinct red outcomes, four have complements among those outcomes. The proof does not depend on these counts.
