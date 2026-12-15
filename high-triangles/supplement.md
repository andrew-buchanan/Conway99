# Supplement: the bound of seven disjoint high triangles

Companion to *High triangles in a hypothetical Conway 99-graph*. Andrew Buchanan; research and drafting assistance from ChatGPT. Prepared 4 December 2026.

## S1. Statement and evidence standard

Let G be an SRG(99,14,1,2). A rook is an induced nine-vertex 3-by-3 rook graph. A triangle is **high** when it belongs to six rooks. Let H count all high triangles.

**Computer-assisted theorem.** If the high triangles are pairwise vertex-disjoint, then H≤7.

The [main paper](README.md) proves the intersecting case by [direct counting](intersecting.md). The present supplement supplies only the disjoint case, in Sections S1–S8.

The archive accompanying this supplement preserves our selected proof and audit notes, original checker source, generated input data and historical output evidence. See the manifest for the scope of the archived evidence. It is not a new execution of the mathematical checkers, a formal proof, or a claim that all transitive proof dependencies have been independently revalidated. The historical independent checks were by AI agents. They are not external human peer review. Section S8 states the remaining reproduction obligations explicitly.

The argument and its finite domain must both be reviewed. An UNSAT-like terminal contradiction is useful only after proving that every genuine graph enters the domain checked. The coverage reductions below are therefore part of the theorem, not optional preprocessing.

## S2. Common geometric inputs

The main paper proves the anticomplete-triangle theorem: a triangle anticomplete to a high has rook multiplicity at most three. In particular two highs cannot be anticomplete. The following additional facts are used at their stated scopes; their selected proof sources are included in the archive.

1. Every vertex outside an actual rook has exactly one neighbour in it. A triangle has rook multiplicity in {0,1,2,3,4,6}. The 36 neighbours outside a high form six disjoint triangular prisms.
2. In the disjoint-high branch, equality or full three-edge matching partitions the highs into classes of size one, two or three. A class of size two or three determines one actual canonical rook. Different classes have exactly one cross edge per pair of highs.
3. The triangle completing a cross edge between different high classes has multiplicity exactly two. Distinctness of its containing rooks is part of this assertion.
4. Canonical-rook intersection and ownership lemmas describe partial low rows. A partial class has two high rows and one nonhigh row. An arrow Q→S means that Q's low row is a column of S. The relevant directed components are IN-stars, with the corrected one-point intersection exclusions retained. A low row with one covered point has one singleton-high owner; a row covered by an arrow has the target class as owner.
5. A matching between disjoint canonical rooks with the indicated high endpoints is affine in a common F₃² coordinate system. This does not allow independent changes of labels on different interfaces. In particular, a result requiring a full endpoint is not applied to two partial rooks.

Items 3–5 have inherited paper and computer-assisted prerequisites. They are not claimed to follow merely from exact domination. The selected archive aliases `transport`, `supply`, `stars`, `one_point`, `canonical_intersection`, `affine`, `full_domain_cover`, `full_translation`, and `full_reflection` identify the exact scopes. Historical numerical conclusions in those notes are not imported wholesale.

## S3. Reducing the population to eight

Write cᵢ for the number of matching classes of size i. Thus H=c₁+2c₂+3c₃. For a high K in a class of size a_K, let b_K count external partial low rows met by K. At a vertex v of K, let r_K(v) count distinct cross-class contact triangles supplied there. These are actual triangles, not cross edges counted with multiplicity.

The exact supply decomposition and the three-contact exclusion give

\[
H-a_K-b_K=\sum_{v\in K}r_K(v),\qquad r_K(v)\le2.
\tag{S1}
\]

The three-contact exclusion is a paper argument in P9. Three contacts at a vertex force three companion rooks. Their corner-square interfaces respect the same high-edge diagonals. In common binary coordinates, the allowed maps have the form (a,b)↦(a,a+b)+t. Even return parity creates three common neighbours. Odd parity leaves one or three selected high contact lines. One line creates a multiplicity-two contact triangle in three distinct rooks. In the three-line case the eight physical markings reduce by row swaps to one marking. A forced companion triangle and exact domination then require an edge between different prism components of the central high. This is impossible. P9 includes all vertex identifications and the companion-separation count; no old 4096-case contact screen is used.

Summing (S1), using ∑b_K≤3c₂, gives

\[
H^2-9H+2c_1-c_2\le0.
\tag{S2}
\]

Since c₂≤H/2, H≤9. The refined ownership argument in P9 makes H=9 consist of three full classes. This refinement is needed; it does not follow from (S2) alone.

P8 excludes any selected three full classes, even in the presence of additional highs. In a synchronized affine chart there are 1161 regenerated marked labels. Necessary pair restrictions remove 1011; the remaining 150 actual 54-vertex boundaries all reach contradictions. The vertices are the three disjoint rooks and 27 distinct cross-edge completers. The other 45 vertices remain unrestricted. The closure rules use degree and common-neighbour upper quotas, high-cloud cubic degree, mate identities, high-contact rules and exact domination into complete named rooks. They do not require all neighbours to stay inside the 54-point boundary.

