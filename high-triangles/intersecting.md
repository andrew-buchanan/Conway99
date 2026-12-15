# Appendix B. When two high triangles meet

[Return to the paper](README.md) · Andrew Buchanan · 16 December 2026

**Proposition.** Suppose two distinct high triangles meet at a vertex $v$. Then the entire graph has **at most seven highs and at most 91 rooks**.

We allow the intersection throughout. We count a rook away from $v$ by its unique neighbour of $v$. We use the elementary graph facts in Sections 2–4 and Appendix A (through Lemma 8), including Theorem 1. No search or disjointness theorem enters this appendix.

## B1. The view from a vertex

At any vertex the fourteen neighbours form seven disjoint edges. Call the seven triangles there **axes**, and their two other vertices **ends**. Each point outside this closed neighbourhood is labelled by its two neighbours among the ends. They belong to different axes. Conversely every pair of ends on different axes has exactly one common neighbour besides the vertex we started from. Thus each unordered pair of axes labels a **cell** of four points, one for each choice of ends.

Two axes are **compatible** if they lie in a rook. It is unique, since its four corners are the four points of their cell. Call such a cell good. The number of compatible partners of an axis equals its rook frequency, so a high is compatible with every other axis. Each point outside a rook has exactly one neighbour in it (two would exceed a common-neighbour count inside the rook, and the 90 outgoing edges exhaust the 90 outside points).

For a good cell, a point in another cell sharing an index already meets the rook at an end and misses the good cell. A point with disjoint indices has exactly one neighbour in the good cell. Thus two good cells with disjoint indices are joined by a perfect matching.

**Changing the vertex.** Let two rooks through an axis $T$ have other axes $i,j$ at $v$. At a different point $u$ of $T$, suppose the two perpendiculars to $T$ in these rooks are themselves compatible. Then **every high at $v$ other than $T$ is among $i,j$**.

Indeed, the new rook at $u$ has two pairs of points in the good cells $Ti,Tj$ and four corners. It misses $v$, since its two lines at $u$ omit the unique triangle on $uv$. Thus its only neighbour of $v$ is $u$. Each corner meets both cells and so carries none of $T,i,j$ (it cannot lie in either cell since they miss each other). The eight ends on the remaining four axes must each meet a corner, since they miss $u$ and both pairs. Every remaining index therefore occurs twice on the corners, using its two distinct ends.

If a corner has a good label $ab$, both adjacent corners must avoid both indices unless they too lie in that cell. To see why no other corner can be in that cell, observe that the rook on $ab$ contains $v$. Two common points of the two rooks would either be nonadjacent, forcing the same rook by their common neighbours and edge completions, or adjacent, forcing a whole common line. No line on the four corners alone exists, and neither $u$ nor the two pairs can lie in the rook on $ab$. Thus both adjacent corners use the other two indices. The opposite corner must repeat $ab$ by the counts, a contradiction. Hence no label is good. Every remaining index occurs, so none is high.

## B2. The two marked axes

Mark the two highs $A,B$ at $v$. Name the remaining five axes by indices $1,\ldots,5$, even if some are high. Write $C$ for the cell $AB$, $A_i,B_i$ for the corresponding cells with index $i$, and $Z$ for the 40 points with two numbered indices. The first eleven cells are good. We refer to points of the five cells $A_i$ as family A, and similarly for B. The **sign** of a family A point specifies its attached end of $A$.

Let $g$ count compatible pairs among the five numbered axes. There are $11+g$ rooks through $v$. At an end $u$ of $A$, the six other lines are one through the pair in $C$ and five through pairs in $A_i$. These correspond to the six rooks through $A$. By B1 two of the five latter lines cannot be compatible, since their labels at $v$ omit the high $B$. Thus at most five rooks away from $v$ use $u$, all pairing the line through $C$ with one of the five others. The same holds at either end of either mark. Let $K$ count these rooks in total.

We claim $g+K\le20$.

* If another axis at $v$ is high, B1 requires any such pair to include its index too. Hence at most one pair per marked end, so $g+K\le10+4$.
* Otherwise each numbered axis has at most two numbered partners by the frequency-five gap, so $g\le5$. If $g=0$ we are done. If $g>0$, no end can have all five pairs. That would make its line through $C$ high. Applying B1 in reverse to a compatible numbered pair at $v$, along the same marked axis, would then require one of those two rooks to contain that line at $u$. Neither does. Four pairs would give frequency five to that line. Hence $K\le12$.

