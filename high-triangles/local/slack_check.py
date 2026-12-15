"""Independent labelled coverage check, AUDIT-CONE-20261216 r1. No input files."""
from collections import Counter
from itertools import combinations, permutations

if not __debug__:
    raise RuntimeError("Enable assertions")

axes = range(7)
pairs = list(combinations(axes, 2))
bit = {(u, v): 1 << k for k, (i, j) in enumerate(pairs)
       for u, v in ((i, j), (j, i))}
stars = [sum(bit[i, j] for j in axes if j != i) for i in axes]


def decode(s):
    return [tuple(map(int, e)) for e in s.split()]


def images(edges, orders):
    return {sum(bit[p[i], p[j]] for i, j in edges) for p in orders}


# Explicit missing-edge templates. Generate all relabellings separately
# on each possible five-axis complement, storing present edges there.
tested = ("", "01", "01 12", "01 23", "01 12 02", "01 12 23",
          "01 02 03", "01 12 34", "01 12 23 34", "01 02 03 34",
          "01 12 02 23", "01 12 02 34")
centres = []
for i, j in pairs:
    others = sorted(set(axes) - {i, j})
    mask = sum(bit[e] for e in combinations(others, 2))
    known = set()
    for shape in tested:
        copies = images(decode(shape), permutations(others))
        assert known.isdisjoint(copies)
        known.update(copies)
    assert len(known) == 1 + 10 + 45 + 120 + 210 - 5 - 15
    centres.append((bit[i, j], mask, {mask ^ x for x in known}))

negative = set()
uncovered = set()
for g in range(1 << 21):
    degree = [(g & star).bit_count() for star in stars]
    f = degree.count(6)
    if f > 1 or 5 in degree:
        continue
    e = g.bit_count()
    # Expand the square independently.
    if e * e - 22 * e + 120 + 2 * f < degree.count(1):
        negative.add(g)
        if not any(g & b and (g & mask) in accepted
                   for b, mask, accepted in centres):
            uncovered.add(g)

exceptions = (
    "04 14 23 25 26 35 36 45 46 56",
    "13 24 25 26 34 35 36 45 46 56",
    "06 16 24 25 26 34 35 36 45 46 56",
    "12 13 14 25 26 34 35 36 45 46 56",
    "12 13 24 25 26 34 35 36 45 46 56",
    "13 14 15 23 24 26 35 36 45 46 56",
)
rest = uncovered.copy()
for n, desc in enumerate(exceptions, 1):
    orbit = images(decode(desc), permutations(axes))
    assert orbit and orbit <= rest
    rest -= orbit
    print("exception", n, "labelled", len(orbit))
assert not rest

counts = Counter()
while negative:
    g = next(iter(negative))
    orbit = images([e for e in pairs if g & bit[e]], permutations(axes))
    assert orbit <= negative
    assert orbit <= uncovered or orbit.isdisjoint(uncovered)
    negative -= orbit
    key = g.bit_count(), g in uncovered
    counts[key] += 1
    counts[key, "labels"] += len(orbit)

totals = {}
for e in range(22):
    ok, bad = (e, False), (e, True)
    if counts[ok] + counts[bad]:
        totals[e] = counts[ok], counts[bad]
        print(e, "covered/exceptional orbits", *totals[e],
              "labels", counts[ok, "labels"], counts[bad, "labels"])
assert totals == {10: (35, 2), 11: (60, 4), 12: (3, 0)}
print("PASS")
