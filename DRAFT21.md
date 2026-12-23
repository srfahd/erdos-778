# Earlier draft for order eighteen

Superseded by [the joint submission for eighteen and nineteen](SUBMISSION21.md), acknowledged as yajjvd.

The [public proof](win18.md) closes the two lines left in [submission 9mmbud](SUBMISSION20.md). On 23 December 2026 at 00:11 UTC the form returned a daily intake limit. There is no receipt for the following text. The category is partial on problem 778, credited to Fahd AfwAllah.

## Proposed links

* [win18.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/win18.md)
* [branch27.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/branch27.md)
* [check18.sh](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/check18.sh)
* [win18.py](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/win18.py)
* [branch27.py](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/branch27.py)
* [paths18.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/paths18.md)
* [reply48.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/reply48.md)
* [early18.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/early18.md)
* [fourlinks.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/fourlinks.md)
* [reply03.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/reply03.md)
* [reply13.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/reply13.md)
* [even14.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/even14.md)
* [win16.md](https://github.com/srfahd/erdos-778/blob/2c8acecbd46c69f9d29daf16cd04d307ef2c0d40/win16.md)

## Proposed text

Erdős 778(iii), complete proof for order eighteen. This is a partial result on the all-orders question. It supersedes the reduction in submission 9mmbud, which left two lines after 27/78. If convenient the two submissions may be reviewed together.

Theorem. On K18, with Alice and Bob alternately claiming one edge each and Alice moving first, Bob can ensure his maximum degree is at least Alice's. Together with the earlier results this gives every order from four through eighteen.

The proof is in win18.md. The final change is to play 17 after 27 instead of entering the two unsolved lines. In the labels of branch27.md, after 01/02 13/14 03/23 15/45 46/16 27/17, withdraw 02 and 17, retaining four links from the latter pair. This leaves 93 red choices. On a clique move use 35 or 36. If Alice plays the link 47 answer 37. Treat 56, 57, 67 as a group. If she takes any one of these, take a free link and concede the remaining move of the group. Otherwise take 56 and split the links. The 183 terminal cases of this branch reduce to previously proved games on ten or twelve.

The full strategy lifts the early tables at seventeen by one vertex. It replaces both the 78 and 89 cases after 16/12 06/56 07/05. After 46/16 it retains 70 earlier terminal rows, with five separate continuations replacing whole subtrees before any of the superseded withdrawals. No outcome of W10 or D10 is needed.

Use Python 3.10 or later and gzip. Run sh check18.sh tables for the quick verification of the reductions. Run sh check18.sh win for the full check with assertions enabled, or use the four individual groups in Section 6. The longer computations use C++17 with unsigned 128-bit integers. All components were verified in separate runs. The new fixed-target tests check every red choice at every required state, with complete keys on cache hits. The result uses no inference from a failed search.

## AI disclosure

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments. Separate agents performed adversarial reviews, reconstructed the 27 branch, checked the full chain of reductions and reviewed the computer-assisted steps. No human review, formal verification or priority determination claimed.
