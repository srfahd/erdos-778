# Reducing the sixteen-vertex game to one triangle

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Update.** A [different response before withdrawal](win16.md) now gives Bob a complete win on sixteen vertices without reaching T.

**Partial result for [Erdős 778(iii)](https://www.erdosproblems.com/778).** Bob can force any loss on $K_{16}$ to have maximum degrees **9 for Alice and 8 for Bob**. In any such loss, at most three vertices have red degree nine. Under the strategy below a loss also requires one specific ten-vertex game $T$, arising from the same interruption after either one or two rounds. A win for Bob in $T$ would settle order sixteen in his favor. [The converse for a restricted class of exterior policies](lift.md) follows by forcing the removed scores to be unit scores.

In $T$ Alice moves next on $K_{10}$ minus the three edges of a triangle $abc$. The scores start at two on $a,b$ and zero everywhere else. A red edge adds one at each endpoint and a blue edge subtracts one. Alice and Bob alternate, one edge per turn. Bob needs the maximum plus the minimum to be nonpositive at the end. He can force the maximum to be at most three. He can also force the minimum to be at most minus three by a separate elementary strategy. Achieving both at once remains unresolved. The [three openings](triangle.md) now give one complete win and extend the [deadline obstruction](delay16.md) through round eleven.

## 1. The opening

Use the [four-vertex reduction](fifteen.md#1-the-comparison-and-the-opening) with a twelve-vertex clique in place of the eleven. Alice opens the clique, the marked vertex $a$ has bonus two, and all final scores are odd. Two exterior pairs have nonpositive sums. Split a pair of edges by answering on the mate. Interleaving works as in the earlier proof.

Play up to two split rounds on the star at $a$. The letters `b,d` denote the successive red neighbors and `c,e` the blue neighbors when present. After two rounds these two classes can each be permuted independently, regardless of the order in which the spokes were taken. Other letters after the used ones denote distinct untouched leaves. The third red move can also be another spoke.

| Completed rounds | Next red move | Blue reply | Set aside | Residual task |
| ---: | --- | --- | --- | --- |
| 0 | bc | ad | ad | Q |
| 1 | bd, de | bc | ac | Q |
| 1 | cd | ad | cd | Q |
| 1 | bc | de | de | T |
| 2 | bc | de | de | T |
| 2 | ce | af | ce | S |
| 2 | cf | af | cf | S |
| 2 | bd, bf, fg, af | ce | ce | C |

In each line the edge internal to the pair set aside has been played. Both edges to each remaining vertex are free or neither is. Split every free pair. Their contributions cancel at each survivor and in the removed sum. Alice plays next on the ten. The following descriptions incorporate every preplayed move and the mark bonus.

* In **Q** the removed sum is zero. Only one red edge remains. In the first line it is `bc`. In the second, the red `ab` and blue `bc` cancel at `b` and the interruption remains. In the third the two blue spokes cancel the bonus, leaving `ab`.
* In **S** the removed sum is zero. Two blue spokes cancel the bonus, leaving two red spokes and one blue on the ten.
* In **C** the removed sum is minus four, guaranteeing a score at most minus three by odd parity. Two blue spokes cancel the bonus. The remaining three red edges include two sharing a vertex. There are four graphs up to relabeling, a triangle, a path, a two-edge path with a disjoint edge, or a star.
* In **T** the removed sum is minus two. The remaining triangle has red `ab,bc` and blue `ac`, with the bonus on `a`. In the later case the spokes at `d,e` cancel. Both positions give exactly the starting scores stated above.

These reductions apply to any even order $m+6$ with $m\ge 6$ and a marked clique of size $m+2$, with the same four tasks on $m$ vertices. It suffices to win Q, S and T and impose a ceiling of three for the four C graphs. We do not have these guarantees for general $m$.

## 2. Why the bound follows

For Q and S Bob uses the [joint criterion](joint.md#1-the-two-vertices-can-share-a-target) on the ten. He chooses two vertices during play, holds their sum to at most minus four and holds every other score to at most three. The two odd scores include one at most minus three. If the maximum is in the pair, the sum itself suffices. In C he holds each of the ten scores to at most three. The removed pair already gives a minimum at most minus three and covers either endpoint if it is the maximum. The finite verifications are in Section 4.

In T, raising the starting score of $c$ to two gives exactly the triangle from C, so Bob can keep all scores at most three and the score of $c$ at most one. Every actual full score on the ten is at most its modified score. On the full board the sum of all scores is zero, since there are 120 edges shared evenly. At least one odd score is negative. In a strict loss no maximum lies in a removed pair. The only possible extrema are therefore three and minus one. Since the red degree is $(15+D_i)/2$, the maxima are nine for red and eight for blue.

If $j$ vertices have red degree nine, the numbers of vertices of red degrees nine, eight and seven are $j,8-2j,8+j$ by the degree sum. The ten modified scores in T, before the auxiliary increase at $c$, sum to four since their 42 free moves split evenly. In a loss they are all at least minus one and at least $j$ equal three. Thus $4\ge3j-(10-j)$, so $1\le j\le3$. Both members of the removed pair in the T line must have score minus one. This is a necessary profile, with no assertion of reachability.

## 3. A separate lower extreme in four attacks

Here is a general local lemma. Suppose Bob is next and six vertices of current score zero have all fifteen mutual edges free. Then Bob can obtain a vertex of score at most minus two after at most four attacks and the ensuing red replies. If all final scores are odd he can force a final score at most minus three.

Bob takes an edge $uv$ among the six. Alice cannot touch both, so rename to make $u$ untouched. If she has not touched $v$ either, choose another untouched vertex $p$ among the six. Bob takes $up$. Alice must now touch $u$ to restore its score and cannot touch $p$ or $v$ at the same time. Bob takes $pv$, giving both score minus two. Alice can repair at most one since their common edge has just been taken.

If Alice has touched $v$, at least three of the other four are still untouched. Bob takes $up$ to one of them. Alice must repair $u$. Among the other two choose one still untouched, $q$. Bob takes $pq$. Alice must repair $p$ and cannot touch either $u$ or $q$ because $up,pq$ are taken. Now $u,q$ have score minus one and $uq$ is free. Bob takes it. Again Alice cannot repair both.

From a score at most minus two at his turn, Bob takes edges incident to that vertex until none remain. He gets at least half the free incidences there. The final score is odd, so it is at most minus three. If the board fills during the argument the same bound follows by parity.

In T, the vertices other than $a,b$ start at zero and span a free clique. After the first red edge at least six of them are untouched. This proves the claimed separate lower extreme. A red move spent repairing one of these vertices can also increase a high score elsewhere. The argument does not bound that increase.

Four attacks are best possible for this local conclusion on an isolated $K_6$. Alice answers $uv$ with $vx$ for a third vertex $x$. If Bob then plays $up$, Alice takes a free edge at $u$. The only possible negative scores are minus ones at $u,p$, which are no longer adjacent in the free graph. If Bob avoids $u$, his second edge has an endpoint $w$ outside $u,v,x$ since $vx$ is taken. Alice takes $uw$, leaving at most one negative vertex. In either case Bob's third edge can create at most one score of minus two. At that vertex the first five moves have used at most four incidences, since it has exactly two more blue than red incidences. So Alice can repair it. The [local minimax check](six_attack.py) verifies both statements, allowing Alice extra moves outside the clique in the positive test.

As a consequence on a fresh $K_n$ with $n\ge8$, after the first red move Bob can force maximum blue degree at least $\lceil(n+1)/2\rceil$ by attacking six untouched vertices. For even orders the final score at the attacked vertex is at most minus three, and for odd orders it is at most minus two. This gives no upper bound on the red maximum.

## 4. Checking the finite claims

```sh
sh check16.sh
sh check16.sh extra
python3 -B six_attack.py
```

The first command suffices for the reduction and the 9–8 bound. The second checks a strengthening below. Use Python 3 and GCC or Clang with C++17 and assertions enabled. Both commands generate their own certificates in temporary storage and can take several minutes.

The [enumerator](openings16.py) checks every labeled transition with deterministic choices for Bob, accounting for the orientations of split pairs separately as in [the earlier checker](transfer.md). It checks 11,040 exterior transitions. Independently of which labels survive, the marked opening has 6,798 paths to the ten. Of these 649 reach Q, 1,485 reach S, 4,257 reach C and 407 reach T. The last count is 11 after one round and 396 after two. These are counts of paths under one policy, without probability weights.

The [generator](make16.cpp) and the [first](replay16.cpp) and [second](audit16.cpp) proof readers use the [order-fourteen format](joint.md#4-checking-the-strategy). The starting blue demands for a ceiling of three are all three on the ten. Delete each preplayed edge and credit each preplayed blue endpoint once. Q deletes red `01`. S deletes red `08,09` and blue `01`. In each, a joint target increases the sum of the two remaining demands by five upon contraction. C checks just the fixed demands for the four three-edge graphs. The two readers independently check the responses, including the second reader's explicit play in place of the deficiency-one shortcut.

| Task | Bytes in our run | Open positions | Fixed positions |
| --- | ---: | ---: | ---: |
| Q | 10,988,148 | 35,987 | 594,442 |
| S | 14,564,484 | 169,717 | 770,905 |
| Four C graphs together | 107,585,587 | 0 | 4,351,110 |

### A common bound with extra information

The `extra` run checks that in $K_{10}$ after deleting `01,02,12,03,14`, Bob can take at least three incident edges at each vertex from the remaining 40 moves alone, Alice first. Call this U. It contains the four required deletion patterns among its five deleted edges. The triangle is `01,02,12`, the star `01,02,03`, the path `03,01,14`, and a wedge with disjoint edge `03,02,14`. In each case split the other two edges and play U. This also proves the four C bounds.

In T assign $a,b,c$ to `0,1,2` and choose any two distinct outside vertices `3,4` in advance. Split `03,14`. U bounds $c$ by one because the starting score there is two below that of the all-red triangle. Moreover both endpoints of the blue edge of the split have at least four blue incidences on the original ten, counting the split edge but ignoring any preplayed blue. Thus each has score at most one. Under this strengthened strategy at most one triangle vertex and at most one of the two chosen outside vertices can have red degree nine in a loss.
