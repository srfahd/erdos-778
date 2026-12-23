# Protecting a payment only at the last spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep the notation and opening of [the many-interruption theorem](doublemany.md) with $n\ge8$. Keep its first orbit condition. Its second condition can be weakened to the following one.

**Only when exactly one spoke remains free**, an ordinary interruption must not join two already marked pairs.

In particular, while at least two spokes remain free, ordinary and internal interruptions can be arbitrarily interleaved subject just to the orbit condition. An ordinary interruption may deliberately take an unpaid blue target. There is no restriction after the spokes fill.

## Paying matched pairs

Follow the same initial phase, including instant ordinary images, deferring all internal payments. Reach the same Bob turn with $k$ marked pairs, $k$ outstanding red mates, no intact spoke pairs and no internal payments yet made. From this point group the marked pairs two by two in any order, with at most one left over. For each group $aa',bb'$ reserve the two blue links of one intact orbit between them, exactly as before. Call the leftover marked pair loose, if there is one. When another internal interruption occurs, add the new marked pair, grouping it with the loose one if one exists, otherwise leaving it loose. The orbit condition ensures that each new group has an intact orbit available. Different groups never share a pair of leaves.

Pay any outstanding grouped payment on the current Bob turn if one exists. On each later promised red spoke or internal interruption, first update the groups and again pay any outstanding grouped payment if possible. Deal with ordinary interruptions as follows.

* Outside the reserved orbits, pay the ordinary image immediately. This includes an ordinary edge in the other orbit of the same two pairs. Its mirror is free.
* If Alice takes an unpaid edge of a reserved orbit, **switch that group's two blue payments to the other orbit**. It is untouched. Indeed no ordinary interruption had yet used the scheduled orbit, and an earlier ordinary interruption in the other orbit would now violate the orbit condition. Count the image of the new red edge as its ordinary blue reply. If it is unpaid, take it now. If it was already paid, retain that blue as the ordinary reply and pay one edge of the newly reserved orbit now.

These rules preserve every earlier blue payment. After a switch the new targets cannot be taken in red while a spoke remains free. In every completed ordinary round the occupied ordinary orbits not counted among the current grouped payments consist of a red edge and its blue image. Thus all future availability checks depend only on the current assignment.

## Why one late restriction suffices

Let $D$ be the number of unpaid grouped payments **plus one for the loose pair**, if any. Immediately before a Bob payment following a promised spoke or an internal interruption, there are $D$ free spokes. Indeed this holds at entry. Paying once leaves $D$ one less than the number of free spokes, and a round on an ordinary edge, even a switch, changes neither count. A red spoke reduces the number of free spokes by one, and an internal interruption increases $D$ by one. This proves the invariant.

When there is no grouped payment available, there are therefore two cases.

* With no loose pair, no spokes remain. Bob starts the leaf comparison, with all internal contributions canceled by the full blue orbits.
* With one loose pair $aa'$, exactly one spoke remains. All grouped payments are complete. Take $g=az$ in an intact orbit to any other pair as in the [one-marked-pair procedure](doublemany.md#one-marked-pair-and-captures). The pair $z,z'$ may already belong to a completed group. There has been no grouped payment between that pair and $aa'$, since $aa'$ is loose. Renewal on a capture is still possible because every pair of pairs has at most one ordinary red orbit. If the last spoke is taken, use the single-correction comparison. If a further internal edge $bb'$ is taken, use the virtual start with one debt. That debt joins $aa'$ to $bb'$ and is now protected by the late restriction. The earlier completed groups do not use any of these links since the two pairs are outside them.

In the last branch, $z,z'$ can belong to a completed group even in the two-link comparison. The displayed linked sums there use only the two free images and the scores after every completed group has canceled. Both properties still hold. A capture of a previously paid $g$ makes an ordinary orbit, so the same free-move bound applies. This proves the extension.

For a strategy-dependent variant, it suffices to prohibit only the one named debt itself during the final virtual simulation. The debt is determined at the second loose internal edge. Earlier interruptions with one remaining spoke require no late prohibition.

## Checks

Run `python3 -B lastmany.py` for the [local checks](lastmany.py) of payment switches before and after the first payment, the timing invariant and the leaf comparisons. The [three-active-pair variant](threelive.md) removes the restriction on where ordinary interruptions may hit previously marked pairs if at most two new internal edges are played at the last spoke.
