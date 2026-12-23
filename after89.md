# Alice wins after 18/19 in C

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use game T in [the triangle branch](responses.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778). At [the uncovered history in C](switchC.md) it is Bob's turn after

```text
34/56 35/68 06/69 16/08 18/19 89
```

**All 31 legal blue choices lose to Alice.** The following twenty-nine replies for Alice use [the adaptive red objectives](responses.md#1-adaptive-red-targets) with thresholds three and five. There is no restriction on later blue moves.

| Blue | 04 | 05 | 07 | 09 | 24 | 25 | 27 | 28 | 29 | 45 | 46 | 47 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Red | 13 | 15 | 17 | 17 | 23 | 26 | 37 | 17 | 09 | 17 | 36 | 17 |

| Blue | 48 | 49 | 57 | 58 | 59 | 78 |
| --- | --- | --- | --- | --- | --- | --- |
| Red | 39 | 39 | 15 | 15 | 15 | 07 |

| Blue | 26 | 03 | 23 | 37 | 38 | 39 | 36 | 13 | 14 | 15 | 17 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Red | 36 | 17 | 29 | 17 | 09 | 09 | 67 | 79 | 79 | 36 | 79 |

* Against **67**, Alice takes 26. The position before this red reply has exactly the colors and free edges of C 08 89 67 18 19. Exchange the two red moves and the two blue moves after 08. Thus the [earlier proof](c89.md#covering-all-31-blue-moves) applies.
* Against **79**, [39 wins uniquely](win39.md).

## One round earlier

After C 08 18 there are 33 legal blue choices. Against each of the 28 missing vertex 1, Alice plays 13 and immediately has a single target at five. Against 19 she plays 89 by the proof above. Against 13, 14 and 15 she also plays 89, with the separate checks below. This accounts for 32 of 33 replies. Only **17** remains unclassified at this point. The [full proof for sixteen](win16.md) avoids this position.

## Verification

Compile [the reader](redT.cpp) with assertions enabled and a compiler with 128-bit integer support. The following commands can take several hours.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -DLOW_RED -DEQUAL_RED redT.cpp -o "$work/red"
"$work/red" C0818198904 C0818198905 C0818198907 C0818198909 C0818198924 C0818198925 C0818198927 C0818198928 C0818198929 C0818198945 C0818198946 C0818198947 C0818198948 C0818198949 C0818198957 C0818198958 C0818198959 C0818198978
"$work/red" C0818198926 C0818198903 C0818198923 C0818198937 C0818198938 C0818198939 C0818198936 C0818198913 C0818198914 C0818198915 C0818198917
"$work/red" C081889 C081803 C081804 C081805 C081807 C081809 C081823 C081824 C081825 C081826 C081827 C081828 C081829 C081836 C081837 C081838 C081839 C081845 C081846 C081847 C081848 C081849 C081857 C081858 C081859 C081878 C081879 C081867
"$work/red" C081813 C081814
"$work/red" C081815
```

For each argument check the printed red reply and the subsequent verification line. The first command with the compiled reader verifies 387,253,413 visits and 1,392,901,358 blue replies. The second verifies 536,990,762 visits and 1,918,646,652 blue replies. The third verifies 28 immediate single goals at five. The fourth verifies the new 89 reply against 13, with 625,286,931 visits and 2,294,213,394 blue replies, then 89 against 14 with 989,121,033 more visits and 3,551,020,020 more blue replies. Its cumulative totals are 1,614,407,964 visits and 5,845,233,414 blue choices. The fifth verifies 89 against 15 with 1,082,488,973 visits and 3,830,146,417 blue replies. These counts include reuse within each run. See the [67 check](c89.md#verification) and [79 check](win39.md#verification) for the other two arguments.
