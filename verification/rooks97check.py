"""Small enumerations for the 97-rook bound and the nine-low-point theorem.

Run with Python 3, no input files or external packages. The two parts use
necessary conditions only. The prior local theorems stated below are inputs.
In particular this does not repeat the central or one-preservation searches.
"""

from itertools import combinations, permutations, product


def check(condition, detail):
    if not condition:
        raise AssertionError(detail)


def labels(edges):
    return " ".join(str(i) + str(j) for i, j in sorted(edges))


def relabellings(degrees):
    """All orders of the vertices in nondecreasing degree, including ties."""
    groups = [[i for i, d in enumerate(degrees) if d == k]
              for k in sorted(set(degrees))]
    for blocks in product(*(permutations(g) for g in groups)):
        yield sum(blocks, ())


# Part I. Seven axes. The no-high frequency bound gives maximum degree four.
axes = range(7)
pairs = tuple(combinations(axes, 2))


def diagrams(d=(), edges=()):
    """At axis i the neighbours below i have already been chosen."""
    i = len(d)
    if i == 7:
        if 8 <= len(edges) <= 10:
            yield d, edges
        return
    incoming = sum(j == i for _, j in edges)
    for k in range(max(incoming, d[-1] if d else 0), 5):
        if sum(d) + (7 - i) * k > 20:
            break
        for later in combinations(range(i + 1, 7), k - incoming):
            yield from diagrams(d + (k,), edges + tuple((i, j) for j in later))


def centres(edges):
    """Prior central tests. Return None on exclusion, otherwise the centres
    requiring a preservation between two disjoint visible edges.
    """
    required = []
    for e in edges:
        passive = set(axes).difference(e)
        missing = {p for p in pairs if passive.issuperset(p) and p not in edges}
        degrees = sorted(sum(i in p for p in missing) for i in passive)
        if len(missing) < 4:
            return None
        if len(missing) == 4:
            if degrees not in ([1, 1, 1, 1, 4], [0, 2, 2, 2, 2]):
                return None
            required.append(e)
        if len(missing) == 5 and min(degrees) > 0:
            # On five vertices with five edges, a triangle and no isolate
            # imply connectedness.
            if any(missing.issuperset(combinations(t, 2))
                   for t in combinations(sorted(passive), 3)):
                required.append(e)
    return required


def representatives():
    seen = set()
    for d, edges in diagrams():
        if edges in seen or (len(edges) == 10 and 1 in d):  # sigma at ten
            continue
        required = centres(edges)
        if required is None:
            continue
        # d is sorted, so these orders permute only axes of equal degree.
        orbit = {tuple(sorted(tuple(sorted((p[i], p[j]))) for i, j in edges))
                 for p in relabellings(d)}
        seen.update(orbit)
        first = min(orbit)
        yield d, first, centres(first)


def local_checks():
    ten = []
    unmarked = []
    three_leaves = []
    equality = []
    counts = {10: 0, 9: 0, 8: 0}
    for d, edges, required in representatives():
        e = len(edges)
        counts[e] += 1
        name = labels(edges)
        forced = int(bool(required))  # a lower bound on b
        a = d.count(1)
        h = sum(d[i] == 1 and d[j] == 4 for i, j in edges)
        if e == 10:
            common = [g for g in edges if all(g == c or set(g).isdisjoint(c)
                                              for c in required)]
            one = any(set(g).isdisjoint(k) for g, k in combinations(common, 2))
            ten.append((name, labels(required), labels(common), d.count(2), one))
        elif e == 9:
            check(all(d[i] != 1 or d[j] != 2 for i, j in edges), name)
            if a >= 2 and h != a:
                # The signed axis sum on 012 versus 3456 forces z01 = 0.
                check(name == "02 12 26 34 35 36 45 46 56", name)
                continue
            if d.count(0) >= 2:
                # Two isolates and K5 minus an edge. Excluded by the
                # disjoint equal-defect lemma on the remaining triangle.
                check(d == (0, 0, 3, 3, 4, 4, 4), name)
                continue
            check(a <= 3, name)
            if a == 3:
                # The earlier one-preservation test excludes b = 1 here.
                check(forced == 1 and h == 3, name)
            if not forced:
                check((not a and d.count(0) == 1) or
                      name == "05 16 25 26 34 35 36 45 46", name)
                unmarked.append((a, name))
        else:
            check(a <= 3 and all(d[j] > 1 for i, j in edges), name)
            if a == 3:
                three_leaves.append((h, forced))
            check(h + 2*forced - 2*a + 4 >= 0, name)
            if 2*h + 2*forced - 2*a + 4 == 0:
                equality.append(name)

    check(counts == {10: 10, 9: 43, 8: 66}, counts)
    print("Diagram counts before axis exclusions:", counts)
    print("Ten: edges | required centres | common visible edges | f")
    for name, required, common, f, one in sorted(ten):
        print(name, required or "-", common or "-", f, sep=" | ")
        # Hand exclusions. In the first diagram z05 = z06 = -z56.
        # In the second the two isolates force z01 = 0.
        if name in ("12 15 16 25 26 34 35 36 45 46",
                    "23 24 25 26 34 35 36 45 46 56"):
            continue
        check(required and not one and f <= 4, name)
        if f == 4:
            check(name == "04 05 14 15 24 26 35 36 46 56", name)
    check(sorted(a for a, _ in unmarked) == [0, 0, 0, 0, 2], unmarked)
    print("Nine: unmarked candidates after axis exclusions")
    for a, name in sorted(unmarked):
        print(name, "leaves", a)
    check(sorted(three_leaves) == [(1, 1), (2, 0), (2, 1), (3, 0)], three_leaves)
    check(equality == ["03 14 25 26 34 35 46 56"], equality)
    print("Eight: three leaves (h, forced mark):", sorted(three_leaves))
    print("Eight: unique equality diagram:", equality[0])


