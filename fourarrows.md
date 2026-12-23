# Allowing both links of a column in one order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [three-line rule](threelines.md) at the [ten-move comparison](tenmoves.md). Keep both the two-center and odd single-center versions with the same hypotheses up to the stop. In an untouched block at the loose pair write the chosen line first, transposing the square if necessary.
```text
0 1
2 3
```

**Extension.** While the last spoke is free Alice can take both links of the first row. She can now also take both links in either column if she takes the lower one first. She still cannot take both links of the lower row. No other moves are restricted in this phase.

Thus in the actual game the four forbidden ordered pairs of red links are 02, 13, 23 and 32. For example, 02 means 0 then 2, whether or not they are consecutive. In common labels the lists of forbidden orders are

| Copy | Forbidden orders |
| --- | --- |
| I | 02, 13, 23, 32 |
| II | 31, 20, 10, 01 |

The second list applies the partner involution to the first.

## Local policy

Use exactly the [three-line policy](threelines.md#one-change-of-response), choosing the **least** untouched type in I whenever renewing the outstanding blue before any spoke. In particular open I0 and keep the exception of playing II0 if the first two local red choices are I1 and II3 in either order. The exception still leaves a forbidden link, I3 after I1 or II1 after II3. The rule on an early spoke only used the fact that the remaining types after closing the single copy are untouched. It also works without change.

## Why a spoke is still forced

After a third red link before either spoke, it suffices to find a forbidden link among the two free links. This is automatic in the exception. Otherwise assume both free links are legal for Red. There have been three blue and three red moves, all on links.

1. **II1 is blue.** Indeed II0 is either red or free since I0 was opened in blue and the exception has not occurred. If II0 is red, II1 is neither red nor legal. If II0 is free and legal, II1 cannot be red. Nor can II0 and II1 be the two free links, since for both to be legal II2 and II3 must be blue. This would leave all of I1, I2 and I3 red, which is impossible. The blue II1 must have copied I1 among the first two red moves, as all fresh blue openings are in I.
2. **I3 is blue.** It cannot still be free given red I1. If red, it must have preceded I1, so that both I3 and I1 had blue copies in II. Together with I0 these are all three blue moves. But I2 can then be neither free nor red, since I2 and I3 cannot both be red in either order.
3. **I3 cannot be blue either.** The three blue moves are now I0, II1 and I3. If I3 copied II3, the first two red moves were I1 and II3, the exception. If I3 opened a fresh type, type 2 was still untouched then. Indeed the only blue replies before that opening were I0 and possibly II1, and the red move causing renewal took II0. The priority would never open 3 ahead of 2.

This contradiction proves that one link is forbidden. Blue leaves it free, forcing a red spoke, and takes the last link to force the other spoke red. As before all three red link types are distinct. The [same schedule and score comparison](tenmoves.md#3-scheduling-two-complete-plays) complete the proof.

## Check

Run `python3 -B fourarrows.py`. The [test](fourarrows.py) follows 1,476 local histories, reaching 72 early spoke decisions and 44 decisions after three red links without a spoke. Both orders of the exception occur. The proof does not rely on the enumeration.