## B3. Triangles away from the marked axes

Each $z\in Z$ carries two signed ends on indices $p,q$. It has one neighbour in $C$ and one in each $A_i,B_i$ for the three indices outside its support $\{p,q\}$. Its remaining five neighbours lie in $Z$. Thus $Z$ has 100 edges.

Each numbered end $P$ on axis $p$ has seven lines through it. They are its axis, a line $U$ through the attached pair in $A_p$, a line $V$ through the attached pair in $B_p$, and four lines $L$ through pairs in $Z$. Each point of $C$ similarly completes five edges in $Z$ (its four other neighbours lie in the marked rook). A point in family A has two neighbours among the ends, two in its own cell, four in distinct B cells and six in $Z$. The two ends pair with the respective same-cell neighbours along the two grid lines. The four B neighbours are mutually nonadjacent, so must pair with four of the six in $Z$, leaving one edge in $Z$. The same holds for family B.

These completions account for $10\cdot4+4\cdot5+40=100$ distinct edges, since each has a unique completer. Hence $Z$ is triangle-free. At $z$ its two numbered ends and its neighbour in $C$ each complete a different incident edge in $Z$. The two remaining edges have one completer in each family, since the remaining family neighbours must pair across families. Thus $z$ lies on exactly two **mixed** triangles, each of the form $(z,x,y)$ with $x\in A_i,y\in B_j$, and $i\ne j$. There are 80 such triangles. Every edge between families is on one of them.

## B4. Rooks assigned to a numbered end

Fix $P$ on axis $p$. A rook away from $v$ assigned to $P$ pairs two of $U,V,L,L,L,L$ there. There are at most ten $U,V$ rooks altogether. We count the two remaining kinds.

**Two L lines.** The four neighbours of $P$ in this rook lie in $Z$. No other neighbour of $v$ occurs. If none of the four lines away from $P$ were mixed, each would contain exactly two points of $Z$ by B3. The four corners would alternate between points in $Z$ and points outside it. Each of the two non-$Z$ corners would complete two different edges in $Z$, forcing it into $C$. But then each inside corner would see two points of $C$, impossible.

Take a mixed line and write the grid as follows, with $z$ its unique point in $Z$. It lies on an axis through $P$ since the mixed line meets one there.

~~~text
z   x   y
w   d   e
P   u   t
~~~

Here $w,u,t\in Z$. The point $d$ is in $Z$ or family B. Indeed it meets $x$, so misses the possibility of being in $C$ or a different A cell, and a same-cell edge has an end as completer, whereas the completer here is $u$. Similarly $e$ is in $Z$ or family A. They cannot both lie in $Z$. If only $d$ did, it would have two incident edges in $Z$ completed by family A (by $e$ and $x$). The reverse case fails likewise. Hence $d$ is B and $e$ is A. The rook has **four mixed lines**. Write $L_{\rm sq}$ for the number of these rooks.

The opposite A points $x,e$ have different signs because they already share $y,d$. They have different indices because $y$ has just one neighbour in each disjoint good A cell. The analogous facts hold for $y,d$. All four cross-family pairs here are adjacent, so the four indices are distinct. All avoid $p$ since each point meets a point of $Z$ carrying $p$.

**One U or V and one L.** Use $U$ by symmetry. The grid starts with row $(P,z_0,z_1)$ and column $(P,a_0,a_1)$ where $a_0,a_1\in A_p$. Each corner is in $Z$ or family B, by the same cell and edge-completer argument. Each column through $z_0,z_1$ has exactly one further point of $Z$, since three are impossible and two family B points cannot make a triangle with a point of $Z$. Those two further points occupy different rows since no triangle has one A and two B points. Thus after reordering the grid is

~~~text
P    z0   z1
a0   h    y
a1   s    h'
~~~

Here $h,h'\in Z$ and $y,s$ are B points. There are **two mixed lines**. Both $h,h'$ see $y,s$ in two different B cells, and each sees a point of $A_p$. Consequently both have the same two remaining numbered indices. Their two common neighbours are already $y,s$, so both signed ends are reversed. This determines $h'$ from $h$ uniquely.

