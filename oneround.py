"""One-round reduction. Tests only the stated board transitions."""
from collections import Counter
from q13 import start, edge, edges, play, withdraw, check, q, expect


def mixed(state, a, b, c):
    expect(state, 13, {a: 2, b: 2}, [(a,b), (b,c), (a,c)])


def marked13():
    counts = Counter()
    base = start(13, 0)
    for red in edges(base[0]):
        if 0 not in red:
            t = min(set(range(1,13)) - set(red))
            q(withdraw(play(base, red, (0,t)), 0,t),11,red)
            counts['Q'] += 1
            continue
        b = red[1]
        c = min(set(range(1,13)) - {b})
        state = play(base,red,(0,c))
        for f in edges(base[0]) - state[1]:
            if 0 in f:
                d = f[1]
                pos = withdraw(play(state,f,(b,d)),b,d)
                expect(pos,11,{0:3,c:-1},[(0,c)])
                counts['H01'] += 1
            elif {b,c} == set(f):
                mixed(play(state,f),0,b,c)
                counts['mixed'] += 1
            elif c in f:
                d, = set(f)-{c}
                pos = withdraw(play(state,f,(0,d)),c,d)
                q(pos,11,(0,b))
                counts['Q'] += 1
            else:
                q(withdraw(play(state,f,(b,c)),0,c),11,f)
                counts['Q'] += 1
    print('P13', counts)


def neutral13():
    state = play(play(start(13),(0,1)),(0,2))
    state[0][0] = 0
    counts = Counter()
    for f in edges(state[0]) - state[1]:
        leaves = set(f) & {1,2}
        if len(leaves) == 2:
            mixed(play(state,f),1,2,0)
            counts['mixed'] += 1
        else:
            pair = (0, 3-min(leaves)) if leaves else (1,2)
            q(withdraw(play(state,f,(1,2)),*pair),11,f)
            counts['Q'] += 1
    print('Neutral', counts)


def red15():
    counts = Counter()
    initial = play(start(15),(0,1))
    for red in edges(initial[0]) - initial[1]:
        a,b = red
        if a<2:
            leaves = 1-a,b
            expect(withdraw(play(initial,red,leaves),*leaves),13,{a:2})
            counts['P'] += 1
        else:
            counts['disjoint'] += 1
    print('Q15 first', counts)
    counts.clear()
    base = play(initial,(2,3),(0,2))
    for red in edges(base[0]) - base[1]:
        i,j = red
        if red in ((0,3),(1,2)):
            answer = (1,2) if i == 0 else (0,3)
            expect(withdraw(play(base,red,answer),0,2),13,{3 if i == 0 else 1:2})
            counts['03'] += 1
        elif red == (1,3):
            expect(withdraw(play(base,red,(0,3)),0,3),13,{1:2})
            counts['13'] += 1
        elif i < 4:
            a = 0 if i < 2 else 2
            s = withdraw(play(base,red,(a,3-a)),2-a,3-a)
            if i == a:
                expect(s,13,{a+1:1,j:1},[(a,a+1),red])
                counts['04'] += 1
            else:
                expect(s,13,{i:2,a:-1,j:1},[(i,a),red])
                counts['14'] += 1
        else:
            for x,y in [((0,3),(1,2)),((1,2),(0,3))]:
                s = play(play(base,red,(1,3)),x,y)
                q(withdraw(withdraw(s,0,2),1,3),11,red)
            counts['45'] += 1
    print('Q15 after disjoint', counts)
def incident():
    x, y = 0, 1
    base = play(start(17, x), blue=(x, y))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        w = min(base[0].keys() - {x, y, i, j})
        if i == x:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, y, w), 15, red)
            count["xz"] += 1
        elif i == y:
            expect(withdraw(play(base, red, (x, j)), y, j), 15, {})
            count["yz"] += 1
        else:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, x, y), 15, red)
            count["uv"] += 1
    check(sum(count.values()) == 135)
    print("M17 incident", count)


def m17():
    x = 0
    base = play(start(17, x), blue=(1, 2))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        y, z = (2, 1) if 2 in red else (1, 2)
        if x not in red:
            w = min(base[0].keys() - set(red) - {x, y, z})
            s = withdraw(play(base, red, (x, w)), x, w)
            if y in red:
                (v,) = set(red) - {y}
                expect(withdraw(play(s, (z, v)), y, z), 13, {v: 2})
                count["P13"] += 1
            else:
                q(withdraw(s, y, z), 13, red)
                count["Q13"] += 1
        elif y in red:
            expect(withdraw(play(base, red, (x, z)), x, z), 15, {})
            count["K15"] += 1
        else:
            count["Pending"] += 1
    check(sum(count.values()) == 135)
    print("M17 disjoint", count)

    # Rename the fresh vertex 3 and the blue endpoints 1,2.
    y, z, b = 1, 2, 3
    s = play(base, (x, b), (x, y))
    p = (y, b)
    r = (x, z)
    zero = withdraw(play(s, r, p), x, y)
    shifted = withdraw(play(s, p, r), x, y)
    expect(zero, 15, {})
    expect(shifted, 15, {b: 2, z: -2})
    count.clear()
    for red in sorted(edges(zero[0])):
        if red == edge(b, z):
            # If still pending, take yb now and concede xz.
            q(withdraw(play(play(s, red, p), r), x, y), 15, red)
            # If already shifted, use bc and concede zc.
            c = 4
            t = play(play(shifted, red, (b, c)), (z, c))
            expect(withdraw(t, z, c), 13, {b: 2})
            count["bz"] += 1
            continue
        touches = {b, z}.intersection(red)
        for orientation in (zero, shifted):
            t = play(orientation, red, (b, z))
            if touches:
                (v,) = set(red) - touches
                (w,) = {b, z} - touches
                expect(withdraw(play(t, (w, v)), b, z), 13, {v: 2})
            else:
                q(withdraw(t, b, z), 13, red)
        count["One" if touches else "Neither"] += 1
    check(sum(count.values()) == 105)
    print("M17 first clique edge", count)


if __name__ == "__main__":
    marked13()
    neutral13()
    red15()
    incident()
    m17()