P8 has executable-audit evidence, including independently regenerated coverage and closures, but no separate complete derivation DAG. Its saved final witnesses do not by themselves justify every earlier inferred premise. This qualification is part of the evidence standard. P9 and P8 together give H≤8.

## S4. The exhaustive H=8 split

Assume H=8. Every singleton high owns a point on some partial low row: otherwise (S1) would require seven contacts at its three ports. Such a low row has coverage one, and one partial cannot serve two singleton owners. The foundational census therefore gives

\[
c_1+2c_2+3c_3=8,\quad c_1\le c_2,\quad c_2\ge1,\quad c_3\le2.
\tag{S3}
\]

The four possibilities are exactly

\[
(c_1,c_2,c_3)=(2,3,0),(1,2,1),(0,4,0),(0,1,2).
\tag{S4}
\]

This is an occurrence guarantee: any graph with eight disjoint highs must enter one of these cases. It is not a claim that any case is realizable.

Choose an indegree-zero partial Q with high rows x=1,2 and low row x=0. The IN-star structure ensures such a choice. The exact contact supply on the high rows becomes

\[
\sum_P 1_{D_P}(v)-\sum_J1_{E_J}(v)=p+f-2.
\tag{S5}
\]

Here D_P is another partial's missing-contact line, E_J a singleton's contact line, p=c₂−1 and f=c₃. When rooks intersect these are the prescribed column encodings of the actual overlap, not fictitious affine maps. A nonrow affine line is determined by its two high-row endpoints. Thus (S5) gives equal lines in case 121, parallel lines or a pencil in case 040, and equal endpoint multisets, with both pairings retained, in case 230.

One recurring paper lemma is essential: a high and a different triangle sharing a vertex cannot have the same projection into a rook disjoint from both. A line projection violates the one-root structure of a high prism; a transversal projection forces two contacts in a complete prism rook. F0 proves this general lemma before any H=8 case is excluded.

## S5. Complete finite coverage

The aliases refer to the frozen records and snapshot trees in the archive. They are stable identifiers for the evidence, not substitutes for the reductions.

| Population | Exhaustive reduction | Terminal evidence |
|---|---|---|
| 230 | Ownership 2+1 or 1+1 with an unowned partial. Equal-projection arguments remove repeated ownership and possible arrows, leaving three disjoint partials. One common chart retains both singleton signs. | E230 covers all 192 boundaries with direct common-neighbour, prism or domination contradictions. |
| 121 | The singleton owns exactly one partial. The other is disjoint, points to the full rook, or points to the owned partial. Corrected intersection rules exhaust these choices. | E121 is a paper exclusion using equal projection and full-rook contact bounds. |
| 040 with arrows | IN-stars and the indegree restriction leave two arrows, one arrow with two isolated partials, or no arrows. | A040 excludes two arrows on paper and all 288 one-arrow boundaries by direct certificates. |
| 040 disjoint | A parallel root is forced. A common chart keeps all four profile states and four maps per pair. | C040 covers 1728 pair labels, 354 compatible prefixes and 386 joins, yielding five forms. E040 excludes all 81 attachments per form, 405 total. |
| 012 with an arrow | The partial's low row has coverage three and points to a full rook; the second full rook is disjoint. S0 gives nine forms and the correct 39/51-point distinctions. | S1 eliminates L=0 and S0 L=2. S2/S3 cover all 816 L=1 corners: 628 local, 3 Hamming, 184 trace-checked exclusions, then 1 shared-witness paper contradiction. |
| 012 disjoint | Coverage zero makes the three rooks disjoint. Every interface used by X6 has a full endpoint. | The affine return split leaves translations and fixed-line reflections. T excludes translations; A/B/C/D below exclude all reflection forms. |

The 012 arrow and disjoint cases are exhaustive. With c₁=0 there is no singleton owner, with c₂=1 no other partial target, and a covered low row's owner must be a full class. The two full rooks cannot intersect because all their vertices lie on distinct highs.

### S5.1 The disjoint return

In one common F₃² chart the return has the form h(p)=Mp+t. Let L be the partial's low row and r_Q,r_S,r_T the transported high-row directions. The physical sole-contact rule gives, for p outside L,

\[
h(p)-p\notin r_Q\cup r_T\cup Mr_S.
\tag{S6}
\]

For rank(M−I)=2, the preimages of two forbidden directions are intersecting lines whose five-point union cannot lie in L. At rank one, fixed points must be exactly L; a nonidentity unipotent map violates (S6). Without fixed points, two forbidden three-point fibres would both have to be L. Rank zero leaves a nonzero translation in the remaining direction. Thus the only other case is a reflection fixing L pointwise.

For h(x,y)=(-x,y), L={x=0}, the complete 54 markings reduce to 24 by necessary pair restrictions and then to seven representatives by physical relabellings. Three raw-prism contradictions leave four forms, not three:

