# At most 28 even sets of size 36 in Conway’s 99-graph

**Andrew Buchanan · Research note 1 · 15 December 2026 · Revised 16 December 2026**

Suppose a graph on 99 vertices has 14 neighbours at each vertex, one common neighbour for each adjacent pair and two for each nonadjacent pair. Call a vertex set **even** if every triangle meets it in zero or two vertices. Combining sets by symmetric difference means keeping the vertices in exactly one set.

**Theorem.** There are at most **28** even sets of size 36, the smallest possible nonzero size. At most nine of them suffice to generate all the others.

**A second restriction.** An *independent set* is a group of vertices no two of which are joined. In this graph it can have at most 22 members. If there are at least 25 even sets of size 36, there must be at least **34 distinct independent sets of size 22**. They may overlap.

**What this tells us about Conway’s problem.** A proposed construction might force 25 colourings of size 36. To rule it out, it would suffice to show that the same construction allows at most 33 independent sets of size 22. The two counts must fit the same graph.

The limitation is equally important. We do not know whether the graph must admit even one nonempty even set. Also, the binary rank of the vertex–triangle incidence matrix depends on the number of even sets of **all** sizes. Reducing the upper bound from 32 to 28 at size 36 does not by itself raise the known lower bound of 89 on that rank.

**Companion theorem.** Consider any binary subspace of even sets. Suppose that for every set in the subspace, each vertex outside it has a multiple of four neighbours in it. Then the subspace has dimension at most nine. Section 5 proves this directly from the graph parameters.

**Relation to earlier work.** [Cinna Davis](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/four-words/) proved the four-word theorem and bounded the dimension of the full space of even sets by ten. We give a counting proof of their four-word theorem. Our argument can be checked by hand and does not require a bound on the dimension of the full space.

**Guide to the proof.** Sections 1–2 limit how often two pairs of colourings can give the same sum. Sections 3–6 constrain the space of sums and exclude a distance of 52. Sections 7–8 count the colourings. At 29 only one case remains. It requires at least 271 edges between two groups of vertices, yet allows at most 256. Section 9 explains why each of certain sums identifies a different independent set.

**Revision and review.** This revision replaces the earlier bound of 32 with a direct proof of 28 and adds the independent-set result. Developed with OpenAI ChatGPT and Codex. Separate AI reviewers checked the arguments. The paper has not received external peer review or formal verification.

## 1. Even sets and pairs

We call an even set a *word*, its size its *weight*, and a word of weight 36 *short*. Addition is symmetric difference. The distance between two words is the weight of their sum. Even sets form a vector space over the binary field. Write $N(v)$ for the neighbours of $v$ and $N[v]$ for those neighbours together with $v$. Say that a point *sees* another if they are adjacent. Write $A$ for adjacency, $J$ for the all-ones matrix and $1_S$ for the indicator of a set $S$. The graph equations give $A^2+A=12I+2J$. Each neighbourhood consists of seven disjoint edges.

Every edge lies in exactly one triangle. Each vertex of a nonzero word $S$ has seven neighbours in $S$, one from each incident triangle. For its indicator $z$ and size $s$ put $t=(Az-7z)/2$. This integer vector vanishes on $S$. From $A^2+A=12I+2J$ we obtain

```math
\sum t=7s/2,\qquad \sum t^2=s(s-22)/2,\qquad At=s\mathbf1-22z-8t.
```

Indeed, sum $Az$, take its squared norm, and apply $A$ respectively. The first two sums have the same parity, so $4\mid s$. The restricted eigenvalues $3,-4$ applied to the centred indicator give

```math
-4(s-s^2/99)\le7s-14s^2/99\le3(s-s^2/99).
```

