# Further forced replies after 34 in the triangle

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the positions and rules for T](responses.md). The following results concern a specific earlier approach to [Erdős 778(iii)](https://www.erdosproblems.com/778). The [proof for sixteen](win16.md) works independently of these outcomes.

**In X after blue 28, red 18 is the unique winning reply.** The positive strategy for Alice passed a separate verifying traversal over 5,058,964,989 blue moves counting repeated visits. For the other 33 choices the [x28 stream](five.txt) proves a Bob win. **After 18 in X, Alice wins uniquely by taking 28.** The traversal verified 6,046,138,540 visits and 29,265,562,244 blue choices. The [x18 certificate](certificates/five/x18.xz) excludes the other 33 moves, with 2,069 replies before commitment and 7,787,613 after commitment. Both readers check the exclusion. After 03 the verified red answer is 18. The swap of 3 and 4 preserves X and fixes this reply. After 07 the verified answer is also 18. The swap of 7 and 9 preserves X and fixes 18, covering 09. After 23 the verified answer is 28. The swap of 3 and 4 fixes 28, so it wins against 24 too. After 25 the verified answer is 15. After 27 the verified answer is 18. Interchanging 7 and 9 gives the same answer against 29. After 35 the verified answer is 18, which also works after 45 by interchanging 3 and 4. After 36 and hence after 46 the answer 16 wins. Thus seventeen blue moves in X are excluded, namely 16, 26, 28, 18, 03, 04, 07, 09, 23, 24, 25, 27, 29, 35, 45, 36 and 46.

## Alice wins B

**In T after `34/56 57/68 69/26 16`, Alice wins against every blue move and all subsequent choices.** Bob has 35 moves. Use 18 on twenty-six of them. The other nine are listed here.

| Bob | Alice |
|---|---|
| 13, 14 or 17 | 06 |
| 15 | 58 |
| 18 | 28 |
| 23 | 13 |
| 24 | 14 |
| 25 | 15 |
| 27 | 17 |

In B, after any of **03, 04, 05, 06, 07, 08, 09** Alice wins with 18. After **23 or 24** she wins with 13 or 14 respectively. The swap of 3 and 4 preserves scores and available edges in B. It gives the results for 04 and 24 from those for 03 and 23. After 25, 27 and 29 the winning red replies used here are respectively 15, 17 and 18.

**After blue 18 in B, red 28 is the unique winning reply.** The red verifier checked 9,957,967,548 subsequent blue choices. The [exclusion test](offAB.cpp) for the other 33 replies applies in both directions. After 35, 36, 37, 38 and 39 the reply 18 wins, hence also after 45, 46, 47, 48 and 49 by the same symmetry. The same reply wins against 58, 59, 67, 78, 79 and 89. After 13 the verified answer is 06. Since the symmetry exchanging 3 and 4 fixes 06, it also wins against 14. After 15 Alice wins with 58. After 17 she wins with 06. After 19 she wins with 18. Together with [the win after blue 28](responses.md#2-a-and-b) this covers all 35 choices. Only the answers to 18 and 28 have been proved unique here. The result concerns a position in the auxiliary game, and leaves open the winner after 34 alone.

## After 03 in D

In D after blue 03 and red 89, [the four blue moves at vertex 6](d89.md) lose. All twenty-nine other choices also lose against unrestricted play. Alice can answer 13 by 07, 14 by 23, 15 by 05, 17 by 07, 25 by 15 and 27 by 17. She meets 18 by 38 and 19 by 39 by interchanging 8 and 9. She can answer 04 or 05 by 13. She meets 07 by 17, 28 by 18 and hence 29 by 19 by the same symmetry. She meets 08 by 18 and 09 by 19. She meets 23 or 24 by 26 and 37 by 17. She meets 38 by 18 and hence 39 by 19. After 45 Alice wins with 13 and after 47 she wins with 07. After 48 she wins with 18 and hence after 49 with 19. After 57 the winning red reply used here is 37. After 58 the verified reply is 57, which is unchanged by swapping 8 and 9 and so also works against 59. After 78 the verified reply is 37. The same swap fixes 37, so it wins against 79 as well. This gives all 33 blue moves. **In D, after blue 03 Alice wins with 89.** We do not claim uniqueness. Together with [the first exclusion](five.md#1-why-some-blue-moves-lose) this leaves ten of the original 35 moves in D. Up to exchanging 8 and 9 their representatives are 04, 05, 07, 08, 13, 23, 37 and 38.

## After 04 in D

**Alice wins with 89 after blue 04.** The prefix in T is `34/56 35/68 06/69 36/04`. The [run summary](certificates/D/D04.txt) reports the completed verifying traversal of 2,426,628,001 visits and 9,042,914,038 blue choices counting repetitions. This separate run starts at D04 and covers all 33 immediate blue responses to 89 and all further play as in the verification below. It does not test uniqueness of 89.

The exchange of 8 and 9 fixes 04. Thus D has nine remaining first moves in seven classes under this exchange, namely 05, 07, 08 or 09, 13, 23, 37, and 38 or 39.

## Reproduction

The [verifier](redT.cpp) uses the [variable red thresholds](responses.md#1-adaptive-red-targets) of three and five. It allows Alice to decide whether to aim at one vertex or a pair during play. At each position it checks a sufficient objective or follows a red reply and checks every blue choice. The last line for each case must confirm verification. A printed move during the search alone proves nothing.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 redT.cpp -o "$work/red"
"$work/red" X28
"$work/red" X18
"$work/red" X03 X07 X23 X25 X27 X35 X36
"$work/red" B18
"$work/red" B03 B05 B06 B07 B08 B09 B23 B25 B27 B29 B35 B36 B37 B38 B39 B58 B59 B67 B78 B79 B89
"$work/red" B13 B15 B17 B19
"$work/red" B28
python3 -B allB.py certificates/B/*.txt
"$work/red" D038913 D038914 D038915 D038917 D038918 D038904 D038905 D038907 D038908 D038923 D038937 D038938
"$work/red" D038925 D038927 D038928 D038924 D038945 D038947 D038948 D038957 D038958 D038978
"$work/red" D04
sh check_responses.sh streams
```

Keep assertions enabled. These commands can take several hours. In our run the group of twenty-one B checks examined 16,613,786,903 blue choices. The group B13, B15, B17 and B19 examined 39,183,035,818 blue choices, with cumulative totals of 12,638,686,751 after B13 and 27,027,523,644 after B15. B17 added 1,792,159,308 visits and 7,129,256,738 blue choices. B19 added 1,268,862,910 visits and 5,026,255,436 blue choices. Counting B18 and B28 as well, the 27 representatives in B required 67,822,238,332 blue choices, including repeat visits. The [coverage test](allB.py) reconstructs the free graph and checks all answer orbits. The command above also reads the four published [output files](certificates/B) to check the reported moves and total counts. These files are summaries of completed traversals. It does not replace the verification of deeper moves in `redT.cpp`. X03 gave 1,351,072,970 visits and 6,249,242,139 blue choices. X07 added 504,983,079 visits and 2,270,675,004 blue choices. X23 added 3,609,169,391 visits and 15,708,628,353 blue choices. X25 added 458,659,734 visits and 1,825,968,827 blue choices. X27 added 1,435,513,408 visits and 5,648,582,043 blue choices. X35 added 1,816,514,417 visits and 6,976,675,896 blue choices. X36 added 696,361,946 visits and 2,688,259,664 blue choices. The two commands starting with D0389 together examined 32,195,170,857, including 3,123,193,987 more for the last case D038978. The stream check includes the earlier exclusion in X. For the antecedents in X, B and D see [the earlier commands](responses.md#5-reproduction) and [the four spokes](d89.md).
