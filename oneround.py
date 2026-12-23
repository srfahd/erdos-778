"""One-round reduction. Tests only the stated board transitions."""
from collections import Counter
from math import comb
from q13 import start, edge, edges, play, withdraw, check, q, expect


def mixed(state, a, b, c, n=13):
    expect(state, n, {a: 2, b: 2}, [(a,b), (b,c), (a,c)])


def marked13(n=13):
    counts = Counter()
    base = start(n, 0)
    for red in edges(base[0]):
        if 0 not in red:
            t = min(set(range(1,n)) - set(red))
            q(withdraw(play(base, red, (0,t)), 0,t),n-2,red)
            counts['Q'] += 1
            continue
        b = red[1]
        c = min(set(range(1,n)) - {b})
        state = play(base,red,(0,c))
        for f in edges(base[0]) - state[1]:
            if 0 in f:
                d = f[1]
                pos = withdraw(play(state,f,(b,d)),b,d)
                expect(pos,n-2,{0:3,c:-1},[(0,c)])
                counts['H01'] += 1
            elif {b,c} == set(f):
                mixed(play(state,f),0,b,c,n)
                counts['mixed'] += 1
            elif c in f:
                d, = set(f)-{c}
                pos = withdraw(play(state,f,(0,d)),c,d)
                q(pos,n-2,(0,b))
                counts['Q'] += 1
            else:
                q(withdraw(play(state,f,(b,c)),0,c),n-2,f)
                counts['Q'] += 1
    print(f'P{n}', counts)


def neutral13(n=13):
    state = play(play(start(n),(0,1)),(0,2))
    state[0][0] = 0
    counts = Counter()
    for f in edges(state[0]) - state[1]:
        leaves = set(f) & {1,2}
        if len(leaves) == 2:
            mixed(play(state,f),1,2,0,n)
            counts['mixed'] += 1
        else:
            pair = (0, 3-min(leaves)) if leaves else (1,2)
            q(withdraw(play(state,f,(1,2)),*pair),n-2,f)
            counts['Q'] += 1
    print('Neutral', counts)


def red15(n=13):
    counts = Counter()
    initial = play(start(n+2),(0,1))
    for red in edges(initial[0]) - initial[1]:
        a,b = red
        if a<2:
            leaves = 1-a,b
            expect(withdraw(play(initial,red,leaves),*leaves),n,{a:2})
            counts['P'] += 1
        else:
            counts['disjoint'] += 1
    print(f'Q{n+2} first', counts)
    counts.clear()
    base = play(initial,(2,3),(0,2))
    for red in edges(base[0]) - base[1]:
        i,j = red
        if red in ((0,3),(1,2)):
            answer = (1,2) if i == 0 else (0,3)
            expect(withdraw(play(base,red,answer),0,2),n,{3 if i == 0 else 1:2})
            counts['03'] += 1
        elif red == (1,3):
            expect(withdraw(play(base,red,(0,3)),0,3),n,{1:2})
            counts['13'] += 1
        elif i < 4:
            a = 0 if i < 2 else 2
            s = withdraw(play(base,red,(a,3-a)),2-a,3-a)
            if i == a:
                expect(s,n,{a+1:1,j:1},[(a,a+1),red])
                counts['04'] += 1
            else:
                expect(s,n,{i:2,a:-1,j:1},[(i,a),red])
                counts['14'] += 1
        else:
            for x,y in [((0,3),(1,2)),((1,2),(0,3))]:
                s = play(play(base,red,(1,3)),x,y)
                q(withdraw(withdraw(s,0,2),1,3),n-2,red)
            counts['45'] += 1
    print(f'Q{n+2} after disjoint', counts)
def incident(n=13):
    x, y = 0, 1
    base = play(start(n+4, x), blue=(x, y))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        w = min(base[0].keys() - {x, y, i, j})
        if i == x:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, y, w), n+2, red)
            count["xz"] += 1
        elif i == y:
            expect(withdraw(play(base, red, (x, j)), y, j), n+2, {})
            count["yz"] += 1
        else:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, x, y), n+2, red)
            count["uv"] += 1
    check(sum(count.values()) == comb(n+4,2)-1)
    print(f"M{n+4} incident", count)


def m17(n=13):
    x = 0
    base = play(start(n+4, x), blue=(1, 2))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        y, z = (2, 1) if 2 in red else (1, 2)
        if x not in red:
            w = min(base[0].keys() - set(red) - {x, y, z})
            s = withdraw(play(base, red, (x, w)), x, w)
            if y in red:
                (v,) = set(red) - {y}
                expect(withdraw(play(s, (z, v)), y, z), n, {v: 2})
                count[f"P{n}"] += 1
            else:
                q(withdraw(s, y, z), n, red)
                count[f"Q{n}"] += 1
        elif y in red:
            expect(withdraw(play(base, red, (x, z)), x, z), n+2, {})
            count[f"K{n+2}"] += 1
        else:
            count["Pending"] += 1
    check(sum(count.values()) == comb(n+4,2)-1)
    print(f"M{n+4} disjoint", count)

    # Rename the fresh vertex 3 and the blue endpoints 1,2.
    y, z, b = 1, 2, 3
    s = play(base, (x, b), (x, y))
    p = (y, b)
    r = (x, z)
    zero = withdraw(play(s, r, p), x, y)
    shifted = withdraw(play(s, p, r), x, y)
    expect(zero, n+2, {})
    expect(shifted, n+2, {b: 2, z: -2})
    count.clear()
    for red in sorted(edges(zero[0])):
        if red == edge(b, z):
            # If still pending, take yb now and concede xz.
            q(withdraw(play(play(s, red, p), r), x, y), n+2, red)
            # If already shifted, use bc and concede zc.
            c = 4
            t = play(play(shifted, red, (b, c)), (z, c))
            expect(withdraw(t, z, c), n, {b: 2})
            count["bz"] += 1
            continue
        touches = {b, z}.intersection(red)
        for orientation in (zero, shifted):
            t = play(orientation, red, (b, z))
            if touches:
                (v,) = set(red) - touches
                (w,) = {b, z} - touches
                expect(withdraw(play(t, (w, v)), b, z), n, {v: 2})
            else:
                q(withdraw(t, b, z), n, red)
        count["One" if touches else "Neither"] += 1
    check(sum(count.values()) == comb(n+2,2))
    print(f"M{n+4} first clique edge", count)


def verify(n):
    marked13(n)
    neutral13(n)
    red15(n)
    incident(n)
    m17(n)


if __name__ == "__main__":
    import sys
    verify(int(sys.argv[1]) if len(sys.argv)>1 else 13)
