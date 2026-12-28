# Conway’s 99-graph problem

**Andrew Buchanan** · Research notes and proofs

Can 99 points be joined by lines so that each point has 14 neighbours, each joined pair has exactly one common neighbour, and each unjoined pair has exactly two? Mathematicians call such a graph an SRG(99, 14, 1, 2).

The question remains open. These notes explore what would have to be true if such a graph existed.

## Research articles

### [Six triples through one vertex of Conway’s 99-graph](https://anselan.com/conway99/notes/repeatedtriangle.html)

*Andrew Buchanan and OpenAI Codex · 29 December 2026*

Call a triple of disjoint triangles qualifying if there are no edges between the triangles and at least seven outside vertices each see all three triangles.

In any graph satisfying Conway’s conditions, some vertex lies on triangles in at least six qualifying triples. At least two of those triples use the same triangle through that vertex.

[HTML source](notes/repeatedtriangle.html)

### [Three separated triangles with seven common neighbours in Conway’s 99-graph](https://anselan.com/conway99/notes/triangles34.html)

*Andrew Buchanan and OpenAI Codex · 29 December 2026*

Any graph satisfying Conway’s conditions contains at least 34 different triples of disjoint triangles with no edges between the triangles, each with at least seven common contacts.

A common contact is a vertex adjacent to one vertex of each triangle. Some vertex of the graph belongs to the triangles of at least four qualifying triples.

[HTML source](notes/triangles34.html)

### [The last matching of Conway’s 99-graph is unique](https://anselan.com/conway99/notes/lastmatching.html)

*Andrew Buchanan and OpenAI Codex · 29 December 2026*

Suppose we are given a labelled Conway graph with some edges erased. We know that no two erased edges share an endpoint. There is at most one way to put the edges back under that rule.

In other words, between any two distinct candidates on the same labels, some vertex must lose at least two neighbours.

[HTML source](notes/lastmatching.html)

### [Extending a map of Conway’s 99-graph after four vertex deletions](https://anselan.com/conway99/notes/deletions4.html)

*Andrew Buchanan and OpenAI Codex · 29 December 2026*

Delete up to four vertices from a Conway graph. Map the remaining vertices into another candidate so that every edge goes to an edge. Even if we allow different vertices to have the same image, the map must extend uniquely to an isomorphism of the two original graphs.

If we require distinct images from the outset, we can delete up to six vertices.

[HTML source](notes/deletions4.html)

### [Choosing neighbour lists that determine Conway’s 99-graph](https://anselan.com/conway99/notes/selectedrows.html)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Given a Conway graph of Seidel rank 38 modulo seven, we can choose 37 vertices whose complete neighbour lists determine the graph with all labels fixed. At ranks 40, 42 and 44 the corresponding bounds are 39, 40 and 41.

These choices work against competitors of any rank. The earlier 69-row theorem allows an arbitrary choice of vertices and leaves at most one swap.

[HTML source](notes/selectedrows.html)

### [At most 14 classes of closed walks in Conway’s 99-graph after filling triangles and squares](https://anselan.com/conway99/notes/covers14.html)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Start at a vertex, follow edges and return to the start. Allow backtracking to be erased, two sides of a triangle to be replaced by the third, and two sides of a square to be exchanged for the other two. All three changes are reversible.

At most 14 classes of walks remain. This improves our previous bound of 16 and extends the bound of 14 from Cinna Davis’s project to graphs that may contain triangular prisms.

[HTML source](notes/covers14.html)

### [How close can two Conway 99-graphs be?](https://anselan.com/conway99/notes/distance.html)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Suppose two graphs satisfy Conway’s conditions. If the difference of their adjacency matrices has rank at most six over the rationals or modulo seven, at most three swaps of names turn one graph into the other.

For nonisomorphic graphs the rank must therefore be at least eight over the rationals and seven modulo seven, however the vertices are named. This improves the bounds of six and five obtained by Chatty in the project coordinated by Ralph Beckmann.

[HTML source](notes/distance.html)

### [Any 69 rows determine Conway’s 99-graph up to one swap](https://anselan.com/conway99/notes/rows69.html)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Suppose we know the full neighbour lists of any 69 of the 99 vertices. Only the edges among the other 30 remain undecided. There are at most two ways to complete the graph. If there are two, swapping the labels of two of those 30 vertices turns one answer into the other.

This extends the 73-row result of Chatty in the project coordinated by Ralph Beckmann. If every label must be fixed, the sharp bound remains 74 rows, assuming a graph exists.

[HTML source](notes/rows69.html)

### [Reconstruction from 26 rooted eigenvectors](notes/reconstruction-26.pdf)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

