"""Check the exterior pairings for q <= 0 in the four-vertex obstruction."""
from itertools import combinations, product
from pathlib import Path

cases = count = 0
for line in Path(__file__).with_suffix('.md').read_text().splitlines():
    if not line.startswith('| ') or '$(' not in line:
        continue
    occupied, d, *moves = map(str.strip, line.strip('|').split('|'))
    d = tuple(map(int, d.strip('$()').split(',')))
    occupied = occupied.split(',')
    for parity, text in enumerate(moves):
        first, *splits = text.split()
        board = {i+j for i,j in combinations('0123', 2)} - set(occupied)
        board.update(str(i) for i in range(4)
                     if (parity + d[i] + sum(str(i) in e for e in occupied)) % 2)
        assert sorted(board) == sorted(text.replace('/', ' ').split())
        cases += 1
        for signs in product([-1,1], repeat=len(splits)):
            scores = [v + int(str(i) in first) for i,v in enumerate(d)]
            for s, pair in zip(signs, splits):
                red, blue = pair.split('/')
                for i in red:
                    scores[int(i)] += s
                for i in blue:
                    scores[int(i)] -= s
            assert min(scores)+max(scores)>0
            count += 1
assert cases == 14
print(cases, count)
