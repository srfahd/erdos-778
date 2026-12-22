# The triangle reduction and a ten-round obstruction

Erdős Problem a Day acknowledged receipt under **62n9us** on 22 December 2026. The site confirmed the result is in the queue. The [prospective publication page](https://erdosproblemaday.com/submission/62n9us) may be unavailable pending a verdict.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [sixteen.md](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/sixteen.md)
* [delay16.md](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/delay16.md)
* [check16.sh](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/check16.sh)
* [openings16.py](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/openings16.py)
* [delay16.cpp](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/delay16.cpp)
* [walk16.h](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/walk16.h)
* [six_attack.py](https://github.com/srfahd/erdos-778/blob/323f579058feb0640ce08b701f3f4411a6b16e1c/six_attack.py)

## Text sent

Follow-up to u5z89m at 88abe96. This is a separate partial result on (iii) at order sixteen. The proof of order fifteen does not depend on it.

On K16 Bob can ensure that any strict defeat has maxima 9 for Alice and 8 for Bob, with at most three vertices of red degree nine in such a loss. The strategy reduces the only two unresolved interruptions to one and the same game T. Alice opens the 42 edges of K10 outside a triangle abc. Vertices a and b start at signed score two and all others at zero. Red and blue add and subtract one respectively at each endpoint. A Bob win in T would suffice at order sixteen. We do not decide T or K16.

In T, Bob can separately guarantee a maximum at most three, and a minimum at most minus three. The second guarantee has a short six-vertex proof with four attacks. An extra computation gives a common cap strategy restricting the triangle in a loss. All opening cases and the proofs of the other branches can be reproduced with sh check16.sh and sh check16.sh extra. The scripts generate temporary certificates and run two readers. Python 3, C++17 with assertions and unsigned 128-bit integers are needed. Allow several minutes per command.

The deadline result is a different obstruction. Without any intermediate ceiling, Bob cannot guarantee commitment by his tenth reply in T to any positive odd threshold t and either a vertex of final score at most -t or a pair with final sum at most 2-2t, with all remaining final scores at most t. At t=1 even the global ceiling alone is allowed. The code constructs red choices and checks every blue response, including deviations that leave a four. In our run the checking traversal covered 11,984,250 states and 279,768,688 blue replies. Compile delay16.cpp as in delay16.md. Adding -DALTERNATE16 uses a separate slack solver in the checking traversal. This leaves later commitments and general strategies open.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and searches. Separate GPT-6 agents reviewed the reduction, local lemma and time obstruction adversarially and checked the computations. Codex rechecked the public files and both fixed-game methods. No human mathematical review, formal verification or priority determination claimed.
