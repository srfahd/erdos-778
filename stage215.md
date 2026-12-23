# A positive leaf to a fresh leaf at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** Bob wins after 17 in [the second star stage](reduce19.md). He plays 56. This proof is independent of the case starting with 13.

Use the [seventeen representatives](early213.md#responses-after-1756) of the 46 possible red moves. A direct reply means playing a blue edge and enforcing the comparison at threshold four. Use the following final choices, replacing earlier provisional transfers.

* After 07, 08, 23, 27, 28, 37 or 38 take 45. Every next red move has a direct reply. After 78 or 89 take 35, transferring to the direct lines 19 and 17 respectively in [the fresh case](leaves256.md).
* On 18 take 45. Except on 15 use a direct reply. On 15 take 13 and use [the eight histories](next215.md#after-1845-and-red-15).
* Use [35/46](row35.md) for both 35 and its equivalent 34/45.
* On 25, 57 or 58 take 36. Reply directly if red misses 6. If it hits 6 take 46 and then use a direct reply by [the second table](next215.md#moves-meeting-6), except on 46 itself. On 46 take [23 or 13](row46.md) after 25 or 57 respectively, and [16](two215.md) after 58.
* On 15 take 16 and use the rule below. On 13 take [16](row13.md), transferring to this same rule when needed.

## After 15/16

Reply directly if red misses 6. Let $X$ stand for any of 26, 67, 68, 69 and 6A. For the last three exchange labels within 8 through A.

* On $X$ take 36. Again use direct replies to moves missing 6. For a move meeting 6 other than 46 take 46 and then use a direct reply. On 46 itself take 13, using [26](two215.md), [67](row67.md) or [68](row68.md) as appropriate.
* On 36 take 46, with 46 treated by symmetry. Use a direct reply to moves missing 6. The other moves are precisely the choices of $X$. Take **14**. Exchanging 3 and 4 and commuting the red moves yields the preceding line $X$/36 46/13.

The direct tests are in the [first](early213.cpp) and [second](next215.cpp) readers. The [link audit](audit215.py) independently enumerates the orbits and checks the transfers by comparing scores and free edges. Use `sh check19.sh stage215` and `sh check19.sh fresh` with assertions enabled.
