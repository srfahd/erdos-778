# Three forbidden lines at the last spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep either opening, the order bounds and the payment phase of [the ten-move argument](tenmoves.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The partner map on the leaves is $p$. A block consists of the four links between two nonsingleton partner pairs, arranged in a square. A line is a row or column of this square.

**Extension.** Keep the orbit condition up to the stop in Section 1 of that proof. With a loose pair $A$ and one promised spoke $S$, suppose all four links to some other nonsingleton pair $Z$ are free. In that block name any one line. While $S$ remains free the sole restriction is that Alice may not take both links of any of the **other three lines** in red. Outside this block her remaining moves are unrestricted, even before $S$ is taken. There is no restriction anywhere after $S$.

If there is no loose pair use signed symmetry as before. If no such untouched block exists, the protected payment in Section 1 suffices. In that case it is enough to protect the single reserved edge until $S$ is taken.

## The two paths

Label the links so the named line is the first row in the array
```text
0 1
2 3
```
Transposing the array first is allowed. As in [the scheduling argument](tenmoves.md#3-scheduling-two-complete-plays), play two copies I and II and use common coordinates, applying $p$ to II. This exchanges $0,3$ and $1,2$. Thus the allowed pairs of red link types while the corresponding spoke is free form **different** paths in the two copies.

| Copy | Allowed pairs | Path |
| --- | --- | --- |
| I | 03, 12, 01 | 3–0–1–2 |
| II | 03, 12, 23 | 0–3–2–1 |

Use the same ten local moves in total. Blue starts. Either player may choose either copy at each turn. We will force both spokes red, three link types split between the colors, and the last type blue twice.

## One change of response

Open with blue I0. Before the first spoke or third red link, answer each red link by the other copy of its type if free. If that mate was already blue, open **any untouched type in I**. Normally this leaves exactly one type with a single blue, in I, and the remaining types split or untouched.

Make one exception. If the first two red moves are I1 and II3 in either order, take II0 instead of copying the second red move.

* If I1 came first then II1 is already blue, leaving I3 forbidden by red I1.
* If II3 came first then I3 is already blue, leaving II1 forbidden by red II3.

Type 2 is untouched in either case. Thus until a spoke is taken the one remaining copy of a partly occupied type cannot be red. In all cases the first three red links before a spoke, if reached, have distinct types.

If a spoke is taken before the third red link, close the partly occupied type in blue. In the exceptional case this splits the second red type, since type 0 is blue twice already. Normally it makes the outstanding blue type blue twice. Only untouched link types and one spoke remain. Answer a red link with its other copy. When the second spoke is red, if moves remain, open an untouched type in blue. Again copy a red link or open a fresh type if its mate was already blue. The final move is red and all these types split.

## Forcing a spoke

Suppose instead the third red link comes first. Two links and both spokes remain across the two copies. We show that at least one of the two links is forbidden to Red. In the exception this is the forbidden copy just identified. Otherwise the copy with two red links cannot take a third since its path contains no triangle. If the third red move completed the outstanding blue type, the two remaining links are one in each copy and this suffices.

In the only other case the two remaining links include the free copy in II of the outstanding blue type. If both were legal in red they would therefore both lie in II. Copy II would have one red link, at an internal vertex of its path to have two available neighbors. In particular II0 cannot have been red. Hence the initial blue I0 is still the outstanding blue and one of the two free links is II0. Its only neighbor is II3, forcing red II3 and the other free link II2.

Thus II1 was blue and I1 was red. The third red move was I2 since its copy II2 is free. The first two were I1 and II3, precisely the exception already handled. This contradiction proves that a forbidden link exists.

Take a link in blue leaving a forbidden link. Red must take a spoke. Take the last link in blue, forcing the other spoke red. The three red link types are distinct, proving the claim. [Linking the plays and comparing the scores](tenmoves.md#3-scheduling-two-complete-plays) now gives the extension, including the same end-of-play and center arguments.

## Check

Run `python3 -B threelines.py`. The [test](threelines.py) checks the policy along 1,602 local histories including both orders of the exception. It reaches 92 decisions with an early spoke and 40 decisions just after a third red link with neither spoke taken. The proof does not depend on these counts.
