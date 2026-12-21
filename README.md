# Erdős 778 · Bob wins through twenty vertices

[Proof and strategy](proof.md) · [Research log](RESEARCH.md) · [Submission record](SUBMISSION.md) · [Original question](https://www.erdosproblems.com/778)

Fahd AfwAllah · Partial result for review · 21 December 2026

Alice colors one edge red, then Bob colors two edges blue. Bob has to finish with a strictly larger clique. This note gives a winning strategy on every complete graph from 8 to 20 vertices. Relative to the [previous certificates for 8 and 9](https://erdosproblemaday.com/day/778-bob-wins-k8-and-the-large-n-claim-refereed), the additional range is **10 through 20**.

Bob first builds a blue clique. He then protects his lead by coloring edges that remove the most weight from Alice's remaining chances of tying. The proof covers all replies by Alice, including the final incomplete turn. It does not settle the game for every order or address the two other games on the problem page.

## Verify the bounds

Run `python3 check.py` using Python 3.10 or later. No third-party packages are needed.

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
