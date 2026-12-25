# At most 16 classes of closed walks in Conway’s 99-graph after filling triangles and squares

Andrew Buchanan and OpenAI Codex

Conway’s problem asks whether a strongly regular graph $G$ with parameters $(99,14,1,2)$ exists: a graph on 99 vertices, each of degree 14, with one common neighbour for adjacent vertices and two for distinct nonadjacent vertices. All statements here assume such a graph exists. Let $A$ be its adjacency matrix, $I$ the identity and $J$ the all-ones matrix. Counting walks of length two gives $A^2+A=12I+2J$.

**From a graph to a cell complex.** To make a graph, we choose which pairs of vertices to join by edges. We can generalize this idea to a second dimension by choosing which cycles to fill in with faces.

![A square and a triangle sharing an edge, first unfilled, then with the square filled, then with both filled.](filling-cycles.svg)

**Figure 1.** All three drawings have the same five vertices and six edges. Only the choice of faces changes. The square and the triangle share an edge. In the last drawing their faces meet along that edge.

We assume basic familiarity with topology. For an introduction to cell complexes, fundamental groups and covering spaces, see Hatcher [4].

Following Davis [1], fill in every triangle and every square of $G$ with a disk. Write $X$ for the resulting complex, $Q$ for its fundamental group and $\Lambda$ for the graph of its universal cover. Each vertex of $G$ has $|Q|$ lifts in $\Lambda$. How large can this number be?

**Theorem 1.** $|Q|\le 16$.