# Part II. The graph induced by eight low points.
V = range(8)
all_pairs = tuple(combinations(V, 2))


def adjacency(edges):
    adj = [set() for i in V]
    for i, k in edges:
        adj[i].add(k)
        adj[k].add(i)
    return adj


def rooted_graphs():
    # Root at a maximum weight M. Its low neighbours supply at least 3M+1.
    # They induce a matching with possible isolates. At most three vertices
    # remain, so their induced graph is determined by its edge count.
    for d in range(4, 8):
        near, far = range(1, d + 1), range(d + 1, 8)
        choices = [p for r in range(3) for p in combinations(near, r)]
        outside = list(combinations(far, 2))
        for m in range(d // 2 + 1):
            base = [(0, i) for i in near] + [(2*i+1, 2*i+2) for i in range(m)]
            for n in range(len(outside) + 1):
                for links in product(choices, repeat=len(far)):
                    cross = [(i, k) for i, row in zip(far, links) for k in row]
                    adj = adjacency(base + outside[:n] + cross)
                    if all(len(adj[i] & adj[k]) <= 2 - (k in adj[i])
                           for i, k in all_pairs):
                        yield adj


def plausible(adj):
    # Iterate necessary upper bounds, relaxing s to one. A positive solution
    # with its maximum at 0 stays below every iterate.
    u = [9] * 8
    while min(u) > 0:
        v = [min(u[i], u[0], (sum(u[k] for k in adj[i]) - 1) // 3) for i in V]
        if v == u:
            return True
        u = v
    return False


def canonical(adj):
    return min(tuple((i, k) for i, k in all_pairs if p[k] in adj[p[i]])
               for p in relabellings(list(map(len, adj))))


def weights(adj, s, lo=(1,)*8, hi=(9,)*8):
    """Ordered weights. Forget the root and impose sum_{k~i} y_k >= 3y_i+s."""
    while sum(hi) >= 9*s and all(a <= b for a, b in zip(lo, hi)):
        lower, upper = list(lo), list(hi)
        for i, neighbours in enumerate(adj):
            total = sum(hi[k] for k in neighbours)
            upper[i] = min(hi[i], (total - s) // 3)
            for k in neighbours:
                lower[k] = max(lower[k], 3*lo[i] + s - (total - hi[k]))
        if tuple(lower) == lo and tuple(upper) == hi:
            if lo == hi:
                yield lo
                return
            i = min((hi[k] - lo[k], k) for k in V if hi[k] > lo[k])[1]
            for x in range(lo[i], hi[i] + 1):
                yield from weights(adj, s, lo[:i] + (x,) + lo[i+1:],
                                   hi[:i] + (x,) + hi[i+1:])
            return
        lo, hi = tuple(lower), tuple(upper)


def low_checks():
    graphs = sorted({canonical(adj) for adj in rooted_graphs() if plausible(adj)})
    check(len(graphs) == 24, len(graphs))
    print("Eight low points: graph classes", len(graphs))
    trials, survivors = [], []
    for s in range(2, 9):
        count = 0
        for edges in graphs:
            adj = adjacency(edges)
            for w in weights(adj, s):
                count += 1
                # A high would require three entries <= 3 summing to >= 18-3s.
                small = sorted((x for x in w if x <= 3), reverse=True)
                check(sum(small[:3]) < 18 - 3*s, (s, edges, w))
                # Without highs, the only negative weight is -1 at a ten.
                # The budget charges >= 3 per ten. Each low has <= 6 leaves
                # by parity and a nonnegative charge even at weight one.
                t = sum(w) - 9*s
                if sum(max(0, x*x + 2*x - 6) for x in w) + 3*t > 99*s:
                    continue
                # The neighbour equation gives each low's number of tens.
                # Each of the 91-t ordinary points needs a low neighbour.
                contacts = [sum(w[k] for k in adj[i]) - 3*w[i] - s for i in V]
                if max(contacts) > t:
                    continue
                if 112 - 2*len(edges) - sum(contacts) < 91 - t:
                    continue
                survivors.append((s, labels(edges), w, t, sum(contacts)))
        trials.append(count)
    check(trials == [1066, 89, 4, 0, 0, 0, 0], trials)
    print("Ordered weight counts for s = 2,...,8:", trials)
    check(len(survivors) == 1, survivors)
    s, name, w, t, contacts = survivors[0]
    check((s, w, t, contacts) == (2, (3,)*4 + (4,)*4, 10, 0), survivors)
    print("Sole survivor (s, edges, weights, tens, contacts with tens):", survivors[0])


if __name__ == "__main__":
    local_checks()
    low_checks()
