"""One more red move after a positive interruption in the high-center stars."""

from collections import Counter
from itertools import combinations as pairs


def check(k):
    V = set(range(11))
    P = set(range(1, k+1))
    N = set(range(k+1, 2*k+3))
    T = V - P - N - {0}
    H = {(0,i) for i in P|N} | {(1,2)}
    d = {i: int(i in P) - int(i in N) + int(i in [1,2]) + 2*(i==0) for i in V}
    count = Counter()
    for red in sorted(set(pairs(range(11),2)) - H):
        R = set(red)
        if 0 in R:
            t, = R - {0}
            assert t in T
            p, n = P | {t}, N
            keep = V
            goal = 'K401' if k == 3 else 'next'
        elif R & N and R <= N|T:
            p, n = P, N-R
            keep = V-R
            goal = 'G'
        else:
            labels = {0:'a',1:'p',2:'p'}
            labels.update({i:'r' for i in P-{1,2}})
            labels.update({i:'n' for i in N})
            labels.update({i:'t' for i in T})
            count[''.join(sorted(labels[i] for i in red))] += 1
            continue
        take = (R & T) if (0 not in R and R & T) else (T - R)
        assert take
        for b in take:
            blue = (0,b)
            assert blue not in H and blue != red
            after = H|{red,blue}
            low = n|({b}&keep)
            y = {i: d[i] + int(i in R) - int(i in blue) for i in V}
            if goal == 'G':
                assert all(y[i]==0 for i in R)
                assert all(sum(tuple(sorted((i,j))) in after for i in R) in [0,2] for j in keep)
            m = k + (goal != 'G')
            assert len(p)==m and len(low)==m+(1 if goal=='G' else 2)
            assert len(keep)==(9 if goal=='G' else 11)
            assert {e for e in after if set(e)<=keep} == {(0,j) for j in p|low}|{(1,2)}
            assert y[0]==(1 if goal=='G' else 2)
            assert all(y[i]==int(i in p)-int(i in low)+int(i in [1,2]) for i in keep-{0})
        count[goal] += 1
    assert sum(count.values())==52-2*k
    return count


if __name__ == '__main__':
    for k in (2,3):
        print(k,check(k))
