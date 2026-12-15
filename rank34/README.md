# At most 912 roots in the positive companion lattice at rank 34

**Andrew Buchanan · Research note 3 · 15 December 2026**

A hypothetical Conway graph gives us a lattice, an array of points in Euclidean space. How many of its points can lie at squared distance two from the origin? We bound this number in one case. The key is to measure the dimension left over after accounting for a large family of roots. Sometimes there is too little room left for the graph's 99 vertices to meet their joint constraints.

**Theorem.** Let $A$ be the adjacency matrix of an SRG(99,14,1,2), $J$ the all-ones matrix, and $Q$ the orthogonal projector onto the real 3-eigenspace. Define

$$
B_0=\sqrt7 Q\{z\in\mathbb Z^{99}:\mathbf1^Tz=0\},\qquad
r=\operatorname{rank}_{\mathbb F_7}(27I-9A+J).
$$

If $r=34$, then $B_0$ contains at most **912** vectors of squared norm two, counting both signs. This includes the possibility of no roots. We neither exclude rank 34 nor assert that the bound is attained.

## 1. From the graph to root systems

The graph equations give $A^2=12I-A+2J$ and $7Q=4I+A-2J/11$. Thus the image defining the lattice is discrete and on sum-zero sources the inner product is $z^T(4I+A)w$, integral with even diagonal. For a root $u$, the vector $k=\sqrt7 u$ is integral, with sum zero, squared norm 14 and $Ak=3k$.

Each sign occurs at least six times. Indeed on either sign support the induced adjacency matrix sends the positive magnitudes to at least three times themselves, so has spectral radius at least three. On at most five vertices and with maximum degree at most three this requires a cubic component, necessarily a forbidden four-clique. At degree four the neighbours form a submatching, giving a subgraph of the cone over two disjoint edges, of spectral radius at most $(1+\sqrt{17})/2<3$. With at least twelve nonzero entries a magnitude of two would already cost 15. Hence $k$ is ternary.

We use the classical ADE classification of simply laced root systems and its standard root and weight tables (Bourbaki, *Lie Groups and Lie Algebras*, Chapters 4–6, Plates I and IV–VII). Reflections in the roots preserve this integral lattice. The roots split into orthogonal components. The Gram matrix of the generators $\sqrt7 Q(e_i-e_{99})$ has rank $r$ modulo seven. Indeed on the sum-zero space the dot product is nondegenerate since 99 is a unit, and $27I-9A+J$ kills constants and restricts to $-2(A+4I)$ modulo seven. Appending roots to these generators leaves the rank unchanged because they are integral combinations of them.

Consequently the sum of the modular ranks of simple-root blocks is at most 34. For $A_l$ the cost is $l$ less one if seven divides $l+1$, and $l$ otherwise (determinant $l+1$ and a leading minor of determinant $l$). For $D_l$ it is $l$ by determinant four. No $A_l$ with $l>34$ fits.

For a real irreducible root space R of dimension l, set
lambda_i=sqrt(7)P_R e_i. Then

    sum_i lambda_i lambda_i^t=7I_R,
    sum_i ||lambda_i||^2=7l,
    sum_i lambda_i=0,
    ||lambda_i||^2<=42/11.

The last inequality is P_R<=Q. Root pairings of each lambda_i belong to
{0,1,-1}. Since the pairings with all coordinate differences are ternary, the coordinates take at most two consecutive values. Their sum is zero. This gives, in type A_(n-1),

    lambda_i=1_(S_i)-(k_i/n)1,  k_i=|S_i|,
    ||lambda_i||^2=k_i(n-k_i)/n.

This includes the zero weight with k=0 (or n). For n=31,32,33,34,35 the norm
bound allows only k in {0,1,2,3,4,n-4,n-3,n-2,n-1,n}. Equivalently write
lambda_i=epsilon_i(1_(T_i)-k/n) with epsilon_i=+/-1 and 0<=k<=4.
The sign is only a representation of the ACTUAL weight, not a free switch
of the graph or a new independent choice.

For the other types move each projection into a dominant chamber. Pairings with simple roots are zero or one, and the pairing with the highest root is at most one. Thus a nonzero projection is a fundamental weight at a node of highest-root coefficient one. The standard tables give no such node for E8, squared norms 4/3 in E6 and 3/2 in E7, and 1 or l/4 in D of rank l. Hence the E6 and E7 traces would require respectively 63/2 and 98/3 nonzero projections. In D of rank at least 16 the fork weights exceed 42/11 and the vector weights would require at least 112 projections. These cases are impossible.

## 2. The actual residual Gram, not an independently chosen matrix

For an A_l component with 7 not dividing n=l+1, define the rational matrix

    H=7Q-(lambda_i.lambda_j)_(i,j)=7(Q-P_R).

Its denominators are prime to 7. We claim

    rank_F7(H)=r-l.                                  (1)

