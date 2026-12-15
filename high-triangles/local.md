# A local inequality for the 102 bound

**Andrew Buchanan · 16 December 2026 · Proof of [Lemma 10](README.md#r102-load)**

The sum in [equation (18)](README.md#r102-sigma) leads to a local question. Can a single point make a negative contribution?

Only three numbers of rooks could cause trouble. We find 104 diagrams to consider. We rule out 98 with one local calculation and the other six by hand.

The key observation is about two points that still need a common neighbour. Suppose the neighbours still to be found for the first point must all lie in one group, and those for the second must all lie in another. If the groups are disjoint, no common neighbour is possible. If the groups overlap, count the places available to both points in each group. This is the part of [repeated counting](../double-partners/README.md) we need here. A single comparison for each pair suffices.

## The target

In an SRG(99,14,1,2), fix p. Its neighbours form seven pairs. Call the neighbours of p near points and the other 84 points apart from p far points. Each pair with p forms a triangle called an axis. Mark an edge ij between axes whenever they lie in a rook through p. Let e count edges, a axes of degree one and f axes of degree six. Assume disjoint highs, so f at most one. We need

$$
\sigma=(e-11)^2-1-a+2f\ge0.
$$

For e at most eight or at least fourteen this follows from a at most seven. Seven leaves are impossible by parity. Counting edges at leaves gives e at most a + choose(7-a,2). This gives a at most three for e=9 and at most one for e=13. Only 10, 11 and 12 remain.

Call the two near points of each axis its signs. Write $B_{ij}$ for the four far points indexed by one signed neighbour on each of i and j. Each nonmate pair of neighbours of p has one other common neighbour. Each far point sees two neighbours of p, necessarily nonmates. The resulting 21 cells partition the 84 far points. A rook on ij must use exactly $B_{ij}$ for its corners and its internal edges there are the four sides joining corners sharing a sign. Conversely these four sides give a rook. Each point outside any rook sees exactly one point in it, since pairs inside have their full common-neighbour counts there and the 90 outward edges exhaust the 90 outside points.

## A way to detect a missing rook

Call a pair of axes *present* if it gives a rook and *missing* otherwise. The defect below measures how far the nine associated points fall short of the neighbour counts in a rook.

For adjacency matrix A set $W=3I-A+J/9$. Here $J$ is the all-ones matrix. From $A^2=12I-A+2J$ we get $W^2=7W$, $AW=-4W$ and $W1=0$. Let $z_{ij}$ be W times the indicator of p, the two axes and their cell. It vanishes at p and all near points. In cell F its value is a baseline minus the number of neighbours in $B_{ij}$. The baseline is 2 on ij, 0 on a cell meeting ij once and 1 on a disjoint cell. Around each axis the six z vectors sum to zero. Indeed, at a far point the number of neighbours in cells on that axis is two if incident and four otherwise, counting common neighbours with each of its signs and discounting the near mate. These equal the baseline sums.

Here is why a missing cell has at most two edges. A diagonal edge inside a cell prevents every side. For instance if 00 sees 11, its two common neighbours with the first-axis sign 1 are already 11 and the first-axis sign 0, forbidding 10. Interchanging axes and endpoints gives the rest. Thus internal degree is at most two, and z=0 exactly for a rook by the side criterion and domination. In particular degree five is impossible by the axis sum. Symmetry gives

$$
\langle z_E,z_F\rangle=7\sum_{w\in B_F}z_E(w).
$$

Three edges would be three sides and give squared norm 14 by this formula. An integral vector of this norm with eigenvalue -4 and sum zero has seven entries of each sign of magnitude one. An entry of absolute value at least two would require mass at least eight of the opposite sign, forcing squared norm at least sixteen. Each negative site sees at least four positives, accounting for at least six pairs. All 7 x 6 possible common-neighbour incidences for positive pairs are therefore used up. Yet the two endpoints of the absent side are positive and share a near point of value zero.

## Finite reduction

The [first checker](local/slack.py) chooses subsets of the 21 pairs, retaining nondecreasing degrees, no five, f at most one and negative sigma. Permutations within ties give a canonical representative since all vertex orders by degree have been allowed.

For each edge take its rook as central and look at the ten pairs on the other five axes. Call these axes passive and the nonrook pairs there missing. We tested every missing graph with up to three edges and the four-edge graphs other than a star and a four-cycle. The latter four tested shapes are a path, a fork, a triangle with pendant edge, and a triangle plus disjoint edge. The simple test at four edges is maximum degree below four and a leaf present.

| e | negative diagrams | some tested centre | exceptions |
|---|---:|---:|---:|
|10|37|35|2|
|11|64|60|4|
|12|3|3|0|

## The 98 diagrams and their twelve shapes

Take any centre selected by the test above. We shall see that even a partial neighbourhood around it is impossible.

Label the four corners of the central rook 0, 1, 2 and 3. Call these labels colours. Opposite pairs are 0 with 1 and 2 with 3. Thus the colour opposite x is x XOR 1, using bitwise exclusive or. Every passive site (a point in one of the ten passive cells) sees a unique central corner by domination, giving its colour. Each corner already sees two near points and two central corners. Its ten remaining neighbours are passive since sites involving one central and one passive axis already see a central near point.

Fix a colour. On each passive axis its multiplicity across incident cells is four, two per sign by the common-neighbour count with that corner. In a passive rook cell it occurs exactly once by domination. Subtract one from each cell multiplicity. The differences sum to zero at each axis and are supported on the missing graph. Delete leaves successively, forcing zero on their edges. Only an odd triangle can remain in the tested shapes, again forcing zero. So each passive cell contains each colour once.

A passive site of colour x must see five passive sites, one of each colour plus one extra of the opposite colour. Count common neighbours with each central corner. Its own corner needs one, each adjacent corner already has that own corner in common and needs one more, and the opposite needs two. These witnesses must be passive.

Mark 59 points comprising p, all near points, the four central corners and the 40 passive sites. Each of the remaining 40 points belongs to a cell involving one central and one passive axis. It sees a unique passive sign t. For passive sites v,w and a passive sign t define

$$
r(i,j)=2-\mathbf{1}_{i\sim j}-|N(i)\cap N(j)\cap U|,\qquad h_v(t)=r(v,t),
$$

where $U$ is the marked set and $N(i)$ denotes the neighbours of $i$.

Exactly $h_v(t)$ neighbours of v outside the mark are in group t. Consequently

$$
\boxed{r(v,w)\le\sum_t\min\{h_v(t),h_w(t)\}.}
$$

This is the key test. Even if v and w each have six places left, those places may be in incompatible groups. For a site in a passive rook cell neither of its axes is available outside the mark by domination. For two disjoint rook cells only the fifth axis can serve both. Their mutual marked count is already final once rook-to-rook edges are set. A missing cell would have to avoid all four axes to supply a common neighbour. For either sign t of the fifth axis, $h_v(t)$ equals 2 minus the number of passive neighbours of v in that signed half. This permits testing one axis at a time.

## What the local check enumerates

The [first local checker](local/cone.cpp) enumerates the following choices. The final test may be applied earlier whenever the counts on which it depends are already fixed.

1. Each passive rook cell has three choices of opposite permutation, x XOR k for k=1,2,3. Remove its two internal neighbours per site from the five demands. The remaining colour incidence matrix is $I + P_1 + P_k$ for the XOR permutations. Here $P_k$ sends colour x to x XOR k. Only the three disjoint cells can contribute. A point in a cell sharing an axis with the rook already sees a sign in the rook, so domination forbids it to see a corner there. Between disjoint rook cells the edges are a perfect matching. Enumerate reciprocal permutations by projecting all decompositions of this matrix into three permutations onto the rook slots. This loses nothing. Subtract any actual rook matchings and the residual nonnegative matrix has equal row and column sums. It decomposes by repeatedly taking a perfect matching, which exists since each subset sends its full degree into columns of the same capacity. This does not require an individual missing cell to be matched bijectively.
2. Retain the least assignment under permutations of the passive axes preserving the shape and the eight permutations of colours preserving central opposites. For each rook cell and each source colour, each disjoint missing cell must send its one such site to one site in the rook cell. Permute the remaining target multiset over these sources, charging both ends. Reject exhausted demands and common-neighbour overflows. A partial graph exceeding a quota cannot be repaired by adding edges.
3. Each passive axis splits each incident cell two and two, separating opposites in a square. Choose the half containing colour zero in the first incident cell as positive by sign exchange. Each colour occurs twice per positive half across the four cells. Two positive halves on distinct axes intersect once, forcing the full four sign combinations. Reject common-neighbour overloads, including any site seeing more than two passive sites per half, or more than one on an incident axis where adjacency or the mate already costs one. Apply the fifth-axis test above, then the full inequality for all pairs of sites in rook cells, whose neighbours in the mark are now final.
4. In increasing missing-site order fill each remaining colour demand by choosing one or two later sites with reciprocal capacity. This exhausts undirected possibilities because earlier edges are fixed. Check the inequality on every passive pair. The program stores only 54 vertices, omitting p and the four central signs, and does not need the internal central square edges. None of those omissions affects the common-neighbour counts used in the inequality. Earlier quota screens can safely undercount.

The counts and instructions for both implementations are [below](#reproduction).

## The six exceptions

In the list below 04 means the edge joining axes 0 and 4. Each row gives all present edges. We write $z_{04}$ for the defect of pair 04, and similarly for other pairs.

    1. 04 14 23 25 26 35 36 45 46 56
    2. 13 24 25 26 34 35 36 45 46 56
    3. 06 16 24 25 26 34 35 36 45 46 56
    4. 12 13 14 25 26 34 35 36 45 46 56
    5. 12 13 24 25 26 34 35 36 45 46 56
    6. 13 14 15 23 24 26 35 36 45 46 56

**Cases 1–3.** In 1 add the axis equations on 0,1,4 and subtract the others. This leaves $2z_{01}$=0, impossible for a missing cell. In 2 and 3 add 0,1 and subtract the others to obtain $z_{01}=z_{23}$. The three pairs on 4,5,6 are present, impossible by the hand argument below.

**Case 4.** In 4 the equations at 3,4 give $z_{03}=-z_{23}$ and $z_{04}=-z_{24}$. Hence $z_{02}=z_{03}+z_{04}$. Likewise $z_{01}=z_{05}+z_{06}$. The equation at 0 now gives $2(z_{01}+z_{02})=0$, so $z_{01}=-z_{02}$. On cells 03 and 04 both $z_{01}$ and $z_{02}$ are nonpositive, hence both vanish on those two cells. By the inner product formula $z_{01}$ is orthogonal to $z_{03}$ and $z_{04}$. But $z_{01}$ is minus their sum, so vanishes.

**Cases 5 and 6.** In 5 the equations at 2,3 give $z_{02}=z_{03}=-z_{23}$. In 6 those at 3,4 give $z_{03}=z_{04}=-z_{34}$. Defects of intersecting missing pairs cannot agree. On the first cell its own defect is positive somewhere whereas the other is nonpositive everywhere there.

## The remaining hand argument, after Cinna Davis

This part is Davis's equal-defect obstruction, relabelled. See [ten-grid-bound](https://github.com/1337isnot1337/conway-99/blob/a1c4847aee2e69e1f5e25bd2c30c203d991c793d/research/grids-and-triangles/ten-grid-bound.md). The defect method and the organisation around a central grid also owe credit to Davis. We include the argument so the reader can check all six exceptions here.

Suppose 01 and 23 are both missing, $z_{01}=z_{23}$ and all three pairs 45, 46 and 56 are present. Write z for the common defect. On either special cell the internal degree is one plus the degree into the other. At most two internal edges force all four degrees to be one and no edges across. So z=1 on eight sites and its squared norm is 28.

On each square 45,46,56 the sum of z is zero by domination. On cells joining a special axis to a remaining axis z is nonpositive. Adding the eigenvector equations at the two signs of each remaining axis shows these nonpositive values all vanish. On the four mixed cells 02,03,12,13 write z(w)=-$n_w$. Their n sum to eight by orthogonality to constants. At a square site s let $b_s$ count neighbours in 01, equally in 23. Then z(s)=1-$b_s$ and b sums to four per square.

Each mixed site w has one neighbour in each square. Evaluating $Az=-4z$ there gives

$$
\sum_{s\sim w,\ s\text{ in the three squares}} b_s+
\sum_{u\sim w,\ u\text{ mixed}} n_u = 3-2n_w.
$$

Indeed the two special cells contribute $2n_w$ and the squares contribute three minus the first sum.

Hence exactly eight mixed sites have n=1 and all others zero. These eight receive total b at most eight. The squares must contribute twelve to squared norm. At a square site s the same equation gives $N_s=2-b_s+b_{\mathrm{opposite}}$ for the number of adjacent negative mixed sites. Here the other two squares give nothing since they share an axis. If $b_s$ is at least two then $N_s$=0. Thus a two faces a zero and a three faces a one. Four cannot occur.

| b values | squared norm | sum b N |
|---|---:|---:|
|1111|0|8|
|2110|2|4|
|2200|4|0|
|3100|6|4|

For example, the entry 2200 means that two sites have value two and two have value zero. Each two must be opposite a zero, so the twos lie on a common side. The norm triples allowed by both totals are (4,4,4) and (2,4,6). The two sites of a square on a given sign form a side. The sum of z on each positive half of a square has magnitude two on one axis and zero on the other at norm four, and magnitude one on both at norms two and six. The two incident sums must cancel at each positive sign by the eigenvector equation there, since all its other neighbours have value zero. Three nonzero contributions cannot pair up in the first case. A two cannot cancel a one in the second.

## Consequence

All negative contributions have been excluded in this calculation. Equation (17) gives K nonnegative independently of Lemma 10. Therefore 117R + sum sigma + K = 11880 + 24H and H at most seven give R at most 102 as before. The high-triangle proof and the double-partner step are unchanged.

## Reproduction

The four source files in [local](local/) take no input files. Run them from the high-triangles directory. Use Python 3.11 or newer and a C++20 compiler with assertions enabled. The commands below assume an x86-64 machine with POPCNT and a Unix-style shell. On Windows use the corresponding .exe names.

```sh
python -I -B local/slack.py
python -I -B local/slack_check.py
clang++ -std=c++20 -O3 -mpopcnt local/cone.cpp -o cone
clang++ -std=c++20 -O3 -mpopcnt local/cone_check.cpp -o cone_check
./cone
./cone_check
```

Require normal exit with code zero from every program. The [first Python program](local/slack.py) checks the six exceptions in the list above. The [second](local/slack_check.py) examines all $2^{21}$ labelled graphs and generates all permutations of the twelve templates. Its counts of labelled diagrams with a tested centre and without one are respectively (100170, 1470), (145131, 2940) and (4200, 0) at 10, 11 and 12 edges. It checks the exception orbits and ends with `PASS`.

The first C++ program ends with `COMPLETE no survivors`. Its time guard makes a timeout inconclusive. Here are the observed counts before the last comparison. The first column names the graph of missing pairs. A full arrangement has every edge between the 40 passive sites decided.

```text
shape labelled representatives maps signings full
zero 14160 64 18 0 0
one 23868 775 127 0 0
disjoint 33033 1490 186 48 0
intersect 101164 7738 2118 460 0
p3_edge 41060 3167 518 656 0
path3 45993 6840 38434 27184 0
star 141696 6376 35870 16612 0
triangle 177300 4636 16069 9803 0
triangle_edge 59100 1596 219 2143 0
path 19411 2947 6702 52744 0
fork 22600 3253 230023 938616 34
paw 29544 4233 4202256 16019136 9
total 708929 43115 4532540 17067402 43
```

The columns count labelled rook choices, representatives after relabelling, assignments of contacts between rook and missing cells, choices of signs, and full arrangements reaching the last test. All 43 fail that test.

The [second C++ program](local/cone_check.cpp) was written from the mathematical description without consulting the first program. It generates the twelve shapes by relabelling five-axis graphs. It chooses matchings directly from the remaining colour counts and narrows the possible sign assignments as it goes. In particular it can reject a matching immediately when two sites of the same colour would share three neighbours, one in each square and their central corner. It also applies the final comparison progressively as individual sites are completed. The intermediate counts therefore need not agree. In our run it retained 234581 labelled rook assignments in 15162 symmetry classes. Of 163479722 sign assignments it considered, 959519 reached the stage of filling edges in missing cells. None survived. Require a complete JSON object with twelve shapes, zero survivors in each and `"complete":true`.

The separate implementations and proof reviews are internal checks in the same research project, assisted by Codex. This reproduction covers Lemma 10 alone.
