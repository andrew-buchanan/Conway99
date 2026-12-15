# Double partners by repeated counting

**Andrew Buchanan · Research note 4 · 16 December 2026**

**A shorter computational proof of a theorem of Cinna Davis.** Two guests each have a choice of chairs 1 and 2, and no others. Between them they must take both chairs. You can cross them off everyone else's list without deciding who sits where.

The same principle settles a question about pairs of triangles in Conway's 99-graph problem. We first explain the question and then show how to apply the counting rule.

[Davis](https://github.com/1337isnot1337/conway-99/blob/142736721631af16126eda0ad5b97322f12685f9/research/grids-and-triangles/double-partner-witness.md) proved the exclusion below. We retain their six grids and their tests on one outside point. Their program searches for a simultaneous choice of 61 outside points. We show that repeated deletion alone rules out every one of the same 919,143 starting arrangements. Two separately written programs give the same answer.

## The idea

Suppose a point has room for eight more neighbours. If six different requests need 2, 2, 1, 1, 1 and 1 neighbours, and no neighbour can serve two requests, all eight places are spoken for. Any proposed neighbour serving none of the six can be crossed out **everywhere**. Another point may have been relying on that very proposal. Repeating this step turns equality at one point into an impossibility at another.

## The six grids

Assume a simple undirected graph on 99 points. We say two points *see* each other when joined. Each point has 14 neighbours. Two distinct points have one common neighbour when joined and two otherwise. Consequently the neighbours of any point form seven disjoint edges. Each edge belongs to a unique triangle.

A *grid* consists of nine points joined exactly when they lie in a common row or column of a three-by-three square. Call its rows and columns *lines*. Every outside point sees exactly one grid point. Indeed any two points in the grid already have all their common neighbours inside. The grid sends $9(14-4)=90$ edges to the 90 outside points.

Two distinct grids are disjoint, meet in one point, or share exactly one line. To see this, a shared edge gives its entire triangle. A shared nonedge gives the two common neighbours and hence two intersecting lines. The lines determine the grid, since each remaining corner is the second common neighbour of the corresponding two line points. Two grids sharing a line have no edges between their remaining points.

Fix a triangle $T=(a,x,y)$ and two distinct grids $A,B$ containing it. Choose a neighbour $p$ of $a$ in $A$ off $T$, and similarly $q$ in $B$. A *partner* is a disjoint triangle $(b,u,v)$ joined to $T$ by just the two edges $xu,yv$. Thus $a$ and $b$ are the unmatched points. Call $p$ a *witness* if $p$ sees $b$ and there is a grid containing the partner and the line on $bp$, meeting $A$ only at $p$. Define a witness $q$ similarly using $B$.

**Theorem (Davis).** At most one partner has both $p$ and $q$ as witnesses.

**Proof.** Suppose two partners have both witnesses. Since $p,q$ are nonadjacent, their only common neighbours are $a$ and a single other point $b$. Thus the partners are $S_i=(b,u_i,v_i)$ for $i=1,2$. Put $P=(b,p,p')$ and $Q=(b,q,q')$. The four lines at $b$ are distinct. In particular neither $p$ nor $q$ belongs to either partner, since each sees $a$. Each $S_i$ forms a grid with each of $P,Q$. For example, the grid on $P$ and $S_i$ looks like this. Each dot denotes a different point.

$$
\begin{matrix}
b & u_i & v_i \\
p & \bullet & \bullet \\
p' & \bullet & \bullet
\end{matrix}
$$

There are four such grids, obtained by choosing the partner and the witness. They are in addition to $A$ and $B$.

These four grids give 25 points. The four lines account for $b$ and eight neighbours of $b$. Each grid adds four *far corners*, identified by their two neighbours on its lines at $b$. Those labels are unique by the common-neighbour rule. Between grids meeting only at $b$, the two sets of four far corners are perfectly matched. Indeed each corner must see one point of the other grid, and its two neighbours of $b$ are already known. The only choices here are two permutations of four corners.

The points $a,x,y$ are outside this union. Their respective pairs of neighbours of $b$ are $(p,q),(u_1,u_2),(v_1,v_2)$, none a corner label. Their contacts with the four grids are thus fixed. We now have 28 points.

Append the grid $A$ with rows

$$
(a,x,y),\qquad(p,r,s),\qquad(t,u,v).
$$

It meets each $P,S_i$ grid only at $p$. A shared line there would contain $a$ or give $x$ a second contact besides $u_i$. It is disjoint from both $Q,S_i$ grids. Indeed every point of $A$ off $T$ sees a point of $T$, and the only such contacts in the opposite grid are $q,u_i,v_i$, already excluded. Thus $A$ adds five new points. The same holds for $B$ and their new points are disjoint. This gives the **38 marked points**. There are 61 points outside them.

All remaining edge choices are covered as follows.

* Apply the same matching argument with $p$ as the common point. The far corners of $A$ relative to $p$ are $x,y,u,v$. Their matching to the far corners of each $P,S_i$ grid already specifies the images of $x,y$. This leaves two choices per grid.
* Between $A$ and each disjoint $Q,S_i$ grid there is a perfect matching. The four matches from $a,x,y,p$ go to $q,u_i,v_i,b$. The point $q'$ must have the same preimage in $A$ in both matchings. Choose it among the five new points. Match the remaining four in either grid by a permutation.
* Repeat with the roles of $A,B$ interchanged. No further edges are possible.

This gives $2^2\cdot5\cdot24^2=11,520$ choices per side before filtering. Discard any partial arrangement already exceeding degree 14 or the permitted number of common neighbours. Adding more points or edges cannot repair such an excess.

## The counting rule

Let $C$ be the marked set and $N_C(i)$ the marked neighbours of $i$. Let $k_i$ count the places still available for outside neighbours of $i$, and let $r_{ij}$ count how many outside neighbours $i$ and $j$ must share. Thus

$$
k_i=14-|N_C(i)|,\qquad
r_{ij}=2-\mathbf{1}_{i\sim j}-|N_C(i)\cap N_C(j)|\quad(i\ne j).
$$

An outside point has a set $S$ of marked neighbours. Start with all subsets of $C$ meeting each grid exactly once, subject to two necessary conditions.

1. Any two distinct members $i,j$ of $S$ have $r_{ij}>0$.
2. For every marked $i$, $|N_C(i)\cap S|+\mathbf{1}_{i\in S}\le2$, by counting common neighbours of $i$ and the outside point.

A proposed set of just two points cannot work. To meet all six grids it would have to consist of $p,q$ or of $b$ and one member of $T$. Each of these pairs already has two common neighbours among the marked points.

Fix $i$. Call two requests incompatible if no remaining proposal for an outside neighbour of $i$ can satisfy both. Take any list $D$ of distinct points $j$ with $r_{ij}>0$ such that no remaining set containing $i$ contains two members of $D$. Then

$$
\sum_{j\in D} r_{ij}\le k_i.
$$

Indeed the outside neighbours of $i$ supplying these common neighbours must be disjoint from one request to the next. An excess rejects the arrangement. At equality **delete every set containing $i$ and missing $D$**. All $k_i$ outside neighbours of $i$ must supply a request. This proves by induction that no actual contact set can ever be deleted. The argument even permits repeated copies of a contact set.

## Finite check

Number the four corners of each grid at $b$ in row order, with the $P$ or $Q$ coordinate first and the $S_i$ coordinate second. Direct both matchings from the $P$ side to the $Q$ side. Interchanging the partners swaps the permutations. Interchanging $P,Q$ swaps and inverts them. Interchanging $x,y$ conjugates both by $(0\ 1)(2\ 3)$. These relabellings preserve the attachment domains. Taking the smallest pair in each orbit gives 117 representatives among $24^2$ possibilities.

For each remaining arrangement the checker visits all 38 points in a fixed order. At each it enumerates incompatible lists by adding a point and removing all points that could share a supplier with it. It stops growing a list at equality, rejecting immediately if another incompatible demand can be added. It skips branches whose combined weight cannot reach equality. Deletions take effect at the next point. A sweep through the points is repeated if needed. A complete sweep with no deletion and no contradiction reports a survivor.

| Sweep in which the first excess appeared | Arrangements |
|---|---:|
| 1 | 919,135 |
| 2 | 6 |
| 3 | 2 |
| **Total** | **919,143** |

Every arrangement fails. This proves the theorem. ∎

The sweep count depends on the order. Even the first sweep can use earlier deletions. The table gives the counts for the first checker.

## Why the exclusion matters

Suppose $T$ belongs to exactly two grids. There are three choices of unmatched point and two choices of witness in each grid. A partner's witnesses must lie in different grids, since its unmatched point $b$ is outside each grid on $T$ and has only one neighbour in it. The theorem therefore allows at most $3\cdot2\cdot2=12$ partners with a second witness. This is the step used in [Lemma 9 of the 102 paper](../high-triangles/README.md#r102-dp).

## Reproduction

Run either [the original checker](count.cpp) or [the separate implementation](reproduce.cpp). Each takes no input files and generates the arrangements from scratch. The second implementation was written from the mathematical description without consulting the first program.

For example, on an x86-64 machine supporting POPCNT, use the following commands with Clang or substitute g++ for clang++.

~~~text
clang++ -O3 -std=c++20 -mpopcnt count.cpp -o count
clang++ -O3 -std=c++20 -mpopcnt -pthread reproduce.cpp -o reproduce
./count
./reproduce
~~~

Require exit status zero and the complete counts below. The final number on each summary line is elapsed time and will vary.

~~~text
end 117 919143 22.1917
pass 1 rejected 919135
pass 2 rejected 6
pass 3 rejected 2
~~~

~~~text
pass 1 count 919112
pass 2 count 29
pass 3 count 1
pass 4 count 1
representatives 117 cores 919143 survivors 0 elapsed 20.096
~~~

The first program grows lists in numerical order. The second uses a pivot to find maximal lists and reverses the order of the 38 points on alternate sweeps. Checking maximal lists suffices because all demands in a list are positive. A larger list containing a list that fills every place would already give a contradiction.

The programs have internal time limits of 85 and 215 seconds respectively. A timeout or an incomplete run establishes nothing.

The two implementations were written by separate OpenAI Codex agents. Both calculations were run within the same research project. External peer review remains open.
