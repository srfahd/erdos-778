# The sharp lower limit for the core-first obstruction

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

The obstruction of [Section 4](corefirst.md#4-an-obstruction-to-using-the-core-comparison-alone) already holds on four leaves. Follow the same spoke strategy, starting the two rows outside the prescribed blue opening $b$ before the two rows on its endpoints. When Bob always takes the mate, Alice still gets the entire star at $x$. Otherwise use $u,v$ for the rows doubled in red and blue respectively.

* If $b$ is different from $uv$, put the other two leaves $r,s$ in an order so that the red path $r,u,v,s$ avoids $b$. The two orders have only $uv$ in common. Its scores are one at $u,v$ and minus one elsewhere. The leaf scores after the spokes have maximum three and minimum minus one.
* If $b=uv$, Bob's first deviation was necessarily on the third row. The first two rows each gave Alice the spoke at $x$. Of the final two rows she owns both spokes of one and neither of the other, so the center scores are three and minus one. Put a red path $u,r,v,s$ in the core. It avoids $b$ and has scores minus one at $u,s$ and one at $r,v$. The spoke adjustments again leave each leaf at one or minus one.

Both paths are compatible with the core comparison and give Alice a strict win. The path chosen is a possible completion as in Section 4.

On three leaves Bob can guarantee success for every favorable core completion after the prescribed blue opening $b=uv$. Write $r$ for the third leaf. The core red edge is either $ur$ or $vr$, so $c_r=0$ and $c_u+c_v=-2$. Split $xu$ with $xv$, $yu$ with $yv$, and the two spokes at $r$ together. The final leaf scores at $u,v$ are even and sum to minus two, so at least one is at most minus two. The other leaf has score zero and both centers have scores at most two. The signed comparison follows. With two leaves the blue opening already fills the core.

The [check](corefour.py) runs with `python3 -B corefour.py`. It covers 630 schedules on four leaves over all six blue openings and 48 orientation and core choices on three leaves over all three openings.