Thus $36\le s\le60$. Equality at the short end gives $A1_X=3\,1_X+4\mathbf1$ for every short word $X$. These preliminary identities also appear in [Davis's binary incidence note](https://itsdavis.com/solved-conjectures/results/conway-99-transport/binary-incidence/).

Call $K$ below the *core* of the pair. Write $S=X+Y$ for two distinct short words, $K=X\cap Y$ and $L=V\setminus(X\cup Y)$. Each point of $S$ sees precisely two points of $K$, since $7+4=7+2\cdot2$. Each point of $L$ has $t=4-|N(v)\cap K|$. Its neighbours in $K$ come in pairs by triangle parity on both words. Hence $t$ is even on $L$.

**Distance 40 is impossible.** Otherwise $|K|=16$ and $|L|=43$. Counting the edges from $S$ to $K$ gives $\sum_K t=40$, so $\sum_L t=100$. Now

```math
\sum_K t^2\ge 5\cdot40-6\cdot16=104,\qquad
\sum_L t^2\ge 6\cdot100-8\cdot43=256
```

by $(t-2)(t-3)\ge0$ on $K$ and $(t-2)(t-4)\ge0$ on $L$. The two bounds add to exactly 360, the full square sum. Thus all points off $S$ have $t\ge2$, and seven points of $L$ have $t=4$. Each of those has six neighbours off $S$ but their values sum to $40-8\cdot4=8$, below twelve.

Two more observations will be useful. Each point of $K$ sees $2t_v$ neighbours in $S$. Counting these edges from both sides gives $\sum_K t_v=s$ and $2s\le14(36-s/2)$, so the distance cannot exceed 56. At each vertex of $K$ the number of neighbours in $K$ is $7-t_v$, since adding the two short-word equations there gives $14=2t_v+2|N(v)\cap K|$. The vertex has the same number in $L$.

## 2. A counting proof of Davis’s four-word theorem

**Theorem.** If four distinct short words add to zero, every pair has distance 48.

Let $F$ be the vertices in all four words and $O$ those in none. Put $l=|F|$. Every other vertex belongs to exactly two words. Pair the four words in each of the three possible ways. In each pairing the two pairs give the same sum. Write $s_1,s_2,s_3$ for the sizes of the three sums. There are $72-2l$ vertices in exactly two words, each contributing twice. Thus

```math
s_1+s_2+s_3=144-4l.
```

Fix a pairing with sum $S$ of size $s$. The two cores $K,K'$ meet in $F$. Off $S$, a point outside either core belongs to neither word of that pair, so its $t$ is even and at most four. Therefore every odd value and every value above four lies in $F$.

If $s\ge44$, then $l\le7$ since the other two distances are at least 36. Yet if any $t$ value is odd, at least eight are odd. Indeed, the identity for $At$ shows that every vertex has an even number of neighbours in the set of odd positions. Take one odd position. Each of its fourteen neighbours needs another odd neighbour, and each other odd position can supply at most two of these fourteen incidences. This proves the assertion. Hence $t$ is even everywhere for each of the three sums, including size 36 by Section 1.

At 56 all eight entries on $K$ would be seven since they sum to 56, contradicting evenness. At 52 at least six of the ten entries on $K$ would have to be six, whereas $l\le5$. Distance 40 was excluded in Section 1. This leaves 36, 44 and 48.

At 36 every outside value is two. At 44 the outside values are two or four, since the sum of $(t-2)(t-4)$ off the word is zero. At 48 the same sum is 24, so there are three zeros and sixes combined. A six sees exactly two neighbours off the word, both zeros by $At$. It lies in $K$ and has one neighbour there since $7-6=1$. With one six and one zero in $K$, the sum there could be at most $6+0+10\cdot4=46$, below 48. Hence there are exactly three zeros off the word, and every entry in either core is four.

**Counting the edges from $F$ to $O$.** Suppose $F$ is nonempty. At $v\in F$ let $d$ be its number of neighbours in $F$. Each of the seven neighbour pairs has complementary membership patterns. Exactly $d$ pairs have one end in $F$ and the other in $O$. The rest split two against two, contributing one each to two of the three $t$ values. Thus $2(7-d)=\sum_i t_i(v)\le12$, so $d\ge1$. In particular there is an edge from $F$ to $O$.

At $u\in O$ let $h$ count neighbours in $F$. The six possible two-word membership classes come in three complementary pairs. In each pair the two classes have equal counts among the neighbours of $u$, since each short word contributes four neighbours. To see this, add the equations for two words and subtract those for the other two. Denote the three counts per class by $n_1,n_2,n_3$. They are even since the ends of each neighbour pair have identical memberships. Thus

```math
h+n_1+n_2+n_3=4.
```

The three $t$ values at $u$ are the three pair sums of the $n_i$. If $h>0$, at most one $n_i$ is positive, so at least one sum vanishes. Thus some distance is 48.

For this distance each point of $K\setminus F$ has value four and lies outside the other pair's union. It sees $4-4=0$ points of $K'$, hence none in $F$. Each point of $F$ therefore has all $7-4=3$ of its neighbours in $K$ inside $F$. A cubic graph has even order and here cannot have order four, since a four-clique is forbidden. Thus $l\ge6$. The distance sum forces $l=6$ and both remaining distances 36.

We now count **18 edges** from $F$ to $O$. But only the three zeros of the single weight-48 sum can receive these edges, at most four each. This gives **at most 12**. The contradiction proves $F$ empty. The three distances now sum to 144 and each is at most 48, proving the theorem.

### How often can a pair sum occur?

A nonzero sum with two different unordered representations uses four distinct short words. The theorem shows that its weight is 48 and that the two cores are disjoint.

Three representations would give three pairwise disjoint cores. For each representation put signs on $S$ according to membership in its first word. An edge inside $S$ changes sign exactly when its triangle completer belongs to the core, by triangle parity. The seven completers at each vertex are its seven outside neighbours. Thus exactly two edges at each vertex change sign for each representation. The product of the three sign functions changes across six edges and stays the same across one, giving eigenvalue $-5$ on the induced graph. Extending the sign vector by zeros contradicts the least eigenvalue $-4$.

## 3. Counting by vertex labels

Here $C$ is **any** binary subspace of even sets. All counts in this section refer to that subspace. A vertex label records which words contain it. Concretely, choose a basis of the space and write down one bit for each basis word, 1 for membership and 0 for absence. Two points have equal labels exactly when every word contains both or neither. Denote the number of independent triples of vertices with label sum zero by $r$, where independent means that none of the three pairs is an edge.

Give each vertex $x$ its evaluation label $\lambda_x\in C^*$, so $\lambda_x(c)=c_x$. Labels sum to zero on triangles. Write $n$ for the number of zero labels and $D$ for the number of unordered nonedges with equal labels. Choose a word uniformly from $C$ and let $s$ be its weight. Put

```math
u=99-2s,\qquad H=(u^2-14u-99)/2.
```

Give each vertex sign $-1$ if it belongs to the chosen word and $+1$ otherwise. Here $u$ sums the vertex signs and $H$ sums sign products on unordered nonedges, since an edge product equals the sign on the third point of its triangle. Thus by character orthogonality $\mathbb E u=n$, $\mathbb E H=D$. In fact any product of signs averages to one if its labels sum to zero, and to zero otherwise. In the latter case adding a word on which the label sum evaluates to one pairs opposite signs. We claim

```math
\mathbb E(uH)=252n+22D+3r. \tag{1}
```

The left side of (1) counts a nonedge and a third vertex, possibly repeated, with label sum zero. Repeating an endpoint contributes $84n$. A triple of distinct vertices with label sum zero contributes its number of nonedges.

To count triples with exactly one or two edges, start with an ordered pair $v,w$ of distinct equally labelled vertices. Replace $v$ by $w$ in a triangle $vxy$, requiring $w\ne x,y$, and mark the edge $xy$. This is a bijection onto nontriangle zero-sum triples with a marked edge. The unique completer of that edge recovers $v$.

* For adjacent $v,w$ there are six choices, each producing just one edge since the unique common neighbour lies in the discarded triangle. There are $14n$ such ordered pairs because their edge completer has label zero. These triples contribute $2\cdot6\cdot14n$.
* For nonadjacent $v,w$ all seven choices are available. Their two common neighbours lie in different triangles through $v$, since otherwise they would be adjacent with two common neighbours. Five choices give one edge and two choices give two edges. Each two-edge triple receives two markings. The contribution is therefore $(2\cdot5+2/2)\cdot2D$.

The remaining contribution is three per independent zero-sum triple. This proves (1).

Put $M=|C|$, $m=M/1024$ and let $a$ count its short words. Let $b,c,d,e,g$ count weights $40,44,48,52,60$, respectively. Expanding $(u+5)H-30u$ gives

```math
e-c-5g=-560-5a+m(824+296n+36D+4r). \tag{2}
```

For verification its values at weights $0,36,40,44,48,52,56,60$ are $429462,3222,-618,-1386,-618,150,-618,-4458$.

## 4. Parity on sums of two short words

Use $t=(A1_S-7\,1_S)/2$ as in Section 1. At a vertex $v$ outside a word, $t_v$ counts the selected pairs in the seven neighbour pairs at $v$. It vanishes on the word. Choose one neighbour from each pair and write $\ell_v$ for the sum of those seven evaluation labels. Over the binary field,

```math
t_v(S)\bmod 2=(1+\lambda_v(S))\ell_v(S). \tag{3}
```

For $S=X+Y$ with distinct short words put $K=X\cap Y$, $L=V\setminus(X\cup Y)$. Recall that $|K|=36-s/2$, each point of $S$ sees two points of $K$, $\sum_K t=s$, and $t$ takes values $0,2,4$ on $L$. A point of $K$ has $7-t_v$ neighbours in $K$ and as many in $L$. Indeed it sees $t_v$ points on each side of $S$, by the short-word equation on $X,Y$.

We show that **$t$ is even everywhere for pair distances at most 52**. Distance 36 is immediate and distance 40 was excluded in Section 1. Consider $s=44,48,52$. Let $Q$ consist of the odd positions of $t$. It lies inside $K$. The equation $At=s\mathbf1-22\,1_S-8t$ implies that every vertex sees an even number of points of $Q$.

If $v\in Q$, each of its fourteen neighbours needs a second neighbour in $Q$. Each other point of $Q$ can supply at most two such incidences, so $|Q|\ge8$. At equality $Q$ is independent and no vertex sees more than two of its points, by equality in the count at each $v$. Since $t_v\le s/8$, odd values are at most five. Eight such points would require at least sixteen edges to $K\setminus Q$, which has at most six points able to supply at most twelve.

The full square sum $s(s-22)/2$ is divisible by four. Reducing modulo four gives $4\mid |Q|$. Thus the only remaining positive possibility is twelve.

* For $s=52$ the core has only ten points.
* For $s=48$ all twelve core entries would be odd, giving square sum $4$ modulo eight on $K$. On $L$ the sum of entries is $168-48=120$, so an even number equal two and the square sum is zero modulo eight. The total 624 is divisible by eight.
* For $s=44$ put $j=|\{v\in L:t_v=0\}|$. On the 41 points of $L$ the sum is 110, so the square sum is $6\cdot110-8\cdot41+8j$. Subtraction gives $\sum_K(t_v-3)^2=14-8j$. A five on $K$ would see two neighbours in each of $K,L$ whose four values total four. If $j=0$, both core neighbours have value zero, costing 18 in the last equation. If $j=1$, their sum is at most two, costing at least eight against a budget of six. Thus core values are at most four. Twelve odd entries and two even ones can sum to 44 only as twelve threes and two fours. Their squared deviations sum to two, impossible.

## 5. A dimension bound under a divisibility condition

**Companion theorem.** Let $U$ be any binary subspace of even sets. Suppose each vertex outside each word in $U$ has a multiple of four neighbours in that word. Then $U$ has dimension at most nine.

### Local spaces

Suppose there is a ten-dimensional such $U$, taking a subspace if necessary. Throughout Section 5 all word counts refer to $U$. Let $A$ be adjacency, let $z$ indicate a word $S$ of size $s$, and put $t=(Az-7z)/2$ over the integers. Each neighbourhood consists of seven disjoint edges. On $S$ each vertex has seven neighbours in $S$, and off $S$ its selected neighbours occur in pairs. Thus $t$ vanishes on $S$ and is even everywhere by hypothesis. A *centre* is a point off $S$ with $t=0$. Thus the word misses the point and every one of its neighbours. We refer to points outside a word by their $t$ values, so a *four* has eight neighbours in the word.

For a nonzero word, Section 1 gives $36\le s\le60$. At 36 all outside values are two by equality of the first two moments with those of the constant two on 63 points. Summing $(t-2)(t-4)$ off the word gives $-8$ at 40 and zero at 44. Thus 40 is impossible and 44 has no centres. At 60 the outside sum of $(t-5)(t-6)$ is zero, which forces all 39 entries to be six by evenness, contradicting their sum 210.

Write $U_v$ for words vanishing on $N[v]$. On the kernel of evaluation at $v$, each neighbour pair has equal bits and the seven pair bits sum to zero modulo two. Thus restriction to $N[v]$ has rank at most seven and $\dim U_v\ge3$. All nonzero words of $U_v$ have weight at least 48. For $q=|U_v|$ the 84 exterior points contribute at most $42q$ ones in total. Hence

```math
48(q-1)\le42q,\qquad q\le8.
```

Equality holds throughout. Each $U_v$ has seven nonzero words, all of weight 48, and each exterior point has a nonzero evaluation label in $U_v^*$.

Each of the seven nonzero labels occurs **exactly twelve times** outside $N[v]$. Indeed the sum of the 84 vertex signs is $84$ on zero and $84-2\cdot48=-12$ on every other word of $U_v$. Multiplying by the sign of any fixed nonzero label and averaging over the eight words gives its multiplicity $(84+12)/8=12$.

### The centres of a weight-48 word lie on one triangle

Off a weight-48 word the only possible $t$ values are $0,2,4,6$. Their multiplicities $j_i$ satisfy $j_0+j_6=3$, by summing $(t-2)(t-4)$. A six has precisely two outside neighbours, both centres since $(At)_x=48-8\cdot6=0$. Thus $j_0\ge2$. If there are two centres, the unique six and the two centres form a triangle, since its two outside neighbours are a matched pair.

We now show that even in the three-centre case all centres are pairwise adjacent. Fix a centre $v$ and use the labels in $U_v^*$. Let $x$ be exterior, of nonzero label $\alpha$. Exactly two triangles through $x$ contain a neighbour of $v$. Indeed $v,x$ have two common neighbours and those are nonadjacent. The other five triangles are wholly exterior. In each the other two labels are nonzero and sum to $\alpha$. There are three possible unordered pairs $\{\beta,\beta+\alpha\}$, with multiplicities $m_1,m_2,m_3$ summing to five.

The three nonzero words of $U_v$ vanishing at $x$ each annihilate $\alpha$ and exactly one of the three pairs, a different pair for each word. This is the list of the three two-dimensional subspaces of $U_v^*$ through $\alpha$. The two triangles meeting $N(v)$ contribute nothing to $t_x$ for these words. Their three $t_x$ values are therefore $5-m_1,5-m_2,5-m_3$. Evenness forces all $m_i$ odd, hence $3,1,1$ in some order. So $x$ cannot be another centre.

Every weight-48 word can now be assigned to a unique triangle, the one containing any two of its centres.

### No triangle receives two words

First, an edge $vw$ cannot have two distinct weight-48 words both vanishing on $N[v]\cup N[w]$. Otherwise, viewed on $U_v$, the twelve neighbours of $w$ outside $N[v]$ would all have their labels in the common annihilator of two independent words. This is a line over the binary field, so all twelve have the same nonzero label. By the multiplicity calculation above this exhausts that label.

Pick one of those twelve vertices $x$. Its common neighbours with $v$ are $w$ and another vertex $u$. Complete $xu$ to a triangle with $y$. Since $u$ has label zero, $y$ has the same nonzero label as $x$. Thus $y$ must also be among the twelve neighbours of $w$. The edge $xy$ would then have two distinct completers $u,w$, impossible.

It remains to consider two words assigned to the same triangle $v w z$ with no shared centre edge. Each must have exactly two centres, say $v,w$ and $v,z$. The first has $t_z=6$ and the second has $t_w=6$. Their nonzero sum belongs to $U_v$, so has weight 48. On $N[w]$ the first word is zero, so the sum still has $t_w=6$. Similarly it has $t_z=6$. This contradicts $j_6\le1$.

Consequently there are at most $99\cdot7/3=231$ weight-48 words.

### The dimension contradiction

The $99\cdot7=693$ incidences of nonzero words with centres are all supplied by weight-48 words, each having at most three centres. Thus there must be exactly 231 such words.

For evaluation on the whole of $U$, the 99 labels are nonzero and distinct. In fact any point outside $N[v]$ has nonzero evaluation on $U_v$, separating nonadjacent points. Every point is exterior to some closed neighbourhood, and equal labels on an edge would give its completer label zero.

The only zero-sum triples of distinct labels are the triangles. A triple with an edge must contain its unique completer by distinctness. For an independent triple take a common neighbour of two that misses the third. This exists because the two common neighbours cannot themselves share three neighbours. Restriction to the corresponding $U_v$ would give zero evaluation at the exterior third point, impossible.

For a uniformly random word put $u=99-2s$. By expanding products of vertex signs we have $\mathbb E u=0$, $\mathbb E u^2=99$ and $\mathbb E u^3=6\cdot231$. Hence

```math
\mathbb E[(u-11)(u+5)(u+13)]=1386+7\cdot99-715=1364.
```

The polynomial vanishes at weights 44, 52 and 56. At weights 0, 36 and 48 its values divided by 1024 are $1001,20,-1$, respectively. With $a$ words of weight 36 and $d$ of weight 48, averaging over the 1024 words gives $d=20a-363$. But $d=231$ would give $20a=594$. This contradiction proves the theorem.

## 6. The possible distances and the span of the short words

### Distance 52 is impossible

Suppose $S=X+Y$ has size 52. The core $K$ has ten points and the set $L$ outside both words has 37. Section 4 gives even $t$ everywhere. The sum of $t$ is 182 and the sum of its squares is 780. Thus

```math
\sum_{v\notin S}(t_v-2)(t_v-4)=780-6\cdot182+8\cdot47=64.
```

Exactly eight points off $S$ are zeros or sixes. All sixes lie in $K$. If $i,j$ count zeros and twos in $K$, its ten values sum to 52, giving $4-3i-2j$ fours and $6+2i+j$ sixes. Thus $i=0$ and only these three rows remain.

| Twos in $K$ | Fours in $K$ | Sixes in $K$ | Zeros in $L$ |
|---:|---:|---:|---:|
|0|4|6|2|
|1|2|7|1|
|2|0|8|0|

Inside $K$ a six has just one neighbour. Call it a leaf. Each edge in $K$ completes to a triangle with a point in $L$ by parity on both words. A zero in $L$ completes two edges and a two completes one, since it sees $4-t$ points of $K$ in pairs.

The two neighbours of a leaf outside $S$ are its neighbour in $K$ and the point completing their edge. Their values sum to $52-8\cdot6=4$. Thus two leaves cannot meet, and a leaf joined to a four needs a zero in $L$.

**First row.** Six leaf edges need zeros. The two zeros can complete only four.

**Second row.** At least five leaves must attach to the unique two, using all five of its neighbours in $K$. The two fours each need three neighbours in $K$. Two remaining leaves and at most one edge between the fours supply at most four of the six required incidences.

**Last row.** The two vertices of degree five must be joined and each must carry four leaves. Call them the hubs. All nine edges have distinct completers of value two, accounting for every two in $L$.

Let $u$ complete a leaf edge at the first hub. Its two neighbours in $K$ have values six and two. It has four neighbours in $S$ and eight in $L$. By the equation for $At$, the eight values sum to $52-16-8=28$. Exactly two are twos. Neither can complete an edge at the first hub, since the edge from $u$ to that hub already has its unique common neighbour. Both therefore complete edges at the second hub. Now $u$ and the second hub have **three** common neighbours, the first hub and those two completers. This is impossible.

### Distance 56 forces very few short words

Suppose $S=X+Y$ has size 56. Every neighbour of each of the eight core points lies in $S$ by the edge count in Section 1. Thus $K$ is independent and

```math
A1_K=2\,1_S,\qquad A1_S=6\,1_K-1_S+8\mathbf1.
```

For a third short word $Z$, write $k=|K\cap Z|$. Evaluating $1_Z^tA1_S$ both ways gives $6k-|Z\cap S|+288=3|Z\cap S|+224$, hence $|S+Z|=60-3k$. Divisibility by four leaves $k=0,4,8$. If $k=8$, then $|Z\cap S|=28$, so the distances from $Z$ to $X,Y$ sum to $144-2(28+16)=56$, less than $36+36$. If $k=4$ the distances from $Z$ to $X,Y$ sum to 84. By Sections 1 and 4 these must be 36 and 48. At a point $v$ in all three words, these two even-$t$ sums imply $\ell_v(X)=\ell_v(Z)=\ell_v(Y)$ by (3). Yet $t_v(S)=7$. Thus $k=0$.

It follows that $|Z\cap S|=16$. The distances from $Z$ to $X,Y$ sum to $144-2\cdot16=112$, so both are 56. Repeating the argument shows that every pair of short words has distance 56 and no vertex belongs to three. Four such words would cover $4\cdot36-6\cdot8=96$ vertices. A vertex outside them would need four neighbours in each, all distinct since it cannot see a core point. Sixteen neighbours are impossible.

### Nine generators suffice

If there are at least four short words, their pair distances are therefore **36, 44 or 48**. Let $C$ be their span. Equation (3) vanishes on the generators and all pair sums. In coordinates of a basis chosen from the short words, the polynomial in (3) has degree at most two, with squares reduced to linear terms. Its constant is zero, evaluation on basis vectors kills the linear coefficients, and evaluation on pairs kills the mixed coefficients. Thus $t$ is even everywhere for every word of $C$.

By Section 5 we have $\dim C\le9$. With fewer than four short words the dimension bound is immediate.

## 7. Counting pairs and centres

From now on suppose $a\ge25$, since otherwise both bounds follow at once. Write $k=\dim C$ and $M=2^k$. In Section 3's notation $b=g=0$ by the divisibility condition. We use $a,c,d,e$ for the counts at weights $36,44,48,52$.

### How many pairs have distance 48?

Write $P$ for that number. If two short words have a short sum, the three form a triple adding to zero. Such triples share no word, since that would give it two representations, contrary to Section 2. At most $3\lfloor a/3\rfloor$ pairs have distance 36. Each sum of weight 44 occurs at most once and each of weight 48 at most twice. Thus, putting $B=\binom a2-3\lfloor a/3\rfloor$,

```math
B-c\le P\le2d,\qquad \binom a2\le 2(M-1)-a. \tag{4}
```

The last inequality allows two representations per nonzero word except at weight 36, where it allows one. Already at $a=25$ this rules out $M\le128$. Hence $k=8$ or $9$.

### How many centres are available?

Let $C_v$ be the words vanishing on $v$ and all its neighbours. On the kernel of $\lambda_v$ the seven pair bits sum to zero, so restriction to the closed neighbourhood has rank at most seven.

A weight-44 word has only twos and fours off its support, since the sum of $(t_v-2)(t_v-4)$ there is zero. A short word has only twos. Thus every nonzero word of $C_v$ has weight at least 48. If $|C_v|=q$, counting on the 84 available coordinates gives

```math
48(q-1)\le 42q.
```

Consequently $q\le8$. At equality all seven nonzero words have weight 48 and every exterior coordinate occurs in some word of $C_v$.

Let $T_0=\sum_v(|C_v|-1)$. For weight 48 the only outside values are $0,2,4,6$. Writing $j_i$ for their multiplicities, the two moments give $j_0+j_6=3$. Any six sees two outside neighbours of value zero, so $j_0\ge2$. If the word is a short-pair sum then in fact $j_0=3$. Indeed a six would lie in the core, forcing a zero there and giving at most $6+0+10\cdot4=46$ in place of the required core sum 48, just as in Section 2.

Call a vertex **full** if $|C_v|=8$ and **ordinary** otherwise. Write $f$ for the number of full vertices and $o=99-f$. An ordinary vertex supplies at most three nonzero words since its local space has size at most four. Each of the $d$ words of weight 48 has at least two centres, and at least $\lceil P/2\rceil$ of them have a third. Counting incidences gives

```math
2d+\lceil P/2\rceil\le T_0\le 7f+3o=297+4f. \tag{5}
```

The closed neighbourhood of every full vertex contains every zero-labelled point, by the equality case above. Two distinct closed neighbourhoods have at most three points in common. Thus $f\le15$ if $n\ge1$, $f\le3$ if $n\ge2$, and $f\le1$ if $n\ge4$.

### Two further bounds in dimension nine

First we claim

```math
f\le15n+D+r/4. \tag{6}
```

At most $15n$ centres have a zero label somewhere in the closed neighbourhood. For any other such centre $v$, take the seven representative neighbour labels modulo the span of $\lambda_v$. None vanishes and their sum is zero. Their rank is five because the restriction rank is $9-3=6$ and the centre label is nonzero. A relation distinct from zero and the all-seven relation can be complemented to use two or three pairs.

* A two-pair relation produces two equal-label nonedges by matching the two pairs by label. Each nonedge has only two possible centres, so at most $D$ centres can be counted this way.
* A three-pair relation produces four independent zero-sum triples by choosing one point in each pair. Indeed switching a mate adds $\lambda_v\ne0$. Each triple has at most one centre because two vertices cannot have three common neighbours. This accounts for at most $r/4$ centres.

Choose just one such relation at each eligible full vertex. Adding the three bounds proves (6).

Second, each triangle through a full vertex $v$ can be assigned a distinct word of weight 48. Here is why the argument of Section 5 still works. At $v$ the seven local nonzero words have weight 48 and each nonzero exterior label occurs twelve times. The proof at a fixed centre in Section 5 therefore puts all centres of each such word on a single triangle through $v$. The proof that two local words cannot use the same triangle also uses only fullness at $v$. Thus all seven triangles are used. Choose one full vertex on each triangle that has one. Different triangles receive different words because a word has at least two centres, whose edge determines the triangle.

At least $231-d$ triangles therefore consist entirely of ordinary vertices. Their edges are disjoint. On the other hand, for any set of $o$ vertices the sum of degrees within the set is at most $14o^2/99+3(o-o^2/99)=3o+o^2/9$, by applying the upper restricted eigenvalue to its centred indicator. Consequently

```math
54(231-d)\le27o+o^2,\qquad
\text{edges between full and ordinary vertices}\ \ge fo/9. \tag{7}
```

The second bound follows by subtracting the internal degree sum from $14o$.

## 8. Why 29 is impossible

### The two moment equations we need

With $m=M/1024$, the identities of Section 3 give

```math
\begin{aligned}
c&=-364+892m-10a+340mn+34mD+2mr,\\
d+3c&=-91+1312m-10a+256mn+16mD.
\end{aligned} \tag{8}
```

To check these, eliminate the number of words of weight 56 using the total $M$, then solve (2), $\sum_C u=Mn$ and $\sum_C H=MD$. In order of weights $0,36,44,48,52,56$, the values of $H$ are $4158,126,-66,-66,-2,126$.

### Dimension eight cannot accommodate 25 short words

At $m=1/4$, equations (2) and (8) give

```math
\begin{aligned}
d+3c&=237-10a+64n+4D,\\
e&=3c-72+15a-96n-8D,\\
c&=-141-10a+85n+17D/2+r/2.
\end{aligned}
```

Use $B-c\le2d$ and then $r\ge0$ to obtain

```math
\begin{aligned}
5c&\le474-20a-B+128n+8D\le-302+128n+8D,\\
297n+69D/2&\le1179+30a-B\le1675.
\end{aligned}
```

Here $B\ge276$ for $a\ge25$, and $30a-B\le31a-\binom a2\le496$ for integral $a$. In particular $n\le5$.

When $n=0$, use $e\ge0$ to eliminate $8D$ from the first line. This gives $2c\le402-5a-B$, negative unless $a=25$. At 25 we get $2c\le1$, forcing $c=0$ and $302\le8D\le303$, impossible.

For positive $n$ the second line bounds $D$, then the first bounds $c$. In the opposite direction (4) and (5) give $3(B-c)\le594+8f$. The last two columns contradict one another in every row.

| $n$ | Upper bound on $D$ | Upper bound on $f$ | Upper bound on $c$ | Lower bound on $c$ |
|---:|---:|---:|---:|---:|
|1|40|15|29|38|
|2|31|3|40|70|
|3|22|3|51|70|
|4|14|1|64|76|
|5|5|1|75|76|

The first bound on $D$ is rounded up for convenience.

### Dimension nine leaves one case

Here a zero label anywhere in $N[v]$ makes $v$ full. If $v$ has label zero, there are at most six independent pair bits. If a neighbour has label zero, on the kernel of evaluation at $v$ one pair bit vanishes and the remaining six sum to zero. Including the bit at $v$ gives restriction rank at most six in either case. Thus $|C_v|\ge8$, giving equality.

Consequently $n\le1$. Indeed, if there were two zero points, all fifteen points of the closed neighbourhood of the first would be full, and so in the closed neighbourhood of the second. This contradicts the intersection bound.

We also need to know what happens if two nonadjacent vertices $x,y$ have equal labels. Both their common neighbours are full. At either common neighbour the equality relates two different pair bits, in addition to the all-seven relation, on the kernel of evaluation there. Again the restriction rank is at most six.

* If $n=1$, both common neighbours lie in the closed neighbourhood of the unique zero point. They are nonadjacent, so neither is that point. They would share the zero point as well as $x,y$, which cannot be zero. Thus $D=0$.
* If $n=0$, equal labels cannot occur on an edge, since the third point would have label zero. At each common neighbour the triangle mates of $x,y$ give another equal pair. The two new pairs are disjoint from the first and distinct from one another. Indeed the two mates of $x$ are different by uniqueness of edge completion, and a mate of $x$ cannot also be a mate of $y$ at the other common neighbour, since that would give $x,y$ a third common neighbour. Thus $D=0$ or $D\ge3$.

Putting $m=1/2$ in (8) gives

```math
d+3c=565-10a+128n+8D,\qquad r=c-82+10a-170n-17D.
```

Use (4) for the first inequality below. For the second use $4d+B-c\le594+8f\le594+120n+8D+2r$ from (4)–(6).

```math
\begin{aligned}
5c&\le1130-20a-B+256n+16D,\\
15c&\ge1830-60a+B+732n+58D.
\end{aligned} \tag{9}
```

Eliminating $c$ gives $4B\le1560+36n-10D\le1596$. At $a=30$ we already have $4B=1620$, and $B$ increases thereafter. **Only 29 remains to be excluded.**

At $a=29$, $B=379$. If $n=1$, then $D=0$ and (9) gives $c\le85$. But $f\le15$ gives $3(379-c)\le714$, impossible.

Thus $n=0$ and $4B\le1560-10D$ gives $D\le4$. The only possibilities are $D=0,3,4$. Here (9) reads $469+58D\le15c\le513+48D$.

* **$D=4$.** Then $c=47$, $d=166$ and $r=187$. By (5), $f\ge51$, while (6) gives $f\le50$.
* **$D=0$.** The following table uses (5) to bound $o=99-f$. In every row the required left side of (7) exceeds the largest possible right side.

| $c$ | $d$ | Maximum $o$ | $54(231-d)$ | Maximum $27o+o^2$ |
|---:|---:|---:|---:|---:|
|32|179|40|2808|2680|
|33|176|42|2970|2898|
|34|173|43|3132|3010|

* **$D=3$.** Then $c=43$, $d=170$ and $r=200$. We have $P\ge379-43=336$. Now (5) gives $f\ge53$ and (6) gives $f\le53$.

### The final count of edges

We have 53 full and 46 ordinary vertices. By (7) the number of edges joining the two groups is at least

```math
\left\lceil\frac{53\cdot46}{9}\right\rceil=271.
```

To get an upper bound, first consider the three pairs with repeated labels. No label occurs three times. Both full common neighbours of the first two vertices would have to see the third, since a label present inside a full closed neighbourhood cannot also occur outside it. These two common neighbours would then have three common neighbours themselves.

Thus six distinct vertices carry repeated labels. Each is ordinary, since its equal partner is outside its closed neighbourhood. Each has at most two full neighbours, since any full neighbour must also see its partner.

Now consider the triangles assigned words in Section 7. At least 168 of the 170 words of weight 48 are sums of two short words, so have three centres. Except on at most two assigned triangles, every ordinary vertex of the triangle is therefore a centre of its assigned word. Each ordinary vertex is a centre of at most three words, accounting for at most six edges to full vertices. Each exceptional triangle can add at most two edges between the groups.

Allowing six edges for each of 40 ordinary vertices, two for each of the six with repeated labels, and two more per exceptional triangle gives at most

```math
40\cdot6+6\cdot2+2\cdot2=256.
```

The same edges cannot number both at least 271 and at most 256. This proves the bound of **28**. ∎

## 9. Why 25 colourings require at least 34 maximum independent sets

Recall that $c$ counts the words of weight 44 in the span of the short words. For $25\le a\le28$ we proved that this span has dimension nine. Dropping the nonnegative terms in the lower bound in (9) gives $15c\ge1830-60a+B$.

| Short words $a$ | $B$ | Lower bound on $c$ |
|---:|---:|---:|
|25|276|41|
|26|301|39|
|27|324|36|
|28|351|34|

We will turn each of these words into an independent set of size 22. The essential point is to show that **different words give different sets**.

### Finding the 22 points

For a word $Z$ of weight 44, the 55 points outside it are twos or fours. Their values total 154, giving exactly 22 fours. Let $I_Z$ be those fours. Each four has six neighbours outside $Z$, whose values sum to $44-8\cdot4=12$. All six are twos. Thus no two points of $I_Z$ are adjacent.

To see why 22 is the maximum, apply the least eigenvalue $-4$ to the centred indicator of any nonempty independent set $I$ of size $q$. We obtain

```math
-14q^2/99\ge-4(q-q^2/99).
```

Thus $q\le22$. At equality the centred indicator is an eigenvector with eigenvalue $-4$, giving $A1_I=4(\mathbf1-1_I)$. In particular every vertex outside $I$ has exactly four neighbours in $I$.

### Which words can avoid those 22 points?

Fix such an $I$ of size 22. Let $W$ be a nonzero word of $C$ disjoint from $I$. It cannot be short. Indeed, counting edges between a short word $X$ and $I$ in both directions, with common vertices allowed, gives

```math
3|X\cap I|+4\cdot22=4(36-|X\cap I|),
```

so $|X\cap I|=8$.

A vertex outside both $I$ and $W$ has four neighbours in $I$. They belong to four different triangles through the vertex, and in each triangle the remaining point must also miss $W$. Only three triangles remain. Thus $t\le3$ there, and in fact $t\le2$ by evenness. **Every four must lie in $I$.**

For clarity, let $j_i$ count outside values $i$ for a word of size $s$. The two moments from Section 1 and the count $99-s$ give the following table.

| $s$ | $j_0+j_6$ | $j_4$ |
|---:|---:|---:|
|48|3|$27+3j_0$|
|52|8|$28+3j_0$|
|56|15|$25+3j_0$|

In every row there are more than 22 fours. The only remaining weight is 44, and its set of fours must be exactly $I$.

### Why two different words cannot give the same set

Suppose two different nonzero words avoid $I$. Their sum also avoids $I$, so all three have weight 44. Label the 77 remaining points with two bits recording membership in the first two words. The three classes $10,01,11$ each have size 22, since each pair of those classes has size 44. This leaves eleven points labelled $00$. Call this set $B_0$.

We count the neighbours of these eleven points.

**At a point of $I$.** The seven neighbour pairs have equal labels within each pair. Each of the three words selects four pairs. Thus there are two pairs of each nonzero label and one $00$ pair. In particular the two neighbours in $B_0$ are adjacent.

**At a point of $B_0$.** Four triangles go to $I$. Their other vertices also have label $00$, so this gives four neighbours in $B_0$. In each of the remaining three triangles the other two labels are equal. Our point is a two for each word, so each word selects two of those three pairs. Therefore each nonzero label occurs on exactly one pair. There are no further neighbours in $B_0$. The graph induced on $B_0$ has degree four everywhere and no triangles, since every internal edge completes to a point of $I$.

**At a point of nonzero label.** Exactly one of the three words misses it. For this word the point is a two. The four triangles to $I$ have mates with the same nonzero label as the point. Two of the three remaining triangles have both other vertices in the word. In the last triangle both other vertices miss the word. Their labels must add to the point's label, so one is $00$ and the other is the point's own label. Hence there is exactly one neighbour in $B_0$.

Two nonadjacent points of $B_0$ can therefore have no common neighbour outside $B_0$. Both their common neighbours must lie inside it. For the adjacency matrix $D_0$ of this eleven-point graph we get

```math
D_0^2=2\,\mathrm{Id}-2D_0+2J.
```

On the ten-dimensional space perpendicular to the constants the eigenvalues are $-1\pm\sqrt3$. They must occur equally often because the characteristic polynomial has integer coefficients. The trace would be $4+5(-1+\sqrt3)+5(-1-\sqrt3)=-6$. But the diagonal is zero.

This contradiction proves that each word of weight 44 supplies a different maximum independent set. The first table of this section now gives **at least 34** whenever there are 25 or more short words. ∎