The [proof in Cinna Davis’s collection](https://github.com/1337isnot1337/solved-conjectures/blob/56d5adbfe47def63c077c7daab74a20d5c783ebe/research/conway-99-holonomy/covers.md) gives the general bound 22 and the stronger bound 14 when there are no triangular prisms. We use the matching of neighbours along an edge and the weighted count of distance levels from [1, §§6–7]. The prism-free argument gains one unit in the distance comparison from level two onwards. We allow prisms and bound how often equality can persist. Already at distance two, equality requires two particular edges of a square of possible labels. Counting these edges sharply limits the number of points where equality persists at greater distances.

**What the bound counts.** Fix a starting vertex. Two walks returning to it count as the same if one can be changed into the other by a sequence of the following moves, in either direction.

* Delete an immediate backtrack $a,b,a$.
* Replace two sides of a triangle by its third side.
* Replace two successive sides of a square by the other two sides.

These are the edge-path relations for $X$ [1, 4]. The classes form $Q$ under concatenation. Thus the theorem allows at most sixteen classes, including the class of the stationary walk. It leaves open whether every closed walk belongs to that one class.

**Plan of the proof.** We count vertices of $\Lambda$ by distance from a chosen vertex. A comparison of distances along an edge gives an inequality. The key is to bound how often equality can occur. Counts of prisms and rooks give the first restriction at distance two. A bound on cliques then carries that restriction to greater distances.

## 1. Distance in the universal cover

Fix a point $o$ in $\Lambda$ and measure graph distance from $o$. At a point $v$ of distance $i$, let $c(v)$ and $b(v)$ count neighbours at distances $i-1$ and $i+1$. Put
$$
\delta(v)=14-3i-b(v)+c(v). \tag{1}
$$
Call $v$ tight if $\delta(v)=0$. The root is tight.

Consider an edge $xy$ from level $i-1$ to level $i$. The closed neighbourhoods have three points in common, namely $x,y$ and the third vertex of their triangle. The twelve remaining points on each side match along edges. Indeed a neighbour $p$ of $x$ outside the triangle has, with $y$, a second common neighbour besides $x$ in the base graph. The resulting square lifts closed. The reverse construction gives the inverse matching.

The sum of distances over a closed neighbourhood at level $i$ is $15i+b-c=12i+14-\delta$. It increases by at most twelve across $xy$, one for each matched pair. Thus $\delta(y)\ge\delta(x)$, with equality precisely when every match increases the distance by one. Each predecessor of $x$ matches to a predecessor of $y$ distinct from $x$. Hence $c(y)\ge c(x)+1$. In particular $c\ge i$, $\delta\ge0$, and $3i\le14+c\le28$. The cover is finite.

**Lemma 1.** A tight point at level $i$ has exactly $i$ predecessors. They are pairwise nonadjacent. Its neighbours at the same level are exactly the third vertices of the triangles on the incoming edges.

*Proof.* Every predecessor is tight. At level one the assertion follows from the unique triangle on an edge. Inductively the third vertex on $xy$ cannot be at the level of $x$. Otherwise that horizontal edge at $x$ would already have a triangle completed below by induction. So the third vertex is at the level of $y$. The matching increases distances by one, giving precisely $x$ and the $i-1$ matches of its predecessors as predecessors of $y$. Applying the same argument to each incoming edge proves pairwise nonadjacency and gives $i$ distinct horizontal neighbours. Since $\delta=0$ and $c=i$, there are only $i$ horizontal places. ∎

## 2. Which pairs can be tight?

The fourteen neighbours of $o$ fall into seven adjacent pairs. Write $p'$ for the mate of $p$. Every choice of two nonmates $p,q$ gives a unique point $[p,q]$ at distance two. The square gives both paths to the same lift. Conversely every shortest two-step path arises this way. Each base nonneighbour of the root has exactly two parents, which are nonmates. Square closure identifies the lifts reached through these parents. Paths through mates instead close triangles. Thus these 84 distance-two points project bijectively onto the base nonneighbours.

For two mate pairs the four labels form an array. **Figure 2.** The four sides drawn here are possible edges, not assumed edges. A tight corner requires its two incident sides.

```
              change p
   [p,q]  ───────────  [p′,q]
     │                    │
     │ change q           │
     │                    │
   [p,q′] ───────────  [p′,q′]
```

If $[p,q]$ is tight, both sides incident with that corner are present. Indeed, across $p\,[p,q]$ the point $p'$ must match to a horizontal neighbour of $[p,q]$. This is a third vertex by Lemma 1. It cannot complete the edge to $p$, since the edge $pp'$ already has its triangle with $o$. It therefore completes the edge to $q$ and has labels $p',q$. Interchanging $p,q$ gives the other side.

Let $P_{\rm prism}$ count induced triangular prisms (two disjoint triangles joined by exactly a matching of three edges) and $R$ induced rooks (the nine-point graph in which points of a three-by-three array are adjacent precisely when they share a row or column). We use Notes 7 and 8 of [3]. Over all choices of the base root the number of sides is $6P_{\rm prism}$, the number of complete arrays is $9R$, and no array has exactly three sides. The last assertion uses the exclusion of a rook with one edge missing by [Suzy Lou and Max Murin, Theorem 2.1](https://math.mit.edu/research/highschool/primes/materials/2014/Lou-Murin.pdf#page=2), reproduced in Note 7, §3. These identities count unordered vertex sets. The local counts lift unchanged: both paths to each second neighbour agree, and adjacent projected endpoints sharing a direction form a triangle with that direction, which lifts closed. A partial array contributes at most half its side count in tight corners. A complete array can contribute two more. The number of tight second neighbours, summed over the 99 roots, is therefore at most
$$
3P_{\rm prism}+18R\le2772+14R\le4130<99\cdot42. \tag{2}
$$
Here $3P_{\rm prism}\le2772-4R$ follows from Note 7 and $R\le97$ from Note 8. Choose a root with at most 41 tight second neighbours.

## 3. The labels at greater distances

Make a graph on the fourteen neighbours of the chosen root. Join two when their pair labels a tight second neighbour. It is seven-colourable by mate pairs.

**Lemma 2.** Tight points at level $i$ inject into the $i$-vertex cliques of this graph.

*Proof.* Use the labels already defined for levels one and two. Maintain the assertion that the predecessor labels are exactly the one-element deletions of the label. For a tight point $y$ at level $i\ge3$, fix one predecessor $x$ with label $S$. The matching along $xy$ bijects the predecessors of $x$ with the other predecessors of $y$. Each other predecessor thus has a label obtained from $S$ by deleting one element and adding one outside $S$. The deletions are distinct. Any two of those predecessors share a predecessor of their own, by applying the matching with one of them in place of $x$. Their labels therefore intersect in at least $i-2$ elements. Different additions would give only $i-3$. All additions are consequently the same. Taking the union gives the required $i$-set, and every pair in it occurs in a predecessor label.

Two points with the same label would share the same predecessors by induction. Two such predecessors would have these points and a common predecessor as three common neighbours. This is impossible since distinct common neighbours project injectively at either endpoint. ∎

By the Frankl–Füredi–Kalai coloured shadow theorem (see [Frohmader, §3, Theorem 3.7 and Definition 3.8](https://pi.math.cornell.edu/~froh/flagcomp.pdf)), a seven-colourable simplicial complex with at most 41 two-element faces has at most as many faces of each size $k\ge2$ as the seven-coloured colex complex on the first 41 allowable edges. Apply this to the clique complex of tight second-neighbour labels. There are 34 allowable edges on the first nine vertices. The tenth adds seven, skipping vertex 3 of its own colour and omitting vertex 9. The missing edges on ten vertices are $(1,8),(2,9),(3,10),(9,10)$. On vertices $2,9,3,10$ the clique polynomial is $1+4t+3t^2$. The other six contribute $(1+2t)(1+t)^4$, since only $1,8$ are nonadjacent there. All edges between the groups occur. Including four isolated directions gives the coefficientwise bound
$$
B(t)=(1+2t)(1+3t)(1+t)^5+4t. \tag{3}
$$

## 4. Counting the sheets

Write $F(t)=\sum_v t^{i(v)}$ and let $F_0$ denote the same sum over tight points. Since positive defects are integers and every edge between levels is counted once from either side, for $0\le t\le1$ we have
$$
F-F_0\le\sum_v\delta(v)t^{i(v)}
=14F-3tF'+(t-1)\sum_{v\ne o} c(v)t^{i(v)-1}
\le14F-(1+2t)F'. \tag{4}
$$
Using $F_0\le B$ and integrating the derivative of $F/(1+2t)^{13/2}$ gives
$$
F(1)\le3^{13/2}\left(1+\int_0^1\frac{B(t)}{(1+2t)^{15/2}}\,dt\right). \tag{5}
$$
For clarity, $u=\sqrt{1+2t}$ changes the integrand including the differential to $B((u^2-1)/2)u^{-14}du$. The coefficients of $64B((u^2-1)/2)$ in ascending powers of $u^2$ are $(-128,127,-2,5,20,25,14,3)$. Integrating term by term gives
$$
F(1)\le(5103810\sqrt3-472040)/5005<1683 \tag{6}
$$
using $\sqrt3<1733/1000$. Every base point has exactly $|Q|$ lifts. Thus $99|Q|<99\cdot17$, proving Theorem 1. ∎

## References

1. [Cinna Davis’s collection, *Square and triangle loops in a hypothetical Conway graph*](https://github.com/1337isnot1337/solved-conjectures/blob/56d5adbfe47def63c077c7daab74a20d5c783ebe/research/conway-99-holonomy/covers.md). Cinna Davis directed the research and Codex developed and checked the proof ([project credits](https://github.com/1337isnot1337/solved-conjectures/blob/56d5adbfe47def63c077c7daab74a20d5c783ebe/research/conway-99-holonomy/README.md)). The [12 December 2026 announcement](https://github.com/1337isnot1337/solved-conjectures/issues/1352#issuecomment-7653034786) reports both bounds.
2. [Frohmader, *Face vectors of flag complexes*](https://pi.math.cornell.edu/~froh/flagcomp.pdf), §3, Theorem 3.7 and Definition 3.8, for the coloured shadow theorem of Frankl, Füredi and Kalai.
3. [Buchanan, Conway99 collection, pinned version](https://github.com/andrew-buchanan/Conway99/tree/76971997388d70d660bfb0a10017829e89ae5c30), [Note 7](https://github.com/andrew-buchanan/Conway99/blob/76971997388d70d660bfb0a10017829e89ae5c30/notes/crossings1602.html) and [Note 8](https://github.com/andrew-buchanan/Conway99/blob/76971997388d70d660bfb0a10017829e89ae5c30/notes/rooks97.html), for the prism and rook counts in §2.
4. Allen Hatcher, *Algebraic Topology*, [Chapter 0, pp. 5–6](https://pi.math.cornell.edu/~hatcher/AT/ATch0.pdf#page=5) and [Chapter 1, §§1.1 and 1.3](https://pi.math.cornell.edu/~hatcher/AT/ATch1.pdf).
