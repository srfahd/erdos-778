# Erdős 778 · The one-against-two clique game

Fahd AfwAllah · Partial results for review · 21 December 2026

**Bob wins for every order from 8 through 41, from 57 through 71, and from 87 onwards.** Combining these results with the [known wins on 4 through 7](https://erdosproblemaday.com/report/778) leaves 30 orders outside the proofs here, namely **42–56 and 72–86**.

In the second game of [Erdős problem 778](https://www.erdosproblems.com/778), Alice colors one edge red, then Bob colors two edges blue. Bob needs a strictly larger final clique. These notes concern this question only. Neither of the other games is treated.

## Results and dependencies

| Note | What it proves | Verification |
| --- | --- | --- |
| [Original opening](proof.md) | 8–20, extending the [certificates for 8 and 9](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed) | [check.py](check.py) |
| [Six-clique opening](extension.md) | 21–40 by shifting with prescribed support, then 41 by an extra turn | [six.py](six.py), [extra.py](extra.py) |
| [Nested blue stars](stars.md) | All orders from 136 onwards by a hand proof, plus two shorter intervals | [stars.py](stars.py) checks the arithmetic |
| [Finite refinements](refine.md) | 57–71 and every order from 87 onwards, using the star argument | [refine.py](refine.py) |

[Didin and Pimenov](https://zenodo.org/records/21813052) previously proved the result for sufficiently large orders. The star proof combines an explicit attack on shrinking boards with greedy defense elsewhere. The refinement keeps track of the first two vertices to leave each potential red clique. The six-clique opening is independent of the star argument.

See the [research log](RESEARCH.md) for prior work, restrictions of the methods and unresolved cases. The [first submission](SUBMISSION.md) covered 8–20. The [follow-up submission](SUBMISSION2.md) consists of the six-clique opening, the nested stars proof and the finite refinements.

## Reproduce the results

Use Python 3.10 or later in this directory. The programs need only the standard library. They use exact arithmetic.

```sh
python3 -B check.py
python3 -B six.py
python3 -B extra.py
python3 -B stars.py
python3 -B refine.py
python3 -B boundaries.py
```

The first five scripts check the proof computations. The [last script](boundaries.py) illustrates where the sufficient conditions fail. A failed sufficient condition does not prove a win for Alice.

## Output of the original verifier

```text
Template 1: 16215 completions, maximum 707
Template 2: 13244 completions, maximum 683
Nine-edge cases: 57972 52432 52432
t = 4: book obstruction needs 2, potential at most 51114
t = 5: book obstruction needs 4, potential at most 57796
t = 6: book obstruction needs 6, potential at most 57999
```

[The verifier](check.py) checks the finite inequalities used in the proof. Sections 3 and 5–6 justify the reductions to the enumerated configurations. The red thresholds are 729 for four vertices and 59,049 for five.

## Disclosure

OpenAI Codex (GPT-6) and its research agents devised the arguments, searched for prior work and wrote the note and programs. Separate GPT-6 agents reviewed the strategies and bounds. No human mathematical review or formal verification is claimed.