To justify this despite possibly nonprimitive root embedding, append a
simple-root basis to the integral generators g_i=sqrt(7)Q(e_i-e_99) of B0.
The combined generating Gram still has rank r modulo 7: the g_i generate
the WHOLE lattice, by definition. The root block is
invertible modulo 7. Eliminating it gives rank l plus the residual Gram
on the g_i, exactly C^t H C for C=[e_i-e_99]. Finally H1=0 and 99 is a
unit modulo 7. The sum-zero subspace is a complementary nondegenerate
space, so rank(C^t H C)=rank(H). This proves (1).

For distinct original graph vertices,

    H_ij=A_ij-2/11-lambda_i.lambda_j,
    H_ii=42/11-||lambda_i||^2.

Modulo 7, 2/11=4 and 42/11=0. Thus the unprojected off-diagonal term is
always 3 or 4, never zero. In particular, if two lambda projections are
zero, their H pairing is nonzero.

A symmetric rank-d matrix over F7 can be represented as
H_ij=<v_i,v_j> in a nondegenerate d-dimensional bilinear space. These v_i
must realize the SAME H and actual graph entries; we only use necessary
consequences of this representation. For a nonzero short weight k let
t_i=epsilon_i v_i. If two vertices have the same short size k and the
same t vector, putting c=|T_i intersect T_j| gives

    epsilon_i epsilon_j (A_ij-4)=c-k (mod 7).           (2)

The left side is 3 or 4. For k=1 or 2 the right side is in {-2,-1,0}.
Consequently vertices of either short type 1 or short type 2 have DISTINCT
t vectors within that type. No distinction between named graph vertices
is lost by projecting.

## 3. Excluding A34: its radical cannot disappear in the ambient lattice

A34 has modular root rank 33. In its standard coordinates take
h=sum_(j=1)^34 j alpha_j=(1,...,1,-34). It is a nonzero radical vector of
the root Gram modulo 7. Its pairings with coordinate projections are

    h.lambda_i=k_i-35*1_(35 in S_i)=k_i (mod 7).

Thus h pairs trivially with ALL actual B0 generators only if all k_i have
the same residue t modulo 7. But the exact frame trace gives

    sum_i k_i(35-k_i)=7*35*34.

Reducing modulo 7 yields -99t^2=0, hence t=0. The allowed weights listed
above then have k_i=0 or 35, so all projections vanish, contradicting
trace 238. Some generator therefore has nonzero pairing with h.

Appending that generator to the rank-33 root Gram adds a nondegenerate
two-by-two block on the radical direction and the new vector. The rank is
at least 35, impossible at r=34. This uses an actual generator and no
primitive-index or discriminant-exponent assumption. A34 is excluded.

## 4. Excluding A33 with a rank-one residual

Here n=34, so (1) gives rank H=1. The possible H diagonals by short k are

    k:       0  1  2  3  4
    H_ii:    0  5  1  2  1       in F7.

A zero lambda would have H diagonal zero, hence a zero row in a symmetric
rank-one matrix, contradicting its nonzero off-diagonal entries. Thus k=0
does not occur. All nonzero diagonals of a rank-one matrix have the same
square class. Type 1 cannot mix with types 2,3,4. If all 99 were type 1,
their real norm sum would be 99*33/34, not 7*33. Therefore only types 2,3,4
occur. Their counts satisfy

    a2+a3+a4=99,
    64a2+93a3+120a4=7*33*34=7854.

The unique nonnegative solution is (69,6,24). For example, eliminating a2
gives 29a3+56a4=1518, whence a4=24 modulo 29 and nonnegativity fixes it.
But the norm-one sphere in a one-dimensional nondegenerate space has at
most two vectors. Equation (2) permits at most two type-2 vertices, not
69. A33 is excluded. The saved diagnostic also checks the count equation.

## 5. Excluding A32 with a rank-two residual

Now n=33. Types 1 and 2 have H norms 2 and 3 respectively. A nonzero-norm
sphere in a nondegenerate binary form over F7 has at most 8 vectors;
this is also enumerated for both form classes in the diagnostic. By (2),
a1<=8 and a2<=8.

Zero lambda projections have isotropic residual vectors, with every pair
having nonzero pairing. A binary nondegenerate form has at most two
isotropic lines, and two vectors on one line pair to zero. Hence a0<=2.
All other projections have short size 3 or 4. Their squared norms, in
units 1/33, are at least 90, whereas types 1 and 2 have numerators 32 and
62. The total norm numerator is therefore at least

    8*32+8*62+81*90=8042 > 7*32*33=7392.

This contradicts the frame trace. A32 is excluded, even if other root
components occur: H here projects away only this A32 component.

This completes the rank-two case.

## 6. Excluding A31: one small exhaustive finite-field check

For n=32, rank H=3. The H norms of short types 1 and 2 are 1 and 6. Using
the SAME actual off-diagonal equation, for two type-1 residual t vectors
their inner product lies in {4,5,6}; for type 2 it lies in {2,3,4,5}.
Equation (2) still ensures distinct vectors within each type.

