# More replies after 58 in the 27 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 58](join27.md). After
```text
13/9A 27/14 24/25 58/15
```
allow prior splits of rows 0 and 1 on 9 and A. Bob wins except possibly against 26/23 followed by 57, with or without an intervening split 07/08. Rows 0 or 2 may also split before 57.

The [reader](piece27.cpp) gives stages starting after the display. Use the second string first. The first nine stages use [four-character exits](twored213.md), withdrawing 9 and A and avoiding blue moves touching these vertices. Skip red moves already unavailable. The remaining nine stages use [six-character exits](fork213.md#how-to-read-the-tables), specifying the pair and including earlier splits. A direct test uses [the threshold-four test](late213.md#stronger-withdrawal) on all eleven vertices.

Apply the following instructions to the three exceptions in [the previous reduction](join27.md), continuing only on the listed exceptions in the third string at each stage. Encode splits of rows 0, 1 and 2 as in [the 24 proof](pair17.md), by ternary digits with row 0 least significant. A digit zero means intact, one means red to 9, two means red to A.

## Red 08 or 57

* After 08/45 56/35, on 57 take 46. On 59 or 5A split row 5 by taking the mate except when exactly one row has split and the new red touches the earlier blue endpoint among 9 and A. In this exception take 34. Use a direct test.
* After 57/26 16/07 exchange 5 and 6. This gives the position in [the 15 proof](round27.md#outside-the-exits-on-68) after 15/26 68/16 67/07. Indeed 25 and 26 were both blue in the new history, and the reds 58, 57, 16 become 68, 67, 15. Use that result.

## Red 26

Take 23. Split rows 0 and 2 if listed. On 07 take 08, or on 08 take 07. Write $P$ for the record of this last split, either empty, 0708 or 0807. Set aside the stated exceptions on 57.

On 28 take 35. After the listed row splits the only further exception is 45. Read the corresponding two-character answer under `moves` at the end of the reader using $P$ and the split code indexed from zero. On any entry other than `--` take that answer and apply a direct test.

The remaining codes are 0, 5 and 7. Represent 7 by 5 exchanging 9 and A, so any splits are 0A/09 and 19/1A. Use the six-character stages, recording the splits just before 28/35.

* With empty $P$ at code 0 take 34. On a listed 29 or 2A take its mate and use a direct test. Indeed moving this split to before 28/35 gives code 9 or 18, both prescribing 34.
* In all other cases take 29. This covers all red moves by exits unless $P$ is 0807.

For $P=0807$ at code 5 on 38 take 89 and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 2. At code 0 use 09/34, 38/89, 3A/59 or 89/38 and the same strong withdrawal. On 39 take 2A, then play 0A/09 or 38/8A. Only the latter has a further exception, on 0A take 5A and strongly withdraw 0 and 2.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 piece27.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](late213.md#verification), clearing the open cache before the threshold-four tests. One run gave 552 ordinary withdrawals including 259 specifying a pair, 99 direct tests and six strong withdrawals with 1,050,664 open entries, 2,186,050 calls and 138,056 fixed replies.
