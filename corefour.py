"""Sharpness of the lower limit in the core-first obstruction."""

from itertools import combinations, product


def favorable(m, b):
    edges = list(combinations(range(m), 2))
    ans = []
    for reds in combinations([e for e in edges if e != b], len(edges)//2):
        c = [2*sum(i in a for a in reds)-m+1 for i in range(m)]
        if any(c) and sorted(c, reverse=True) <= sorted((-q for q in c), reverse=True):
            ans.append(c)
    return ans


def full(c, red):
    m = len(c)
    d = c + [1, 1]
    for i, j in product(range(m), (0, 1)):
        k = 1 if (i, j) in red else -1
        d[i] += k
        d[m+j] += k
    return max(d) + min(d)


def three(b):
    u, v = b
    (r,) = set(range(3))-set(b)
    score = favorable(3, b)
    assert len(score) == 2
    count = 0
    for red in product(((u,0),(v,0)), ((u,1),(v,1)), ((r,0),(r,1))):
        for c in score:
            assert full(c, red) <= 0
            count += 1
    return count


def four(b):
    # The two leaves outside b come first in the attack.
    order = sorted(set(range(4))-set(b)) + list(b)
    score = favorable(4, b)

    def visit(red, blue, mode, pending):
        left = set(product(range(4), (0, 1))) - red - blue
        assert len(red) == len(blue)+1
        count = 0
        for e in sorted(left):
            more = blue | {e}
            free = left - {e}
            if not free:
                if mode == "attack":
                    assert all((i,0) in red for i in range(4))
                    assert all(full(c, red)>0 for c in score)
                else:
                    (u,) = [i for i in range(4) if all((i,k) in red for k in (0,1))]
                    (v,) = [i for i in range(4) if all((i,k) in more for k in (0,1))]
                    if {u, v} == set(b):
                        assert sum(j==0 for _,j in red)==3
                        assert any(c[u]==-1 and c[v]==1 and min(c)==-1 and full(c, red)>0 for c in score)
                    else:
                        assert any(c[u]==c[v]==1 and full(c, red)>0 for c in score)
                count += 1
                continue
            if e[0] == pending:
                i = next(i for i in order if (i,0) in free and (i,1) in free)
                count += visit(red | {(i,0)}, more, mode if mode=="attack" else "split", i)
            elif mode == "attack":
                count += visit(red | {(pending,1)}, more, "double", e[0])
            else:
                count += visit(red | {(e[0],1-e[1])}, more, mode, pending)
        return count
    return visit({(order[0],0)}, set(), "attack", order[0])


if __name__ == "__main__":
    a = sum(three(b) for b in combinations(range(3),2))
    d = sum(four(b) for b in combinations(range(4),2))
    assert a == 48 and d == 630
    print("Three leaves, favorable completions and orientations", a)
    print("Four leaves, complete spoke schedules", d)