At $h$ the mixed line uses $y$, and $s$ is the unique B completer of an incident edge in $Z$. Since the common neighbours of $h,h'$ are fixed, the pair $y,s$ is determined, and its roles are distinguished by B3. The mixed line and the line through $s$ determine the rook. The exchanged family case would require two A common neighbours instead. Hence each opposite-sign pair accounts for at most one such rook. There are two pairs on each of ten supports, so their total $b$ is at most 20.

## B5. Counting the mixed lines

We need only bound the uses of a mixed line **in the two kinds of B4 grids**. Write it as $(z,x,y)$ with $x\in A_i,y\in B_j$ and $z$ supported on $p,q$. Write $k$ for the fifth index.

In the first kind of grid its line through $z$ perpendicular to the mixed line is completed by one of the two numbered ends at $z$. There is at most one such grid per end. In the second kind $z$ is one of the opposite-sign pair, so at most one such grid occurs.

Suppose the second kind occurs. By exchanging families let $z=h$, $x=a_0$ in the second display of B4 (the index of its assigned end is now $i$). The extra B neighbour $s$ must be in $B_k$. Its sign differs from that of $y$, since $s,y$ already share $h,h'$.

In a first-kind grid assigned to the end on $p$, the B point $d$ has sign opposite to $y$, hence the same as $s$. Its index is $k$ or $q$. It cannot be in $B_k$. Indeed $d=s$ is impossible since $s$ meets $z$ and $d$ does not. If distinct in that cell with the same sign, they are adjacent, yet $s$ is exterior to this grid and already meets $z$. Thus $d$ has index $q$, forcing $e$ into $A_k$. It is the unique neighbour there of $y$. A grid assigned to the end on $q$ would force exactly the same $e$ by exchanging $p,q$. Distinct rooks through the mixed line cannot share this additional point, by the prism decomposition in Section 2. This proves at most two uses in all.

Consequently

$$
4L_{\rm sq}+2b\le160,\qquad L_{\rm sq}+b\le40+b/2\le50.
$$

Every rook through $v$ was counted in B2. Every other rook was assigned exactly once, to a marked or numbered end. Therefore

$$
R\le 11+(g+K)+10+L_{\rm sq}+b\le11+20+10+50=91.
$$

## B6. Which triangles could still be high?

A mixed line at $z$ cannot be compatible with the line $(z,w,c)$ completed by $c\in C$. In such a grid $v$ misses the two lines and cannot be a corner since it misses their four arms. Its unique neighbour in the grid must be a corner joining one of $x,y$ to one of $w,c$. For $x,c$ this must be a marked end. Completing its edge with $c$ puts another point of $C$ next to $y$, impossible. For $x,w$ the end is numbered. Completing its edge with $x$ puts a point of the same A cell next to $c$, also impossible. Exchanging families covers both other choices.

Thus neither mixed lines nor lines completed by $C$ are high. A line through two points of $Z$ completed by family A or B misses the opposite mark completely, so Theorem 1 applies. A line $L$ through $P$ cannot be high either. It would have to pair with all three other L lines at $P$. Each resulting first-kind grid would use a distinct mixed line through the same point of $Z$ on $L$, but there are only two.

The remaining lines are the seven axes at $v$ and the lines parallel to one of the marks in a rook containing it. This exhausts them by B3 and the lines at the marked ends in B2. For each mark at most two of its parallel companions can be high. Indeed companions from different rooks lie in different prism components of its cloud, so are anticomplete, contrary to Theorem 1.

If just the two marked axes are high at $v$, this gives $H\le2+2+2=6$. If at least three axes are high there, **no** parallel companion can be high. To see this, take such a companion in a rook through $A$ and another axis $T$ at $v$. It meets $T$ at an end $u$. Choose a high axis $B'$ at $v$ different from $A,T$, and a third partner of $T$ besides $A,B'$ (if $T$ is high there are six partners, otherwise the three or more high axes supply them). At $u$ the perpendiculars to $T$ from the rook on $A,T$ and the rook on that third partner are compatible because the companion is high. B1 would force $B'$ to be one of those two partners, a contradiction. The same argument applies to companions of $B$.

Hence in all cases $H\le7$. This completes the intersecting case of both numerical bounds. It does not establish that this case occurs. The stronger exclusion due to Davis is discussed in [Section 6](README.md#thm-r102).
