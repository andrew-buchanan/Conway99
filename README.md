# Conway’s 99-graph problem

**Andrew Buchanan** · Research notes and proofs

Can 99 points be joined by lines so that each point has 14 neighbours, each joined pair has exactly one common neighbour, and each unjoined pair has exactly two? Mathematicians call such a graph an SRG(99, 14, 1, 2).

The question remains open. These notes explore what would have to be true if such a graph existed.

## [At most 102 induced rook grids](high-triangles/README.md)

*Research note 2 · 15 December 2026*

Choose nine points and arrange them in a three-by-three square. If every pair is joined exactly when the two points share a row or a column, the nine points form a *rook grid*. Any solution to Conway’s problem can contain **at most 102** such grids.

A triangle is *high* if it belongs to six grids. If [two high triangles meet](high-triangles/intersecting.md), a direct count gives at most 91 grids. The computer-assisted proof uses the [seven-triangle bound](high-triangles/supplement.md), [double partners](double-partners/README.md) and a [local inequality](high-triangles/local.md).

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
