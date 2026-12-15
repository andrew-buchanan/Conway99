# High triangles in a hypothetical Conway 99-graph

**Andrew Buchanan · Research note 2 · 15 December 2026**

**At most 102 induced rook grids.** Imagine looking for nine points that form a three-by-three grid, with two points joined exactly when they share a row or column. This paper bounds the number of such grids in a hypothetical Conway graph. The first part gives an elementary restriction on the triangles they can share.

**Computer-assisted preprint.** We divide the proof into two cases. If two high triangles meet, [Appendix B](intersecting.md) gives at most seven highs and 91 rooks by counting alone. If the highs are pairwise disjoint, Section 5 and Appendix A give at most seven highs and 102 rooks using finite exclusions.

**Checking the proof.** The [supplement](supplement.md) gives the finite cases for Theorem 6. See the [evidence archive](supplement.zip) and [reproduction guide](REPRODUCING.md) for the scope of the checks. A complete independent replay of the supplement remains outstanding.

## Abstract

Let $G$ be a strongly regular graph with parameters $(99,14,1,2)$. A triangle is high if it belongs to six induced $3\times3$ rook graphs. We prove by an integer moment argument that any triangle anticomplete to a high belongs to at most three rooks. In particular, two highs cannot be anticomplete. For pairwise disjoint highs, full matching therefore partitions them into classes of size at most three, with each nontrivial class contained in one rook. We give the exact count of rooks meeting these classes. We also state the retained computer-assisted bound of seven pairwise disjoint highs, explain its exhaustive population reduction, and supply a frozen proof-and-evidence archive. The finite verification and its limitations are separated from the complete paper proof of the moment theorem. An elementary inventory covers the case of intersecting highs. Together the two cases give $H\le7$ and the computer-assisted bound $R\le102$. The weighted counting proof is given in an appendix, with finite evidence in the supplement, the [companion note](../double-partners/README.md) and the [local calculation](local.md). These results do not settle the existence of $G$.

## 1. Introduction and scope

