"""Case II with some previously split ordinary rows."""

from lastv import check

if __name__ == "__main__":
    groups = [(2, a, 0) for a in range(3)] + [(0, a, 1) for a in range(4)] + [(0, 0, 2)]
    for f, a, b in groups:
        games = [
            check(f, a, b, j, t, lone=True)
            for j in range(2)
            for t in range(-10, 9)
            if (t + f + a + b + j) % 2
        ]
        print(f, a, b, len(games), sum(games))
