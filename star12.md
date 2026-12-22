# Arbitrary three red edges on twelve vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed comparison for [Erdős 778(iii)](https://www.erdosproblems.com/778), with a red edge contributing one at each endpoint and a blue edge contributing minus one.

**Lemma.** On $K_{12}$ with three edges already red, Alice next, Bob can select a pair during play so that its final sum is nonpositive and every vertex outside it has final score at most three. This suffices for a larger position whenever an earlier pair has sum at most minus four and the scores in that pair are odd, with all other withdrawn pairs having nonpositive sums.

If the four red edges after Alice's move have maximum degree at most three, take a blue edge joining two untouched vertices and split their crossings. Each of the remaining ten receives a blue incidence from these splits and three more by the [four-hole classification](paths18.md). This gives signed score at most three. The statement extends that reduction to a first set of three holes that may itself form a star.

Suppose then that the four red edges all meet at a center. Play one other spoke in blue, naming its leaf 0, and split the six remaining spokes into three pairs. This fixes the center score at three. The external scores on the eleven leaves are bounded by one, except at 0 where the bound is minus one.

When Alice first plays between leaves, select two leaves other than 0 and off that edge. Take the edge joining them and split their crossings to all nine other leaves. The selected pair has final sum at most $1+1-2=0$. Each crossing split cancels at the other leaf. On the nine, at each leaf the final score is bounded by its external score plus eight less twice the number of blue edges there within the nine. Thus Bob needs three such blue edges everywhere except at 0 where two suffice. The red edge is either 12 or 01 up to relabeling, and Alice plays next on the other 35 edges.

Use [the direct verification](tenof12.md#direct-verification) with [this driver](star12.cpp). Run on a 64-bit platform with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 star12.cpp -o "$work/star"
"$work/star"
```

Both cases must print `verified`. They checked 7,780,216 replies cumulatively with 399,141 cache misses. As usual Bob answers in the component of Alice's move. The [spare rule](adaptive.md#1-a-stronger-game) applies if a component ends with a red move.

## Application to a marked fourteen

In [the marked opening](win16.md#2-stopping-at-the-interrupted-star) with fourteen in place of twelve, use two red-blue spoke rounds on four different leaves. If the next red edge avoids both blue leaves, join those leaves in blue and withdraw them. Their sum is minus four, and the crossings to each other leaf can be split. The mark is two, precisely the number of remaining red spokes, so the twelve surviving scores are those of three red edges. The lemma covers all these cases, including a third red spoke. The other kinds of interruptions are outside this conclusion.
