"""One position in the cap tree and all legal blue replies after red 43."""

import sys

history = "10702030214031513282416142926552757176608553966443"
if sys.argv[1:] == ["trace"]:
    print(history + "73")
elif not sys.argv[1:]:
    free = {10 * i + j for i in range(10) for j in range(i)}
    for t in range(0, len(history), 2):
        free.remove(int(history[t : t + 2]))
    for e in sorted(free):
        side = "R" if e in (50, 62, 63, 72, 73, 74, 81, 83, 91) else "B"
        print(side, history + str(e))
else:
    raise SystemExit(2)
