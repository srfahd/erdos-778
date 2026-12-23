# After the positive interruption in the high-center stars

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win17.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The [one-round reduction](oneround.md) leads to $U_1$. The [high-center argument](high17.md) leaves two interruptions joining positive leaves, at $k=2,3$ on eleven vertices.

[The full strategy](win19.md) now answers all interruptions below.

**Initial reduction.** Respond to such an interruption with a fresh blue spoke. The center now has score two. Call this $R_k$. There are $k$ positive leaves, $k+2$ negative leaves and $8-2k$ fresh leaves. Each positive or negative leaf has its spoke occupied, contributing one or minus one respectively. The only other occupied edge is the red edge joining two positives, giving those two score two.

In $R_2$ this covers 22 of 48 next red moves and reduces four others to $R_3$. In $R_3$ it covers 22 of 46. No restriction is needed on later play after a covered move.

* On a red spoke take a fresh blue spoke. This gives $R_3$ from $R_2$. From $R_3$ this finishes the spokes at score two on the center, leaving [K401](split17.md) on ten leaves with the same four positive and six negative signs before counting the red edge. Alice moves next and the thresholds in K401 cover the center.
* On two negatives take a fresh blue spoke. On a negative and a fresh leaf take the spoke to that fresh leaf. In both cases withdraw the endpoints of Alice's move. Each now has score zero, their common edge is occupied and both have used only the center among the survivors. Split the two crossings to each other surviving leaf by [interleaving](win17.md#1-scores-and-interleaving). This withdrawal occurs **after another red and blue move** beyond the immediate plans in [the obstruction](withdraw17.md).

The resulting game $G_k$ on nine vertices has center score one, $k$ positives, $k+1$ negatives and $7-2k$ fresh leaves, with the same spoke convention and the same additional red edge between two positives. Alice moves next. Bob wins both games by the verification below.

Write $p$ for either endpoint of the interruption, $r$ for the third positive when present, $n$ for a negative and $t$ for a fresh leaf. Thus the remaining cases are $pn,pt,tt$ and, at stage three only, $pr,rn,rt$.

## Verification

Run the [enumeration](lowstar.py) and [independent reader](replay_lowstar.cpp) in the repository root with assertions enabled and a C++17 compiler supporting unsigned 128-bit integers. The reader uses [the order-fifteen checker](replay15.cpp) and its [verification rules](fifteen.md#4-checking-the-finite-proof). At each open choice this checks every legal red move until a justified terminal bound or threshold commitment. The latter is verified by direct recursion.

```sh
python3 -B lowstar.py
work=$(mktemp -d)
c++ -O3 -std=c++17 replay_lowstar.cpp -o "$work/read"
for k in 2 3
do
    gzip -dc "certificates/split17/G$k.gz" > "$work/data"
    "$work/read" "$k" "$work/data"
done
```

| Game | Bytes | Open replies | Targets | Fixed replies |
| --- | ---: | ---: | ---: | ---: |
| G2 | 212,278 | 93,724 | 55,967 | 1,445,861 |
| G3 | 70,161 | 30,720 | 18,582 | 421,497 |

To regenerate an uncompressed file with the [generator](make_lowstar.cpp), compile with `-O3 -std=c++17 -DRECORD15` and give the executable the corresponding argument 2 or 3, setting `TRANSCRIPT15` to the desired path. Read the resulting file directly without decompressing it.
