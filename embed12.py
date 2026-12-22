"""Inject the relevant moves of two model degree games into every board."""

from itertools import combinations

V = set(range(12))
missing = {(0, 1), (0, 3), (1, 3), (1, 4), (4, 5), (1, 6)}
edges = set(combinations(sorted(V), 2)) - missing
ordinary = V - {i for e in missing for i in e}


def embedding(T):
    k = len(T)
    omitted = set(sorted(ordinary, reverse=True)[: 12 - k])
    if 1 not in T:
        omitted = {1} | set(sorted(ordinary)[: 11 - k])
    model = V - omitted
    fixed = model - ordinary
    assert (T - ordinary) <= fixed
    targets = sorted(T & ordinary)
    f = {i: i for i in T - ordinary}
    f.update(zip(sorted(model & ordinary), targets))
    f.update(zip(sorted(fixed - T), targets[len(model & ordinary) :]))
    assert set(f) == model and set(f.values()) == T
    assert all((i == 1) == (f[i] == 1) for i in model)
    used = set()
    for i, j in edges:
        if i in model and j in model:
            image = tuple(sorted((f[i], f[j])))
            assert image in edges - used
            used.add(image)
    # A virtual single at i can use any unused real edge meeting f(i).
    # Give priority to a vertex that stayed fixed, using real singles first.
    for i in sorted(model, key=lambda i: (i not in fixed & T, i)):
        singles = sum(i in e and len(set(e) & model) == 1 for e in edges)
        free = sorted(
            (e for e in edges - used if f[i] in e), key=lambda e: (len(set(e) & T), e)
        )
        assert len(free) >= singles
        used.update(free[:singles])
    assert len(used) == sum(bool(set(e) & model) for e in edges)
    return 1 in T


if __name__ == "__main__":
    for k in range(6, 12):
        included = [embedding(set(T)) for T in combinations(V, k)]
        print(
            k,
            sum(included),
            len(included) - sum(included),
            "sets with and without vertex 1",
        )
