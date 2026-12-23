# A fixed number of centres cannot suffice in the sequential column game

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

This is an obstruction to a particular two-copy proof of Erdős 778(iii).
It concerns the following auxiliary game, with no assertion that its Red
player has a strategy in the original game.

Take an even number of labels with integer scores of the same parity.
In each column Red starts and the players alternately claim previously
unclaimed labels of that column until all labels have been claimed.
A Red claim adds one to the score and a Blue claim subtracts one. A new
column makes every label available again. At column boundaries the total
score is invariant and the common parity flips.

Partition the labels into two nonempty classes $A,B$ and write $M_C,m_C$
for the largest and smallest scores in class $C$, and $F_C=M_C+m_C$.
The test for Blue fails if any of the following hold.

* $F_A\ge2$ and $F_B\ge2$.
* $F_A\ge2$ and $M_A+m_B\ge4$.
* $F_B\ge2$ and $M_B+m_A\ge4$.

Here is how this test arises from the [two-copy comparison](columnlimit.md). Use one class of centers per copy and a column for each pair of corresponding leaves. Each column receives equally many claims of each color, so the two scores of a leaf add to zero if exterior moves have opposite colors. In fact nonpositive sums would suffice. If both copies win strictly in red, their maxima cannot both be on leaves. Otherwise the two corresponding leaves in the other copies would make the sum of the two comparisons nonpositive. If both maxima are on centers the first condition holds. If a maximum is on a center in $A$ and on a leaf in the other copy, the latter maximum is at least $2-m_B$. Its corresponding leaf in the first copy has score at most $m_B-2$, so $M_A+m_B\ge4$. This gives the second condition. The third follows by exchanging the copies.

**Theorem.** From every such starting vector of total score four, Red
can force failure of the test after every sufficiently large number of
columns. The strategy needs no advance notice of the final column.

In particular, take two copies of $K_k$, with one initial red edge in each.
Fill the remaining internal edges, in any alternating order starting with
Blue across the two copies. This leaves total score four and all scores
of parity $k-1$. There are finitely many possible initial vectors for
each fixed $k\ge2$. Taking the largest required number of columns proves
that the proposed rule of finishing the interiors first and then playing
one complete column at a time fails for every fixed $k$ and all sufficiently
large numbers of leaves.

## A bounded waiting rule

On any even number $d$ of labels, Red can keep all the scores bounded
forever. In each column Red always takes a still free label of smallest
score at the start of the column. If the starting absolute values are at
most $C$, let $S_i$ be the sum of the $i$ smallest current scores. Then
```math
S_i\ge -Ci-d i(d-i)\qquad(0\le i\le d).
```
This holds initially, and the endpoints are invariant. If the scores in
places $i$ and $i+1$ differ, they differ by at least two, so no strict
inversion across the cut is possible during a column. Red takes at least
half of the first $i$ labels, rounding up, so $S_i$ cannot decrease. At
a tie, $S_i=(S_{i-1}+S_{i+1})/2$, and the two neighbouring lower bounds
give slack $d$ over the stated lower bound. The sum of any $i$ entries
drops by at most $i\le d$ in one column. This proves the invariant. The
bound at $i=1$ and the fixed total bound all the scores on both sides.

## An oriented target

Allow empty classes for this lemma. Write $x_v$ for a score, $m$ for
the global minimum and use the label itself for its current score in sums
when unambiguous. For every positive total, Red can eventually force a
label $y$ with one of these properties.

1. $y\in B$ and $y+v\ge2$ for every label $v$.
2. $y\in A$, $y+v\ge2$ for every $v\in A$, and $y+v\ge4$ for every
   $v\in B$.

Either property is permanent if Red takes its witness first in each
subsequent column. Taking all labels in one class gives the ungrouped
consequence $\max_v x_v + m\ge2$.

We prove the lemma by induction on the even number $N$ of labels. For
two labels in one class the sum is already at least two. For two
singletons, claim the label in $B$ first until it is at least as large
as the other label. If $B$ is empty for a larger $N$, we may move the
entire set into $B$ without changing the target.

For $N\ge4$ and $B$ nonempty set $U=M_B+m$. If $U\ge2$ we are done.
Otherwise $U\le0$. Use a secondary induction on $-U/2$, breaking ties
by preferring states where all global minima lie in $A$. Thus an
increase in $U$, or a move at unchanged $U$ from some minimum in $B$
to no minimum in $B$, is sufficient progress.

Take a largest label $p$ of $B$ first in each column. Then $U$ cannot
decrease. Whenever multiple labels attain the minimum, ensure Red takes
at least one such label. This is possible on Red's second pick if $p$
was not one of them. At unchanged $U$ the minimum must fall by one and
its set of labels strictly shrinks. We may thus assume a unique minimum
$q$, distinct from $p$ since otherwise the next column increases $U$.

Keep taking $p$ first. Blue must reply with $q$ or Red takes $q$ second
and increases $U$ by at least two, by the parity gap to the other labels.
As long as Blue complies the pair stays distinct with $p+q=U$, $p$
still largest in $B$ and $q$ the unique minimum. On the other $N-2$
labels Red has the first move and can use the bounded waiting rule.
Thus we can separate $p$ upwards and $q$ downwards as far as necessary,
with the remaining scores in a finite set.