The existence of a strongly regular graph with parameters $(99,14,1,2)$ is unresolved. Every vertex of such a graph has fourteen neighbours; adjacent vertices have one common neighbour and nonadjacent vertices have two. A *rook* is an induced nine-vertex graph in which two vertices are adjacent exactly when they share a row or column of a $3\times3$ array. Its six rows and columns are called its lines. Write $R$ for the number of rooks and $\rho(T)$ for the number containing a triangle $T$. A *high* is a triangle with $\rho(T)=6$. The possible rook frequencies satisfy $\rho(T)\in\{0,1,2,3,4,6\}$: no triangle belongs to exactly five rooks. Lemma [8](#r102-frequency) in Appendix [A](#app-r102) gives an elementary proof. Two vertex sets are *anticomplete* if they are disjoint and no edge joins them.

Ibrahim, LaFayette and McCall prove the published bound of 231 induced rooks and relate rook counts to two-neighbour bootstrap percolation [[6](#ref-ILM25); Theorem 4.19]. Reimbayev gives a lower bound for induced hexagons and a subsequent six-vertex count retaining a free configuration parameter [[8](#ref-R24), [9](#ref-R25)]; the conjectured equality in the former is not assumed here. Local completion and subgraph-counting approaches provide the setting for this work. Wilbrink and Brouwer used local counting in strongly regular graphs with $\lambda=1$ [[10](#ref-WB78)]; Lou and Murin obtained local exclusions for the Conway parameters [[7](#ref-LM)]. These works supply context; the moment proof below is given directly from the defining graph equations.

Davis calls these *full triangles*; we call them *high triangles*. Their computer-assisted results exclude intersecting full triangles and show that their matching components are pencils of rooks through a common full triangle [[5](#ref-D-disjoint), [3](#ref-D-pencil)]. Our anticomplete-triangle theorem gives a stronger restriction on the latter component structure: different rooks of such a pencil cannot each contain an additional high. The universal disjointness result remains Davis's separate contribution. We claim no earliest-priority conclusion from the dates of our internal research notes.

The main paper theorem is the following.

<a id="thm-main"></a>

**Theorem 1.**

If $H$ is high and a triangle $T$ is anticomplete to $H$, then $\rho(T)\le3$.

No assumption on $R$, on the total number of highs, or on a lattice shell enters this theorem. Section [3](#sec-proof) gives its complete proof. Section [5](#sec-seven) describes the separate computer-assisted result needed to bound the total number of pairwise disjoint highs by seven.

## 2. Rooks and triangle neighbourhoods

For a triangle $T$, write $C(T)=N(T)\setminus T$ for its exterior neighbourhood. Every vertex outside $T$ has at most one neighbour in $T$, since an edge of $T$ already has its unique triangle completer. Thus $C(T)$ has 36 vertices, in three arms of twelve according to their neighbour in $T$.

<a id="lem-basic"></a>

**Lemma 2.**

Every vertex outside a rook has exactly one neighbour in that rook. The graph induced by $C(T)$ is cubic: each vertex has one neighbour in each of the three arms, including its own. A vertex outside $T\cup C(T)$ has exactly six neighbours in $C(T)$.

**Proof.**

An exterior vertex cannot meet two adjacent rook vertices, whose common neighbour is already inside the rook, or two nonadjacent rook vertices, whose two common neighbours are already inside it. There are $9(14-4)=90$ edges from the rook to the ninety exterior vertices, proving exact domination.

The neighbourhood of a graph vertex is seven disjoint edges: every one of its neighbours has exactly one neighbour within that neighbourhood. This gives the own-arm mate of a point $x\in C(T)$. For either other vertex $t\in T$, the nonedge $xt$ has as one common neighbour the root of $x$'s arm. Its other common neighbour is the unique neighbour of $x$ in the arm rooted at $t$. Finally, a point missing $T$ has two common neighbours with each of its three vertices; the six are distinct and belong to $C(T)$. ∎

A rook through $T$ contributes a six-vertex triangular prism in $C(T)$. Its internal degree is three, so it is a whole component of the cubic graph $G[C(T)]$. Distinct rooks through $T$ contribute different components. Consequently $\rho(T)\le6$, and a high has precisely six such prism components. Every edge in a high's cloud completes either at a root vertex (a rung edge) or inside one of its two triangular faces (a face edge).

<a id="sec-proof"></a>

## 3. The common-cloud moment argument

Fix anticomplete triangles $T,H$, with $H$ high, and put

$$
S=C(T)\cap C(H),\quad X=C(T)\setminus S,\quad
 Y=C(H)\setminus S,
$$

$$
Z=V(G)\setminus(T\cup H\cup S\cup X\cup Y).
$$

The nine pairs in $T\times H$ are nonedges. Their eighteen common neighbours are distinct, since a cloud vertex has a unique neighbour in each root triangle. Hence

<a id="eq-sizes"></a>

$$
|S|=|X|=|Y|=18,\qquad |Z|=39.
$$

**Equation (1).**

Each point of $T$ has one neighbour in each of the six rooks through $H$. These neighbours lie in the corresponding prism and are distinct for the three points of $T$. Each prism therefore contains exactly three points of $S$. A triangular prism has independence number two; its three-point sections have precisely the following types. Let $t,p,e$ count them.

| Section type | Degrees within $S$ | $S$-degrees of its $Y$-complement |
| --- | --- | --- |
| $K_3$ | $2,2,2$ | $1,1,1$ |
| $P_3$ | $2,1,1$ | $1,2,2$ |
| $K_2\sqcup K_1$ | $1,1,0$ | $2,2,3$ |

Thus $t+p+e=6$. In particular, neither isolated points in $G[S]$ nor vertices with three neighbours in $S$ may be discarded.

Every $s\in S$ has its own-$T$-arm mate in $X$. If the mate were in $S$, their edge would complete both in $T$ and in $H\cup C(H)$, contrary to $\lambda=1$. The mate involution injects $S$ into $X$ and is a bijection by [(1)](#eq-sizes). Every point of $X$ therefore has between one and three neighbours in $S$. Define

$$
\Delta=\sum_{s\in S}(2-d_S(s))=2p+4e,
 \qquad g=|\{x\in X:d_S(x)=3\}|.
$$

Since $G[C(T)]$ is cubic, there are $18+\Delta$ edges from $S$ to $X$. The numbers of points of $X$ with $S$-degree $1,2,3$ are respectively

<a id="eq-xprofile"></a>

$$
18-\Delta+g,\qquad\Delta-2g,\qquad g.
$$

**Equation (2).**

We also have

<a id="eq-tbound"></a>

$$
t\ge\rho(T).
$$

**Equation (3).**

Indeed, in each prism belonging to a rook through $T$, the three points selected by $H$ are distinct and lie in $S$. They contain an edge, since the prism has independence number two. The edge cannot be a rung of the $T$-prism: its completer would be in $T$, whereas an edge of the high cloud completes in $H\cup C(H)$. The selected endpoints have different $H$-ports, so their edge is a face edge in the $H$-prism too. Its unique completer lies in both clouds and is the third selected point. Thus the three points form a whole triangular section. Different $T$-prisms cannot use one $H$-prism, which contains only three points of $S$.

For $s\in S$ with $d_S(s)=r$, direct degree counting gives $d_Z(s)=6+r$: there are two root neighbours and $3-r$ neighbours in each exclusive cloud. For $v\in X\cup Y$ with $d_S(v)=k$, it gives $d_Z(v)=4+k$. For $z\in Z$, let $x_z=d_S(z)$. Lemma [2](#lem-basic) gives six neighbours in each root cloud, so

<a id="eq-first"></a>

$$
d_Z(z)=2+x_z,\qquad \sum_{z\in Z}x_z=144-\Delta.
$$

**Equation (4).**

Let $M$ be the adjacency matrix of $G[Z]$, and define weighted neighbour counts, for $z\in Z$, by

$$
\begin{aligned}
a_z&=\sum_{s\in N(z)\cap S}(2-d_S(s)),\\
 b_z&=\sum_{v\in N(z)\cap X}(d_S(v)-1),\qquad
 c_z=\sum_{v\in N(z)\cap Y}(d_S(v)-1).
\end{aligned}
$$

These weights include the value two. If $A$ is the adjacency matrix of $G$, its defining equations give $A^2=12I-A+2J$. The number of two-step walks from $z$ to $S$ is therefore $36-x_z$. The contribution with middle vertex outside $Z$ is $12-a_z+b_z+c_z$: the numbers of $X$- and $Y$-neighbours of $z$ are both $6-x_z$. It follows that

<a id="eq-walk"></a>

$$
Mx=24\mathbf1-x+a-b-c.
$$

**Equation (5).**

The profile table, [(2)](#eq-xprofile), and $d_Z=6+r$ or $4+k$ give

<a id="eq-weights"></a>

$$
\sum a_z=7\Delta-2e,\qquad
 \sum b_z=6\Delta+2g,\qquad
 \sum c_z=6\Delta+2e.
$$

**Equation (6).**

For example, an isolated point of $S$ contributes $2\cdot6$ to the first sum; a point of $X$ with three $S$-neighbours contributes $2\cdot7$ to the second. Summing [(5)](#eq-walk) and using the symmetry of $M$ and [(4)](#eq-first) yields

$$
\sum_{z\in Z}x_z^2=504-2\Delta-4e-2g.
$$

Consequently

<a id="eq-moment"></a>

$$
\boxed{\displaystyle
 \sum_{z\in Z}\frac{(x_z-3)(x_z-4)}2=5p+8e-g-18.}
$$

**Equation (7).**

Every summand is nonnegative because $x_z$ is an integer. Combining this with [(3)](#eq-tbound) proves

$$
18\le5p+8e-g\le8(p+e)\le8(6-\rho(T)).
$$

As $\rho(T)$ is integral, $\rho(T)\le3$. This proves Theorem [1](#thm-main). $\square$

## 4. The arrangement of disjoint highs

<a id="lem-contacts"></a>

**Lemma 3.**

A triangle disjoint from a high has either zero, one or three edges to it. In the three-edge case the edges form a matching, and the triangle is a face of a prism in the high's cloud.

**Proof.**

The edges between two disjoint triangles form a partial matching by $\lambda=1$. If two exist, their endpoints in the high's cloud are adjacent and have different root ports. Their edge is therefore a face edge of one prism. Its unique completer is the third vertex of the other triangle, giving the third contact and the whole face. ∎

<a id="cor-classes"></a>

**Corollary 4.**

Suppose all highs are pairwise disjoint. Equality together with full three-edge matching is an equivalence relation on them. Each class has size at most three. A class of size two or three lies in a unique rook, as parallel lines. Highs in different classes have exactly one cross edge.

**Proof.**

Two highs cannot be anticomplete by Theorem [1](#thm-main). All high partners of a fixed high are triangular faces in its six prism components. Partners in different components would be anticomplete. They therefore occupy one component, which has just two triangular faces. Those faces are fully matched to each other. This proves transitivity and the class bound. The rook is unique because the three matching edges have unique completers. Lemma [3](#lem-contacts) proves the last claim. ∎

Let $H$ now denote the number of highs, and let $c_i$ count their classes of size $i$. Thus $H=c_1+2c_2+3c_3$ and $c=c_1+c_2+c_3$.

<a id="cor-rookcount"></a>

**Corollary 5.**

Under the same disjointness hypothesis, the number of rooks containing at least one high is exactly

$$
6c_1+11c_2+16c_3=5H+c.
$$

In particular, $R\ge5H+c$.

**Proof.**

For a class of size two or three, its canonical rook is the only rook counted more than once among its six-per-high incidences. The numbers of distinct rooks are consequently $6$, $12-1$, and $18-2$. A rook containing highs from different classes would make those disjoint lines parallel and hence fully matched, a contradiction. ∎

Davis obtains the same counting inequality for the broader pencil classification [[3](#ref-D-pencil)]. The difference is structural, rather than a new inequality: the anticomplete-triangle theorem eliminates pencils with additional highs in more than one of their rooks. Davis’s stronger theorem [[5](#ref-D-disjoint)] would make the disjointness hypothesis automatic. We use Corollaries [4](#cor-classes) and [5](#cor-rookcount) only in the disjoint case.

<a id="sec-seven"></a>

## 5. The seven-high bound and its finite supplement

<a id="thm-seven"></a>

**Theorem 6 (Computer-assisted).**

If the high triangles of $G$ are pairwise disjoint, then their number is at most seven.

Theorem [6](#thm-seven) uses additional contact and intersection lemmas and finite exclusions. Their selected proof and finite-evidence records are identified in the accompanying supplement, which states its source-coverage and replay qualifications explicitly. These ingredients are not consequences of the moment inequality alone. The complementary case is proved separately in [Appendix B](intersecting.md).

Here we explain the logical reduction and the precise role of the finite part.

Call a size-two class *partial* and a size-three class *full*. These adjectives describe classes, not Davis's full triangles. A partial class has a canonical rook with two high rows and one nonhigh row. For a high $K$ in a class of size $a_K$, let $b_K$ count the external partial low rows met by $K$, and let $r_K(v)$ count the distinct cross-class contact triangles at $v\in K$. The contact lemmas in the supplement establish

<a id="eq-supply"></a>

$$
H-a_K-b_K=\sum_{v\in K}r_K(v),\qquad r_K(v)\le2,
 \qquad \sum_K b_K\le3c_2.
$$

**Equation (8).**

The bound two is a geometric lemma, not the elementary statement that a triangle has two other vertices. The proof keeps the actual companion rooks and their common corner matchings. Summing [(8)](#eq-supply) gives

$$
H^2-9H+2c_1-c_2\le0,
$$

and hence $H\le9$, since $c_2\le H/2$. The refined contact argument forces $H=9$ to consist of three full classes. A separate finite exclusion of three full classes therefore gives $H\le8$.

At $H=8$, the canonical-intersection and ownership lemmas give

$$
c_1+2c_2+3c_3=8,\qquad c_1\le c_2,\qquad c_2\ge1,
 \qquad c_3\le2.
$$

The remaining populations are exactly

<a id="eq-fourcases"></a>

$$
(c_1,c_2,c_3)=(2,3,0),(1,2,1),(0,4,0),(0,1,2).
$$

**Equation (9).**

The supplement gives the cover and exclusions for every population:

| Population | Required exclusion and evidence |
| --- | --- |
| $(2,3,0)$ | Shared ownership and projection reduce to 192 actual boundaries; direct common-neighbour, prism and rook contradictions. |
| $(1,2,1)$ | Paper exclusion of all three permitted relations between the unowned partial rook and the other canonical rooks. |
| $(0,4,0)$ | Intersecting and disjoint canonical-rook cases: the arrow cases, then five surviving forms and their 405 attachments. |
| $(0,1,2)$ | Both arrow targets; all 816 corner cases. For disjoint rooks, translations and all four retained reflection families are covered. |

The occurrence reduction [(9)](#eq-fourcases) and the covered exclusions prove Theorem [6](#thm-seven). The supplement separates paper arguments, finite domain generators, inference checks and recorded outputs. In particular it retains the corrected fourth reflection family and does not use superseded incomplete runs as complete exclusions.

**Verification status.**

This preprint presents the retained computer-assisted theorem with its frozen source and evidence archive. The package has not been newly replayed end-to-end in a clean environment. Some finite leaves use executable checking and recorded independent implementations rather than standalone formal derivation certificates. The supplement states the exact scope of these checks and outstanding reproduction checks. Hash checks establish the identity of files, not the truth of their mathematical claims. The paper proof of Theorem [1](#thm-main) is independent of every finite leaf in this section.

<a id="sec-r102"></a>

## 6. At most seven high triangles and at most 102 rooks

<a id="thm-r102"></a>

**Theorem 7 (Computer-assisted).**

A strongly regular graph with parameters $(99,14,1,2)$ contains at most seven high triangles and at most 102 induced rooks.

The additional counting argument is given in Appendix [A](#app-r102). It uses Davis's corrected crossing-witness method [[2](#ref-D-DP), [1](#ref-D104)], our [repeated-counting proof](../double-partners/README.md) of their double-witness exclusion, and a [direct check of the local inequality](local.md). These ingredients are separate from the high-triangle moment theorem. Together they give, when highs are pairwise disjoint,

<a id="eq-102"></a>

$$
117R+S+K=11880+24H,\qquad S\ge0,\quad K\ge0.
$$

**Equation (10).**

The appendix defines both slacks and proves the identity and their nonnegativity from the stated finite lemmas.

**Proof.**

**Case 1. Two highs meet.** Choose any such pair. The [inventory in Appendix B](intersecting.md) counts all rooks, including those missing the common vertex, and gives $R\le91$. It also gives $H\le7$ for the entire graph. This case uses neither (10) nor the local computational bounds in Appendix A.

**Case 2. Highs are pairwise disjoint.** This includes zero or one high. Theorem [6](#thm-seven) gives $H\le7$. Equation [(10)](#eq-102) implies

$$
117R\le11880+24\cdot7=12048<12051=117\cdot103.
$$

Since $R$ is an integer, $R\le102$. ∎

These cases exhaust all graphs under consideration. The high bound is essential for the rounding in Case 2. Replacing seven by eight would not suffice.

**Comparison with Davis.** Davis [[5](#ref-D-disjoint)] proves the stronger assertion that Case 1 is impossible. Our count allows Case 1 and uses no disjointness theorem. We use Davis’s crossing method and give their equal-defect argument in full [[11](#ref-D-defect)]. The proof does not assume the bound of 104.

## Acknowledgments and verification disclosure

We acknowledge Cinna Davis's Conway99 project [[4](#ref-D-project)] and its explicit computational proof records. Davis calls these *full triangles*; we call them *high triangles*. Earlier local-completion, subgraph-counting and percolation work is credited in the introduction.

The research and exposition were developed through substantial collaboration between Andrew Buchanan and OpenAI's ChatGPT/Codex systems. AI systems participated in proposing arguments, finding corrections, drafting proofs and conducting separate-agent checks. This assistance extends beyond copyediting. Andrew Buchanan takes responsibility for this publication. Separate-agent checks are not external human peer review. No formal verification of this whole paper is claimed.

<a id="app-r102"></a>

## Appendix A. The weighted rook count

This appendix proves the counting identity used in Theorem [7](#thm-r102). Its combinatorial part follows Davis's corrected crossing-witness method [[2](#ref-D-DP)]. Lemma 9 is proved in the companion note and Lemma 10 is proved in the [local calculation](local.md). Throughout this appendix the highs are pairwise disjoint. The case where this hypothesis fails is covered by [Appendix B](intersecting.md).

### A.1. Local geometry and the frequency gap

We first record the elementary geometry needed for the count. Distinct rooks intersect in zero vertices, one vertex, or a triangle. Indeed, two common nonadjacent vertices force their two common neighbours, then the unique completers of the four resulting square edges, and finally the ninth rook vertex. Two rooks sharing a nonedge therefore coincide. A common edge forces its unique triangle; any further common vertex has a nonedge to that triangle and again forces coincidence. Two perpendicular lines through a point determine at most one rook: the remaining four points are the second common neighbours of the four pairs of noncentral points on the two lines. These statements concern actual induced rooks, counted once as vertex sets.

<a id="r102-frequency"></a>

**Lemma 8.**

Every triangle has frequency in $\{0,1,2,3,4,6\}$.

**Proof.**

Lemma [2](#lem-basic) shows that each containing rook contributes a whole six-vertex prism component of the cubic cloud $C(T)$, so the frequency is at most six. Suppose five such components have been found. The six remaining cloud vertices form a cubic induced subgraph $L$, with two vertices in each arm. Its own-arm edges are mates and its cross-arm edges are perfect matchings. A vertex outside $T\cup C(T)$ has six cloud neighbours. Exact domination by each of the five containing rooks uses one in each of the five prism components; hence it has exactly one neighbour in $L$.

Take a cross-arm edge of $L$. Its unique triangle completer cannot be in $T$ (the endpoints have different root ports), in one of the five prism components (these are whole cloud components), or outside $T\cup C(T)$ (where no vertex has two contacts in $L$). It is therefore in $L$. It must lie in the third arm: a completer in either endpoint arm would give the opposite endpoint two neighbours in that arm. Thus the cross-arm matchings form two transverse triangles. The three own-arm mate edges match their corresponding ports. Together with $T$ these six vertices form a sixth actual rook. Frequency five is impossible. ∎

At a vertex $p$, the seven triangles through $p$ will be called its *axes*. Define a simple graph $D_p$ on these seven axes: an edge records the rook having those two axes as its perpendicular lines at $p$. The uniqueness just proved makes this graph simple, and the degree of the axis $T$ is exactly $\rho(T)$. Write

$$
e_p=|E(D_p)|,\quad m_p=\#\{\text{unordered disjoint edge pairs in }D_p\},
$$

$$
a_p=\#\{\text{degree-one axes}\},\quad
 b_p=\#\{\text{degree-two axes}\},\quad
 f_p=\#\{\text{degree-six axes}\}.
$$

Each rook has nine vertices and each high has three, so

<a id="r102-incidences"></a>

$$
\sum_p e_p=9R,\qquad \sum_p f_p=3H.
$$

**Equation (11).**

### A.2. The two finite inputs

The following two finite results are additional inputs to the count.

<a id="r102-dp"></a>

**Lemma 9 (Double-witness exclusion; computer-assisted).**

Let $\rho(T)=2$, fix $a\in T$, and choose one of the two neighbours of $a$ outside $T$ in each of the two rooks containing $T$. At most one two-edge triangle partner of $T$, with unmatched point $a$, has both chosen vertices as crossing centres in the sense defined below.

**Proof.** Davis proved this exclusion [[2](#ref-D-DP)]. The [companion note](../double-partners/README.md) gives a shorter computational proof. If two partners shared both centres, the two centres would have just one common neighbour besides $a$. Both partners would contain this point. That gives six grids on 38 marked points. Whenever a list of incompatible demands uses up all the places for outside neighbours of a marked point, every proposed neighbour serving none of the list can be discarded. Repeating this count rejects all 919,143 possible marked arrangements. The companion note proves the rule and gives two complete implementations. ∎

<a id="r102-load"></a>

**Lemma 10 (Local inequality, computer-assisted).**

If at most one high passes through $p$, then

$$
(e_p-11)^2-1-a_p+2f_p\ge0.
$$

**Proof.** Write $e=e_p$, $a=a_p$ and $f=f_p$. At most $a$ edges meet leaves, so $e\le a+\binom{7-a}{2}$. Seven leaves are impossible by parity. Thus $e=9$ forces $a\le3$ and $e=13$ forces $a\le1$, which suffice. For $e\le8$ or $e\ge14$ even $a\le7$ suffices.

For $e=10,11,12$, consider only diagrams with $f\le1$, no degree five and a negative left side. There are respectively 37, 64 and 3 up to relabelling. In 98 diagrams we can choose a rook through $p$ and rule out the diagram by counting the places available for common neighbours around that rook. The other six fall to hand arguments, including Davis’s equal-defect argument [[11](#ref-D-defect)]. The [full proof and reproducible checks](local.md) give the enumeration, the counting test and all six exceptions. ∎

### A.3. Triangle partners and actual crossing witnesses

For a triangle $T$, let $c_T$ count disjoint triangle partners joined to $T$ by three edges, and put $s_T=12-c_T$. Edges between disjoint triangles form a matching. There are 36 cross-arm edges in $C(T)$. Each such edge has a unique triangle completer, either in the third arm or outside the cloud. (It cannot be in either endpoint arm, by its matching property.) Consequently these edges partition into three per three-edge partner and one per two-edge partner. The number of two-edge partners is exactly $36-3c_T=3s_T$.

A containing rook contributes its two parallel lines as distinct three-edge partners of $T$. Different rooks contribute different whole prism components. Thus, for $d=\rho(T)$,

<a id="r102-partners"></a>

$$
c_T\ge2d,\qquad 0\le s_T\le12-2d.
$$

**Equation (12).**

This inequality does not assume that every three-edge partner completes to a rook.

Consider two rooks $Q,U$ meeting only at $p$. Their axis edges in $D_p$ are disjoint, and conversely every disjoint edge pair gives such rooks. In each rook the four points nonadjacent to $p$ induce a square. A far point of $Q$ cannot meet a near point of $U$: that would give it and $p$ a third common neighbour, in addition to their two in $Q$. Exact domination therefore matches the two far squares bijectively. Under this matching their two four-cycle edge sets have either two or four common edges. To see this, each four-cycle is the complement of one of the three perfect matchings of the complete graph on four labels.

Each common edge gives an induced crossing square with one side in each rook and the other two sides in the matching. Complete its two internal sides to triangles $T$ and $T'$. Their tips $a,b$ lie on distinct axes through $p$, and are nonadjacent. There are exactly two edges between $T$ and $T'$: each tip already has its one contact $p$ in the other rook. We call $p$ a *crossing centre* of this two-edge triangle pair, provided these actual rooks exist.

For a fixed two-edge pair its unmatched points $a,b$ determine at most two possible centres, since every centre belongs to $N(a)\cap N(b)$. The pair and the centre determine the rooks uniquely. For example, $T$ and the unique triangle on the edge $ap$ are perpendicular lines of the first rook, so the preceding uniqueness argument applies. Thus no centre is counted several times through formal choices of rooks. Moreover, two centres for the same partner of $T$ must use different rooks on $T$. Otherwise its unmatched point $b$, exterior to that rook, would meet both centres, violating exact domination.

Let $W_T$ be the number of crossing centres at the $T$ end of all its two-edge partners. Put $M=\sum_p m_p$, and let $\beta$ count unordered one-point rook pairs whose far-square matching preserves four edges. The total number of crossing squares is $2M+2\beta$. Counting each at its two triangle ends gives the exact identity

<a id="r102-crossings"></a>

$$
\sum_T W_T=4M+4\beta.
$$

**Equation (13).**

All sums over $T$ include every triangle, including those in no rook.

Put $q_d=\min(2,d)$. Each partner of a frequency-$d$ triangle has at most $q_d$ witnesses, by the centre and containing-rook bounds. At $d=2$, a partner receiving two witnesses specifies one of the twelve fixed data in Lemma [9](#r102-dp); distinct such partners cannot use the same data. Therefore

$$
W_T\le3q_d s_T,\qquad
 W_T\le3s_T+12\quad\text{if }d=2.
$$

These constrain the same actual witnesses. Issue the capacity

<a id="r102-capacity"></a>

$$
B_T=3q_d(12-2d)\quad(d\ne2),\qquad B_T=36\quad(d=2).
$$

**Equation (14).**

Equations [(12)](#r102-partners) and [(14)](#r102-capacity) imply $W_T\le B_T$. At $d=2$ the improved bound is $3s_T+12\le3\cdot8+12=36$, rather than the uncorrected capacity 48. The capacities for $d=0,1,2,3,4,6$ are respectively $0,30,36,36,24,0$.

### A.4. The corrected weight and its nonnegative slack

Define the corrected root weight

<a id="r102-weight"></a>

$$
\omega_p=2m_p-\sum_{T\ni p}q_{\rho(T)}(6-\rho(T))+2b_p.
$$

**Equation (15).**

In any simple graph, an unordered pair of edges is either disjoint or has a unique common endpoint. Hence

$$
2m_p=e_p(e_p-1)-\sum_{T\ni p}\rho(T)(\rho(T)-1).
$$

For each allowed degree $d$, direct expansion gives

$$
d(d-1)+q_d(6-d)-2\mathbf1_{d=2}
   =4d+\mathbf1_{d=1}+6\mathbf1_{d=6}.
$$

Using $\sum_{T\ni p}\rho(T)=2e_p$ in [(15)](#r102-weight) therefore yields

<a id="r102-expanded"></a>

$$
\omega_p=e_p(e_p-9)-a_p-6f_p.
$$

**Equation (16).**

Each triangle has three vertices. The capacity in [(14)](#r102-capacity) equals $6q_d(6-d)$ with a subtraction of twelve when $d=2$. It follows exactly that

$$
\sum_T B_T=2\sum_p\sum_{T\ni p}q_{\rho(T)}(6-\rho(T))
                 -4\sum_p b_p,
 \qquad \sum_T B_T-4M=-2\sum_p\omega_p.
$$

Define $K=-\sum_p\omega_p$. Combining with [(13)](#r102-crossings) gives

<a id="r102-K"></a>

$$
2K=\sum_T(B_T-W_T)+4\beta\ge0.
$$

**Equation (17).**

Thus the correction is part of one shared capacity count; it is not an additional independent supply of witnesses.

Assume now that highs are pairwise disjoint, so $f_p\le1$. Define

<a id="r102-sigma"></a>

$$
\sigma_p=120+8f_p+\omega_p-13e_p
          =(e_p-11)^2-1-a_p+2f_p.
$$

**Equation (18).**

The right side of [(18)](#r102-sigma) is precisely the expression in Lemma [10](#r102-load). Hence every point contributes a nonnegative amount.

Let $S=\sum_p\sigma_p\ge0$. Summing [(18)](#r102-sigma) over the 99 vertices and using [(11)](#r102-incidences) proves

<a id="r102-final"></a>

$$
\boxed{117R+S+K=11880+24H,\qquad S\ge0,\quad K\ge0.}
$$

**Equation (19).**

Theorem [6](#thm-seven) now gives $117R\le11880+24\cdot7=12048<117\cdot103$, hence $R\le102$ under the disjointness hypothesis.

**Scope of the computations.** Theorem [6](#thm-seven) supplies the bound on highs. Lemma [9](#r102-dp) uses the [double-partner checkers](../double-partners/README.md#reproduction). Lemma [10](#r102-load) uses the [local checkers](local.md#reproduction). Both lemmas can be checked using the source files included here.

## Appendix B. When two high triangles meet

[Read the proof and full inventory](intersecting.md). It counts rooks through the common vertex and assigns every other rook to one of its fourteen neighbours. The resulting bounds hold even if there are further intersections elsewhere.

## References

<a id="ref-D104"></a>

**[1]** Cinna Davis. At most 104 grids. Conway's 99-graph project, unrefereed research note, 2026. Revision 14273672; accessed 4 December 2026. [Source](https://github.com/1337isnot1337/conway-99/blob/142736721631af16126eda0ad5b97322f12685f9/research/grids-and-triangles/104-grid-bound.md).

<a id="ref-D-DP"></a>

**[2]** Cinna Davis. At most 105 grids. Conway's 99-graph project, unrefereed research note, 2026. The double-partner witness exclusion; revision 14273672, accessed 4 December 2026. [Source](https://github.com/1337isnot1337/conway-99/blob/142736721631af16126eda0ad5b97322f12685f9/research/grids-and-triangles/double-partner-witness.md).

<a id="ref-D-pencil"></a>

**[3]** Cinna Davis. Components of full triangles are pencils. Conway's 99-graph project, unrefereed research note, 2026. The pencil theorem was introduced on 19 November 2026; revision 14273672, accessed 4 December 2026. [Source](https://github.com/1337isnot1337/conway-99/blob/142736721631af16126eda0ad5b97322f12685f9/research/grids-and-triangles/eight-triangle-cover.md).

<a id="ref-D-project"></a>

**[4]** Cinna Davis. Conway's 99-graph project. Project website, 2026. [Source](https://itsdavis.com). See the individually cited immutable research notes for theorem statements and computational evidence.

<a id="ref-D-disjoint"></a>

**[5]** Cinna Davis. Full triangles are pairwise disjoint. Conway's 99-graph project, unrefereed research note, 2026. Revision 14273672; accessed 4 December 2026. [Source](https://github.com/1337isnot1337/conway-99/blob/142736721631af16126eda0ad5b97322f12685f9/research/grids-and-triangles/two-full-axes.md).

<a id="ref-ILM25"></a>

**[6]** Rayan Ibrahim, Hudson LaFayette, and Kevin McCall. Minimum 2-percolating sets in 2-connected, diameter 2 graphs. *Australasian Journal of Combinatorics*, 93(1):60–89, 2025. [Source](https://ajc.maths.uq.edu.au/pdf/93/ajc_v93_p060.pdf).

<a id="ref-LM"></a>

**[7]** Suzy Lou and Max Murin. On the strongly regular graph of parameters (99,14,1,2). MIT PRIMES-USA manuscript, hosted in the 2014 collection, 2014. [Source](https://math.mit.edu/research/highschool/primes/materials/2014/Lou-Murin.pdf).

<a id="ref-R24"></a>

**[8]** Reimbay Reimbayev. The lower bound for number of hexagons in strongly regular graphs with parameters $\lambda=1$ and $\mu=2$. *e-Journal of Analysis and Applied Mathematics*, 2024:1–14, 2024. DOI: [Source](https://doi.org/10.62780/ejaam/2024-001).

<a id="ref-R25"></a>

**[9]** Reimbay Reimbayev. The subgraphs of order six of the family of strongly regular graphs with parameters $\lambda=1$ and $\mu=2$, 2025. arXiv:2508.03377v2, 3 November 2025. [Source](https://arxiv.org/abs/2508.03377v2).

<a id="ref-WB78"></a>

**[10]** H. A. Wilbrink and A. E. Brouwer. A (57,14,1) strongly regular graph does not exist. Report ZW 121/78, Mathematisch Centrum, December 1978. [Source](https://ir.cwi.nl/pub/6822/6822D.pdf).

<a id="ref-D-defect"></a>

**[11]** Cinna Davis. Ten-grid bound. Conway’s 99-graph project, unrefereed research note, 2026. [Equal defects on two disjoint missing pairs](https://github.com/1337isnot1337/conway-99/blob/a1c4847aee2e69e1f5e25bd2c30c203d991c793d/research/grids-and-triangles/ten-grid-bound.md).