Every nondegenerate ternary form over F7 is congruent to diag(1,1,d) for
d=1 or 3. This does not need an external classification table: diagonalize
in odd characteristic; any binary diagonal form represents 1 because
the two sets of four possible scaled squares intersect after translation.
Split off norm-one lines twice and rescale the last coefficient to its
square-class representative. The same argument gives the two binary forms
used above.

The diagnostic enumerates both ternary forms and forms the necessary
compatibility graphs on their norm spheres. Exhaustive
clique search, gives:

| Form | Short type | Sphere size | Maximum compatible set |
|---|---:|---:|---:|
| diag(1,1,1) | 1 | 42 | 4 |
| diag(1,1,1) | 2 | 56 | 4 |
| diag(1,1,3) | 1 | 56 | 8 |
| diag(1,1,3) | 2 | 42 | 7 |

The two forms each have eight isotropic projective points,
also checked explicitly. Zero lambda projections therefore number at
most eight: two residual vectors on the same isotropic line would pair
to zero. Thus a0<=8,a1<=8,a2<=7. The other projections have short size
3 or 4. Their norm numerators in units 1/32 are at least 87; types 1
and 2 have numerators 31 and 60. Consequently

    sum_i 32||lambda_i||^2
      >=87*(99-8)-56*8-27*7=7280
      >7*31*32=6944.

## 7. Excluding A30 with a rank-four residual

Here n=31. In units of 1/31 the norm numerators are 0,30,58,84,108, with sum 6510. Types 1 and 2 both have residual norm 4. For two vertices of the same short type k,

    <t_i,t_j> = epsilon_i epsilon_j (A_ij-4) - c + k^2/31 (mod 7),

where c is their short-subset overlap. Since 31 has inverse 5, the allowed products are {0,1,2} and {0,1,2,3} respectively. Within each type the vectors are distinct by (2).

For m zero projections, the residual vectors are isotropic and their
off-diagonal products are 3 or 4. The entrywise squared Gram is 2(J-I).
Its rank is m except when m-1=0 mod7, when the rank is m-1. Squared
bilinear products factor through the 10-dimensional symmetric square of
the four-dimensional vector space, so this rank is at most 10. Every
m>=12 has rank at least 11; m=11 has rank 11 as 10 is nonzero mod7.
Consequently m<=10. This argument uses all pairs of the same original
vertices, not independently realizable scalar constraints.

If a1<=M1,a2<=M2, all other nonzero short weights cost at least 84, hence

    6510 >= 84*(99-10) -54*M1 -26*M2.

The independently verified first-form bounds 11,13 give 6544>6510. The
second-form bounds 8,20 give 6524>6510. Both form classes are impossible;
therefore A30 is excluded. Using simultaneous individual maxima is a
relaxation and cannot invalidate either contradiction.

The two forms here are diag(1,1,1,d), with d equal to 1 and 3 respectively. Their norm-four spheres contain 336 and 350 vectors. Join distinct vectors when their product is allowed. The following are upper bounds on clique sizes.

| d | Type 1 | Type 2 |
|---|---:|---:|
| 1 | 11 | 13 |
| 3 | 8 | 20 |

To check a forbidden clique size, fix one first vertex v. A reflection in x−v, or the negative of a reflection in x+v, takes any sphere point x to v since at least one of these two directions has nonzero norm. For the second point use every orbit under reflections perpendicular to v. Each such reflection fixes v. For each representative search its common neighbours with v for the remaining clique. Greedy colouring bounds the number of further points because each colour can contribute at most one. The checker verifies the transformations and exhausts these branches.

## 8. Counting the roots

Only A of ranks 1 through 29 and D of ranks 4 through 15 remain. Their signed counts are respectively $l(l+1)$ and $2l(l-1)$. Start with $F(0)=0$. For each budget $c=1,\ldots,34$, take the maximum of zero and $v+F(c-w)$ over the listed components with cost $w\le c$ and count $v$. Every nonempty collection has a last component, so this recurrence covers all possibilities. It gives $F(34)=912$. For example A29 and A6 together cost 34 and contribute 870 + 42 in this abstract calculation. Their simultaneous occurrence in a graph is not assumed.

## Reproducing the finite checks

Run with Python 3.10 or later, standard library only, assertions enabled, from this directory.

```
python -I -B check_small.py
python -I -B check_four.py
```

Require **PASS** in the first JSON object's `verdict` and the second's `status`. The first checks the small forms and intermediate counts through the exclusion of A31 (intermediate ceiling 954). The second checks A30, the two trace contradictions and the final 912 recurrence. A time limit or incomplete status proves nothing. Neither program generates a 99-vertex graph.

This computer-assisted note was developed with OpenAI ChatGPT and Codex, including separate AI checks of the arguments and independent implementations of finite calculations. The programs here are the checking implementations. External peer review and formal verification remain open.