Now reverse the order. Red takes $q$ first and Blue must take $p$ or
Red takes $p$ second, again increasing $U$ while $q$ is the unique
minimum. Under these replies the other labels have positive total
$\sum_v x_v-U$ and Red starts on them in every column. Use the induction
hypothesis there to obtain a witness $y$. This takes uniformly bounded
time over the finite set of possible starting vectors for these labels.
Choose the initial separation so large that throughout these columns
$q$ stays uniquely smallest and, at the end, $y+q<2$ and $p+y\ge4$.
This is possible since each score changes by at most one per column.

Continue to take $q$ first and, after Blue takes $p$, take $y$ first
on the remaining labels. The sum $y+q$ increases by two until exactly
two, and $p+y$ stays fixed. Up to that moment $q$ remains the unique
minimum since all other labels except $p$ have score at least $2-y$,
and $p\ge4-y$. We stop at equality, when $p\ge q+2$.

If $y\in B$ it is now a witness on the whole board. If $y\in A$ and
$q\in A$ the same conclusion holds. It remains to consider $y\in A$
and $q\in B$. Then $q$ is the only minimum in $B$, with every other
label of $B$ at least $q+2$.

Take $q$ first. If Blue does not take $y$, take $y$ second, obtaining
the second witness property since the minimum of $B$ rises by one.
If Blue takes $y$, take $p$ second. Now $M_B+m\ge U$, since $p$ rises
by one and the global minimum falls by at most one. Equality requires
that all minima now lie in $A$, since every label of $B$ has score at
least the old $q+1$. This gives the promised secondary progress. In
particular the earlier state with this $U$ had a minimum in $B$, since
$q$ was selected from that set during the initial shrinking of minima.
This finishes the induction.

All finite-time forcings here have a uniform time bound for a fixed
initial vector. Equivalently, if the finitely branching tree before
success had arbitrarily long paths it would have an infinite path.

## Proof of the theorem

Use the ungrouped consequence to reach $M+m\ge2$ for the global maximum
and minimum. If the sum is at least four, keep taking a global maximum
first. This preserves a failing test by the second or third condition.
Otherwise choose a global maximum $p$ and take it first in successive
columns, shrinking the set of minima as in the lemma. Either $M+m$
reaches four or a unique minimum $q$ remains, with $p+q=2$.

Rename the classes so that $p\in A$. If $q\in A$, then $p+m_B\ge4$,
and taking $p$ first forever suffices. Suppose $q\in B$. Separate the
two labels and then reverse their order exactly as in the lemma. Failure
to give the required first Blue reply while $q$ is uniquely smallest
lets Red take both $p,q$, giving $M+m\ge4$ permanently. The remaining
labels have total two, so use the oriented lemma on them with the
inherited classes to obtain a witness $y$.

Before proceeding to equality, use at most $N$ additional columns to
ensure at most one remaining label $v$ has $y+v=2$. Keep taking $y$
first on the remaining labels and, when there is more than one such $v$,
take one of them as well if $y$ itself is not one. This is possible on
the second pick of the remaining game since at most one has been taken
by Blue. Each sum $y+v$ is nondecreasing and the number of equalities
strictly decreases whenever it exceeds one. Allow for these extra
columns in choosing the initial separation.

Continue with $q$ first, Blue $p$, then Red $y$, until $y+q=2$ as
before. Then $p=y$ in score and $p\ge q+2$, since $p+y\ge4$ by
the separation requirement in the lemma. Every label has score at least $q$.
If $y\in A$, then $q$ is the unique minimum of $B$. Take $q$ first and
one of the two distinct labels $p,y$ second. This gives a label in $A$
whose sum with every label in $A$ is at least two and with every label
in $B$ at least four. Keep taking this label first forever.

If $y\in B$ and $m_A>q$, then $y+m_A\ge4$ and $y+m_B\ge2$, and
taking $y$ first forever suffices. Finally if $y\in B$ and $m_A=q$,
then $q$ is the unique minimum of $B$ by the extra step eliminating
ties. The first failure condition already holds. Red takes $p$ first.
If Blue does not take $q$, Red takes it second and obtains the permanent
second failure condition. If Blue takes $q$, Red takes $y$ second,
preserving $p+q=y+q=2$, the lower bound $q$ on all labels, and uniqueness
of the minimum $q$ within $B$. This rule can be repeated indefinitely.

The two-label case, where both classes are singletons, is immediate
since the sum of the two labels is four. Thus no invocation on zero
remaining labels is required.

## Small independent checks

Run `python3 obstruction.py` without disabling assertions. The script
enumerates all common-parity vectors up to permutations within each
class, allowing all class sizes. It tests positive totals in the lemma
and total four with nonempty classes in the theorem. It checks each
target by minimax at the indicated common horizon, using no opening
restrictions. For the lemma an already attained witness can be kept
forever. For the theorem the failure test is evaluated only at the
terminal column. These finite checks are not needed for the proof.

| Labels | Absolute bound | Lemma vectors | Columns | Theorem vectors | Columns |
|---:|---:|---:|---:|---:|---:|
| 2 | 4 | 36 | 3 | 5 | 0 |
| 4 | 4 | 454 | 8 | 90 | 4 |
| 6 | 2 | 230 | 12 | 58 | 7 |
