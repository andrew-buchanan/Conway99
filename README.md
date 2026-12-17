# Conway’s 99-graph problem

**Andrew Buchanan** · Research notes and proofs

Can 99 points be joined by lines so that each point has 14 neighbours, each joined pair has exactly one common neighbour, and each unjoined pair has exactly two? Mathematicians call such a graph an SRG(99, 14, 1, 2).

The question remains open. These notes explore what would have to be true if such a graph existed.

## [At most 97 rooks in a Conway 99-graph](https://anselan.com/conway99/notes/rooks97.html)

*Research note 8 · 17 December 2026*

Choose nine points and arrange them in a three-by-three square. If two distinct points are joined exactly when they share a row or column, the nine points form a *rook grid* (a *rook* for short).

A Conway 99-graph can contain **at most 97 rooks**. There must also be **at least nine points** that each belong to fewer than nine rooks.

The key is to count the same right angles twice, once along the rows of a rook and once along its columns. The proof of the 97 bound ends by following three rooks around a triangle and showing that their labels cannot return to their starting positions.

[HTML source](notes/rooks97.html) · [Verification program](verification/rooks97check.py) · [Paper and verifier (ZIP)](notes/rooks97.zip)

## [At least 1,602 pairs of triangles with two joining edges](https://anselan.com/conway99/notes/crossings1602.html)

*Research note 7 · 17 December 2026*

Take two triangles with no point in common. In at least 1,602 unordered pairs, exactly two edges join the triangles. If there are exactly 1,602 such pairs, the graph must contain either 53 or 54 rooks. This improves the bound of 1,260 in note 6 by a different counting argument.

[HTML source](notes/crossings1602.html) · [Exact verification](verification/crossings1602) · [Paper and verifier (ZIP)](notes/crossings1602.zip)

## [The earlier bound of 98 rooks](https://anselan.com/conway99/notes/rooks98.html)

*Research note 5 · 17 December 2026*

This paper supplies the starting point for the proof of 97 in note 8. It also proves that if any triangle belongs to six rooks, the graph contains at most 96 rooks.

[HTML source](notes/rooks98.html) · [Verification programs](verification)

## [The earlier bound of 1,260 pairs of triangles with two joining edges](https://anselan.com/conway99/notes/crossings1260.html)

*Research note 6 · 17 December 2026*

Take two triangles with no point in common. Count the edges joining a point of one triangle to a point of the other. For **at least 1,260** unordered pairs of triangles, the count is exactly two. This improves [orda-aska’s bound of 1,224](https://itsdavis.com/solved-conjectures/docs/conway-99-crossings/crossings/).

[HTML source](notes/crossings1260.html)

## [The earlier bound of 102 rooks](high-triangles/README.md)

*Research note 2 · 15 December 2026*

A triangle is *high* if it belongs to six rooks. If [two high triangles meet](high-triangles/intersecting.md), a direct count gives at most 91 rooks. The computer-assisted proof uses the [seven-triangle bound](high-triangles/supplement.md), [double partners](double-partners/README.md) and a [local inequality](high-triangles/local.md).

## [Double partners by repeated counting](double-partners/README.md)

*Research note 4 · 16 December 2026*

Cinna Davis proved that two specified witnesses cannot serve the same two triangle partners. We give a shorter computational proof. Whenever every available place is needed, we can rule out other uses of those places. Repeating this rule eliminates all 919,143 arrangements. Two separate programs reproduce the result.

## [At most 912 roots at rank 34](rank34/README.md)

*Research note 3 · 15 December 2026*

The graph determines a lattice. If a particular matrix built from the graph has rank 34 when calculated modulo seven, that lattice has **at most 912** points at squared distance two from its origin. Opposite points count separately. Zero is still possible. The note includes two short Python checks.

## [At most 28 even sets of size 36 in Conway’s 99-graph](Conway99-short-words.md)

*Research note 1 · 15 December 2026 · Revised 16 December 2026*

Imagine colouring some of the points red, such that every triangle has an even number of red points (two or zero). The smallest possible nonempty colouring uses 36 red points. There are **at most 28** ways to colour exactly 36.

If there are 25 or more ways, the graph must also contain **at least 34 different groups of 22 points** with no two points in a group joined. The groups may overlap.

This gives a test for proposed constructions. If a construction forces 25 colourings but leaves room for only 33 such groups, we can rule it out. We do not know whether even one nonempty colouring is required.

The proof can be checked entirely by hand. It includes a counting proof of [Cinna Davis’s four-word theorem](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/four-words/).

Questions and corrections are welcome through [GitHub Issues](https://github.com/andrew-buchanan/Conway99/issues).