| Form | Partial Q | Full S | Full T |
|---|---|---|---|
| A | (1,0) | (2,1) | (2,1) |
| B | (1,3) | (2,0) | (2,1) |
| C | (1,3) | (2,1) | (2,1) |
| D | (1,0) | (2,1) | (2,3) |

Directions are 0=(1,0), 1=(0,1), 2=(1,1), 3=(1,2). Label points 9k+x+3y. Three fixed-coordinate triangles complete nine cross edges internally; the remaining eighteen have distinct exterior completers. This constructs the actual 45-point seed before deductions.

### S5.2 The exact terminal contradictions

**A.** Recorded chronological incidence deductions permit two counts of the same exterior triple intersection: 6−1−2−2−1=0 and 7−1−2−1−1−1=1. Every row and pair used is determined; twelve unused internal unknowns are not assigned arbitrarily.

**D.** The second common neighbour w of 0 and 19 and its edge completer z are forced and proved distinct from the old 45 points. The two possible Q-neighbours of z are 5 and 8. One gives three common neighbours; the other leaves w with no neighbour in a complete rook. The 47-point proof suffices; larger discovery models are not premises.

**C.** C0 covers the matching alternatives and identifies II with I by physical relabelling. C1 gives the integer contradiction 0=−1 for I/II. For III, only C2's accepted 312-support construction and 222/216 domains are used. C3 supplies the missing domains, a ninth rook and exactly 108 exterior supports. Each support has at least three vertices and so has binary occupancy. Sixty weighted count rows modulo 101 imply occupancy 51 for one support, impossible for a binary variable.

**B.** B0/B1 derive the 33-point boundary, the complete support domain and twelve named supports. B2 supplies six cross-completer edges and individual domains. B3 proves joint coverage and permits orbit summation of actual occupancies; it does not assume a symmetric completion. B4 verifies 142 semantic inequalities—117 signed count equalities, 24 support bounds and one edge bound—against all 1729 columns. Positive integer multipliers give nonnegative column coefficients and right side −125291340. This contradicts nonnegative occupancies. Table order, a numerical solver and a rank assertion are not premises.

**Translations.** The partial/full/full theorem T begins with all 27 common markings, removes 7 shared-direction and 9 grid-preserving cases, then excludes 8 of the remaining 11 by local deductions. The final three have complete domains of 189,195,195 supports and exact binary contradiction traces. The older three-full-class translation theorem is not substituted here.

All alternatives in (S4) are excluded. Together with H≤8 this establishes the retained computer-assisted H≤7 theorem under its disjointness hypothesis.

## S6. Proof dependencies

The proof graph is acyclic:

1. common cloud, rook, contact, intersection and transport foundations;
2. P9 and three-full-class coverage/P8;
3. F0 and the four-population split;
4. E121, E230, A040→C040→E040;
5. S0→S1→S2→S3;
6. X6→A,D,T; C0→C1 and C0→C2-prefix→C3; B0→B1→B2→B3→B4;
7. the final composition H7.

The archive includes all 25 named H7 audit records plus the composition and selected common foundations. The complete full commit/path/SHA256 registry is in the manifest. Every snapshot preserves its own relative paths. Different historical versions of a file are not silently collapsed.

The coverage checks use the following conventions.

- C2 establishes its completed prefix only. C3 covers the remaining cases.
- S3 starts with all 185 survivors of S2. S2 has a separate implementation check. Its individual inferences have not all been replayed independently.
- All four reflection families are included.
- T is the mixed partial/full/full theorem. Its 9,799 inference checks exceeded the administrative budget for that run.
- Use the corrected one-point intersection terminology in the archived notes.
- P8 relies on executable checks. Its rules and coverage matter as well as the final witnesses.

## S7. Checking the evidence

The [archive](supplement.zip) contains the proof snapshots, their source inventory and the matching ledger. The [manifest](supplement_manifest.json) records the exact paths, sizes and hashes. See the [reproduction guide](REPRODUCING.md) for the checks and their limits.

## S8. Scope

1. The selected dependency review explicitly adds fixed49, joint-W, mixed ownership and shared-Y proofs below canonical intersection; high projection and corner matching; and private-partition closure, mate-rook closure and transport below P8. The local matching Lean import chain and exact historical ledger are included. No concrete unavailable load-bearing proof artifact was identified in these scopes. The manifest separately records missing named artifacts and outward historical/comparison references; not every historical reference is a premise. This source review does not newly certify the mathematics of all inherited proofs.
2. One bounded fresh-directory P8 check reproduced its retained mathematical records (1161 candidates, 150 propagated boundaries, zero survivors); see REPRODUCING.md. No full H7 replay, fresh Lean run or complete portable replay wrapper is claimed.
3. P8 and the stated S2/S3 qualifications remain. Hash identity is not mathematical correctness, and several audits in one dependency chain do not constitute several external replications.
4. The public archive contains only our selected source and evidence. External files, including adapted copies, are referenced rather than redistributed. Some historical checkers therefore require separately retrieved dependencies; the public package is not a self-contained execution environment. LICENSES.md sets out the scope of the licences.

This is a computer-assisted proof. The evidence has not been reproduced end to end in a clean environment or formally verified.
