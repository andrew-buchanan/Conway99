# Conway’s 99-graph problem

**Andrew Buchanan** · Research notes and proofs

Can 99 points be joined by lines so that each point has 14 neighbours, each joined pair has exactly one common neighbour, and each unjoined pair has exactly two? Mathematicians call such a graph an SRG(99, 14, 1, 2).

The question remains open. These notes explore what would have to be true if such a graph existed.

## Research note 1 · 15 December 2026

### [At most 32 even sets of size 36 in Conway’s 99-graph](Conway99-short-words.md)

Imagine colouring some of the points red. Every triangle must have either two red points or none. If you colour any points at all, you need at least 36. How many different ways could you colour exactly 36?

**At most 32.** The proof leaves open whether even one such colouring exists.

The note also shows that at most nine of these colourings are needed to generate all the others. To combine two colourings, keep a point red if it was red in exactly one of them. Section 5 proves a separate dimension bound from the graph rules and an extra divisibility condition.

The proof can be checked entirely by hand. It includes a counting proof of [Cinna Davis’s four-word theorem](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/four-words/).

## Research note 2 · 15 December 2026

### [At most 102 induced rook grids](high-triangles/README.md)

How many three-by-three rook grids can the graph contain? A triangle is *high* if it belongs to six grids. If [two high triangles meet](high-triangles/intersecting.md), a direct count gives at most 91 grids. Otherwise the bound is **102**. The computer-assisted proof uses the [seven-triangle bound](high-triangles/supplement.md), [double partners](double-partners/README.md) and a [local inequality](high-triangles/local.md).

## Research note 3 · 15 December 2026

### [At most 912 roots at rank 34](rank34/README.md)

The graph determines a lattice. If a particular matrix built from the graph has rank 34 when calculated modulo seven, that lattice has **at most 912** points at squared distance two from its origin. Opposite points count separately. Zero is still possible. The note includes two short Python checks.

## Research note 4 · 16 December 2026

### [Double partners by repeated counting](double-partners/README.md)

Cinna Davis proved that two specified witnesses cannot serve the same two triangle partners. We give a shorter computational proof. Whenever every available place is needed, we can rule out other uses of those places. Repeating this rule eliminates all 919,143 arrangements. Two separate programs reproduce the result.

Questions and corrections are welcome through [GitHub Issues](https://github.com/andrew-buchanan/Conway99/issues).