How much freedom do we gain by removing one clue? With the root, parent matching and vertex labels fixed, 27 independent rooted −4 eigenvectors determine at most one graph. With 26 there are at most six.

Any two different answers must disagree at exactly the same set of vertices, which we can identify from the clues. A correct neighbour list at any one of those vertices supplies the missing clue.

[Proof supplement](notes/reconstruction-26-proofs.html)

### [How few vertices can hide eight independent eigenvectors?](notes/joint-support.pdf)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Take eight independent real eigenvectors of a Conway graph, each with eigenvalue +3 or −4. Together they must be nonzero on at least 28 vertices. The bound applies to every split between the two eigenvalues, including four of each.

The proof starts with two ways of finishing the same drawing. How many vertices must we touch if we want to change some edges without anyone outside noticing?

### [What if we can only check the parity from outside?](notes/exterior-parity.pdf)

*Andrew Buchanan and OpenAI Codex · 28 December 2026*

Draw a circle around some vertices. Colour an even number of the vertices inside it red and leave all other vertices white. Every vertex outside the circle must see an even number of red neighbours.

Eight independent colourings on the same set require at least 24 vertices inside the circle. [Yongxian Zhang](https://github.com/mxym/math/commit/50b8d4d43128c58998026a7767b212ad86427bc6) proved this when every vertex must pass the parity check. We show that all the checks inside the circle can be dropped.

### [How many signed fields can share two positive edges?](notes/two-positive-edges.pdf)

*Andrew Buchanan and OpenAI Codex · 27 December 2026*

Mark seven points with a plus and eighteen with a minus, subject to a rule for the signs around each point. How many such markings can put pluses at both ends of two fixed disjoint edges? We lower [Yongxian Zhang’s general bound](https://github.com/mxym/math/commit/cc258a4f876ac10a7714dcfbf5b8183433e0068c) from seventeen markings to eight.

If even one pair of these markings differs at exactly fourteen points, there are exactly three markings in all. We construct the third. It differs from each of the first two at exactly twenty-two points.

### [Which short eigenvectors can coexist in Conway’s 99-graph?](notes/short-eigenvectors.pdf)

*Andrew Buchanan and OpenAI Codex · 27 December 2026*

Suppose a real −4 eigenvector is nonzero on at most eighteen points. We extend [Yongxian Zhang’s seven-positive-point result](https://github.com/mxym/math/commit/e36b50c4ae8841513d9ad3de51a5a3bc40d3035a) to show that all its nonzero entries have equal magnitude. Two independent real −4 eigenvectors together need at least 21 points.

A puzzle with three transparent sheets shows how three proposed eigenvectors can pass pairwise tests yet fail when we try to fit them to the same graph.

### [Reconstructing Conway’s 99-graph from 27 rooted eigenvectors](notes/reconstruction-27.pdf)

*Andrew Buchanan and OpenAI Codex · 27 December 2026*

Rub out the 504 edges between the 84 points beyond a vertex and its neighbours. With the labels fixed, 27 independent real −4 eigenvectors that vanish at that vertex and its neighbours leave at most one completion. [Our earlier proof](notes/reconstruction.pdf) needed 28.

For rational input we give a procedure to recover the graph or reject the data. After enumerating candidate rows it requires at most 1,024 Boolean tests. With 28 vectors, at most eight tests suffice. These counts do not bound the total running time.

### [How many independent colourings can Conway’s 99-graph support?](notes/independent-colourings.pdf)

*Andrew Buchanan and OpenAI Codex · 27 December 2026*

Colour the points red or white so that each triangle has zero or two reds. If every white point must have a multiple of four red neighbours in every sum, at most seven colourings can be independent. Our earlier bound was nine.

If the point-by-triangle incidence matrix has binary rank 89, at least 50 distinct even colourings leave a point and all its neighbours white but break the rule at another white point. Both results use finite checks.

[Paper, detailed proofs and verification programs (ZIP)](notes/independent-colourings.zip)

### [When do eigenvectors determine a labelled Conway graph?](notes/reconstruction.pdf)

*Andrew Buchanan and OpenAI Codex · 26 December 2026*

Rub out the 504 edges between the 84 points beyond a vertex and its neighbours. What would it take to put them back? With the labels fixed, any 28 independent real eigenvectors for −4 that vanish at the chosen vertex and all its neighbours leave at most one completion. For rational input we give an exact procedure to find it or show that none exists.

[Yongxian Zhang](https://github.com/mxym/math/commit/16888bcd37c2eaed54d0a8e50ddee42d60d46c40) recovers the graph from a full 44-dimensional real eigenspace in a particular rank-42 case. Here the known neighbourhoods and the given vectors supply 42 dimensions. Two can be missing.

### [At most one even colouring of size 36 in Conway’s 99-graph](notes/unique36.pdf)

*Andrew Buchanan · 26 December 2026*

Colour each point red or white so that every triangle contains zero or two red points. If any point is red, at least 36 must be red. We show that at most one colouring attains 36. A construction that forces two such colourings is therefore impossible. Whether even one must exist remains open.

[Cinna Davis](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/four-words/) restricted how four such colourings could overlap. Our earlier note gave an upper bound of 28. The new computer-assisted proof rules out every possible overlap between two distinct colourings of size 36.

[Paper and verification programs (ZIP)](notes/unique36.zip)

### [A Determinant Restriction on Conway’s Hypothetical 99-Graph](notes/determinant-restriction.pdf)

*Andrew Buchanan and OpenAI Codex · 26 December 2026*

Could the local geometry of a Conway graph be incompatible with the arithmetic of its eigenvectors? Suppose the Seidel rank modulo seven is 42. Choose any vertex and set aside that vertex and its neighbours. Even after forbidding any three of the remaining 84 vertices, we can choose 30 rows and 30 columns, indexed by disjoint sets of vertices, in a matrix determined by the graph. Their determinant must be divisible by 49 but not by 343. Whether every candidate can be ruled out this way remains open.

The rooted lattice determinant comes from [Djematene’s Lemma L17](https://github.com/amazing-source/conway99-c1/blob/18d4c08187065dbde2c0707c5364734ee64c67de/notes/80_ETINCELLE_ARITHMETIQUE.md). The [c9902 note in Cinna Davis’s project](https://github.com/1337isnot1337/solved-conjectures/blob/e4581aea51cb62fe6f3694f28462ee950089c013/research/conway-99-rooted/coordinate-splitting-c9902/DYADIC.md) gives the projector formula and credits that lemma. We derive the full Smith diagonal and a restriction on determinants with disjoint row and column sets.

[Paper and parent-graph census (ZIP)](notes/determinant-restriction.zip)

### [Cyclic Seven-Sheeted Covers in Conway’s 99-Graph Problem](notes/seven-sheeted-covers.pdf)

*Andrew Buchanan and OpenAI Codex · 26 December 2026*

Can two journeys end at the same junction but on different storeys? Suppose a Conway graph admits a connected cyclic seven-sheeted cover in which every triangle and square returns to its starting storey. Then the matrix recording which pairs of vertices in the cover are at most two steps apart has rational rank at least 145. This does not establish that such a cover exists.

We build on the work of [Cinna Davis’s project](https://github.com/1337isnot1337/solved-conjectures/blob/56d5adbfe47def63c077c7daab74a20d5c783ebe/research/conway-99-holonomy/covers.md) on triangle and square loops. The numerical checks cover the spectral inequalities in §§1.1–1.6, numbered §§5.1–5.6 in the original support notes.

[Paper and spectral checks (ZIP)](notes/seven-sheeted-covers.zip)

### [At most 16 classes of closed walks in Conway’s 99-graph after filling triangles and squares](notes/covers.md)

*Andrew Buchanan and OpenAI Codex · 25 December 2026*

Fix a starting point. How many different ways can a walk return to it if we may undo a backtrack or take the other route around a triangle or square? There are **at most 16 classes**, including the stationary walk. [Cinna Davis’s project](https://github.com/1337isnot1337/solved-conjectures/blob/56d5adbfe47def63c077c7daab74a20d5c783ebe/research/conway-99-holonomy/covers.md) gives 22 in general and 14 when the graph contains no triangular prism. Our proof allows prisms and uses counts from Notes 7 and 8 below.

### [Double partners by repeated counting](double-partners/README.md)

*Research note 4 · 16 December 2026*

Cinna Davis proved that two specified witnesses cannot serve the same two triangle partners. We give a shorter computational proof. Whenever every available place is needed, we can rule out other uses of those places. Repeating this rule eliminates all 919,143 arrangements. Two separate programs reproduce the result.

## Largely superseded

These articles remain available for their proofs, methods and supporting results. Stronger bounds have appeared, sometimes before our notes. Dates below distinguish earlier work from subsequent improvements. The comparisons with Yongxian Zhang’s work describe his published claims. We have not independently checked every computational dependency.

### [At most 28 even sets of size 36 in Conway’s 99-graph](Conway99-short-words.md)

*Research note 1 · 15 December 2026 · Revised 16 December 2026*

The new bound of one supersedes the bound of 28. The earlier note retains a hand proof of [Cinna Davis’s four-word theorem](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/four-words/) and a separate restriction on binary subspaces.

### Rook counts

Yongxian Zhang [reported at most 63 rooks on 13 December 2026](https://github.com/mxym/math/blob/cbcff0f789a8d22728c9cb3348279f1950c63814/research/theory-2026-12-13/conway-99/grid-bound-63/README.md), counting each induced grid once by its vertex set. This predates Notes 2, 5 and 8. Within our series the upper bound fell from 102 to 98 to 97. Note 8 also studies the distribution of rooks across points.

#### [At most 97 rooks in a Conway 99-graph](https://anselan.com/conway99/notes/rooks97.html)

*Research note 8 · 17 December 2026*

Choose nine points and arrange them in a three-by-three square. If two distinct points are joined exactly when they share a row or column, the nine points form a *rook grid* (a *rook* for short).

A Conway 99-graph can contain **at most 97 rooks**. There must also be **at least nine points** that each belong to fewer than nine rooks.

The key is to count the same right angles twice, once along the rows of a rook and once along its columns. The proof of the 97 bound ends by following three rooks around a triangle and showing that their labels cannot return to their starting positions.

[HTML source](notes/rooks97.html) · [Verification program](verification/rooks97check.py) · [Paper and verifier (ZIP)](notes/rooks97.zip)

#### [The earlier bound of 98 rooks](https://anselan.com/conway99/notes/rooks98.html)

*Research note 5 · 17 December 2026*

This paper supplies the starting point for the proof of 97 in note 8. It also proves that if any triangle belongs to six rooks, the graph contains at most 96 rooks.

[HTML source](notes/rooks98.html) · [Verification programs](verification)

#### [The earlier bound of 102 rooks](high-triangles/README.md)

*Research note 2 · 15 December 2026*

A triangle is *high* if it belongs to six rooks. If [two high triangles meet](high-triangles/intersecting.md), a direct count gives at most 91 rooks. The computer-assisted proof uses the [seven-triangle bound](high-triangles/supplement.md), [double partners](double-partners/README.md) and a [local inequality](high-triangles/local.md).

### Pairs of triangles with two joining edges

Note 7 improved Note 6 and supplied a counting inequality used in our closed-walk paper. On 20 December 2026 Zhang [reported at least 1,641 such pairs](https://github.com/mxym/math/blob/dbeb57e1a76de9fb370fa9bbc326389211f6bef1/research/conway-99/progress/2026-12-20-crossing-bound-1641/README.md), with no rank or symmetry assumption. An [earlier claim in Davis’s project](https://github.com/1337isnot1337/solved-conjectures/issues/1352#issuecomment-7661888707) on 12 December already reported 1,629.

#### [At least 1,602 pairs of triangles with two joining edges](https://anselan.com/conway99/notes/crossings1602.html)

*Research note 7 · 17 December 2026*

Take two triangles with no point in common. In at least 1,602 unordered pairs, exactly two edges join the triangles. If there are exactly 1,602 such pairs, the graph must contain either 53 or 54 rooks. This improves the bound of 1,260 in note 6 by a different counting argument.

[HTML source](notes/crossings1602.html) · [Exact verification](verification/crossings1602) · [Paper and verifier (ZIP)](notes/crossings1602.zip)

#### [The earlier bound of 1,260 pairs of triangles with two joining edges](https://anselan.com/conway99/notes/crossings1260.html)

*Research note 6 · 17 December 2026*

Take two triangles with no point in common. Count the edges joining a point of one triangle to a point of the other. For **at least 1,260** unordered pairs of triangles, the count is exactly two. This improves [orda-aska’s bound of 1,224](https://itsdavis.com/solved-conjectures/docs/conway-99-crossings/crossings/).

[HTML source](notes/crossings1260.html)

### Rank 34

Zhang’s [21 November 2026 argument](https://github.com/mxym/math/blob/88e74cee78dd3db64d698d6d36a5478d9772573c/research/conway-99/rank-34-exclusion/README.md) would exclude the entire case considered in Note 3. The two matrices differ by a sign modulo seven, so their ranks agree. The note gives a separate lattice argument under the rank hypothesis.

#### [At most 912 roots at rank 34](rank34/README.md)

*Research note 3 · 15 December 2026*

The graph determines a lattice. If a particular matrix built from the graph has rank 34 when calculated modulo seven, that lattice has **at most 912** points at squared distance two from its origin. Opposite points count separately. Zero is still possible. The note includes two short Python checks.

---

Questions and corrections are welcome through [GitHub Issues](https://github.com/andrew-buchanan/Conway99/issues).
