"""Exact verifier for At least 1,602 pairs of triangles with two joining edges.
Run python verify.py (Python 3.10+). Only marks.json is needed.
A graph is a tuple of neighbour masks, bit 0 for the first vertex.
Coefficients multiply labelled induced embeddings until final conversion.
"""
from pathlib import Path

from fractions import Fraction as Q
from itertools import combinations
from functools import cache
from collections import defaultdict
import json,hashlib
@cache
def canon(a):
    # Lexicographic certificate within ordered degree buckets.
    n=len(a)
    classes=defaultdict(list)
    for i,x in enumerate(a):
        classes[x.bit_count()].append(i)
    def walk(rest,prefix):
        if not rest: return (),1
        scores={v:sum((a[v]>>p&1)<<i for i,p in enumerate(prefix)) for v in rest[0]}
        best=min(scores.values())
        tails=defaultdict(int)
        for v in rest[0]:
            if scores[v]!=best: continue
            if any(u<v and (a[u]^a[v])&~((1<<u)|(1<<v))==0 for u in rest[0]): continue
            copies=sum((a[u]^a[v])&~((1<<u)|(1<<v))==0 for u in rest[0])
            left=[u for u in rest[0] if u!=v]
            q,t=walk(([left] if left else [])+rest[1:],prefix+[v])
            tails[q]+=copies*t
        q=min(tails)
        return (best,)+q,tails[q]
    return walk([classes[k] for k in sorted(classes)],[])

def quota(a,i,j):
    return 2-(a[i]>>j&1)-(a[i]&a[j]).bit_count()
def valid(a):
    return all(quota(a,i,j)>=0 for i,j in combinations(range(len(a)),2))
def extensions(a,m):
    n=len(a)
    for s in range(1<<n):
        if s&m!=m: continue
        b=tuple(x|((s>>i&1)<<n) for i,x in enumerate(a))+(s,)
        if valid(b): yield b

def factor(a,m):
    v=[i for i in range(len(a)) if m>>i&1]
    if not v: return 99-len(a)
    if len(v)==1: return 14-a[v[0]].bit_count()
    return quota(a,*v)


if not __debug__:
    raise SystemExit("Run without -O, assertions required")
raw = Path(__file__).with_name("marks.json").read_bytes()
assert hashlib.sha256(raw).hexdigest()=="ab311d801a0267af4b0eb92292cf98d5ef8a08d88ca95f0d02813ff7ee2157de"
weights = {}
for row,m,w in json.loads(raw):
    g = tuple(row)
    n = len(g)
    assert 6 <= n <= 8 and 0 <= m < (1<<n) and m.bit_count() <= 2
    for i,mask in enumerate(g):
        assert 0 <= mask < (1<<n) and not mask>>i&1
        assert all((mask>>j&1)==(g[j]>>i&1) for j in range(n))
    assert valid(g) and (g,m) not in weights
    weights[g,m] = Q(w)
assert [sum(len(g)==k for g,m in weights) for k in (6,7,8)] == [198,858,1353]

coeff=defaultdict(Q)
graphs={}
def add(g,w):
    k=canon(g)[0]
    graphs[k]=g
    coeff[k]+=w
for (g,m),w in weights.items():
    if not w: continue
    add(g,-w*factor(g,m))
    for h in extensions(g,m): add(h,w)

def graph(n,pred):
    return tuple(sum(1<<j for j in range(n) if j!=i and pred(i,j)) for i in range(n))
P=graph(6,lambda i,j:i//3==j//3 or i%3==j%3)
R=graph(9,lambda i,j:i//3==j//3 or i%3==j%3)
D=(30,1+4+32,1+2+64,1+16+32,1+8+64,2+8+64,4+16+32)
star=(510,)+(1,)*8
C=graph(6,lambda i,j:(i-j)%6 in (1,5))

@cache
def small(g):
    if not g: return 1,0
    if canon(g)[0]==canon(P)[0]: return 0,canon(P)[1]
    # Move a low degree vertex to last place, extend with its exact neighbours or more.
    v=min(range(len(g)),key=lambda i:g[i].bit_count())
    assert g[v].bit_count()<=2
    left=[i for i in range(len(g)) if i!=v]
    a=graph(len(left),lambda i,j:g[left[i]]>>left[j]&1)
    m=sum(1<<i for i,j in enumerate(left) if g[v]>>j&1)
    x,y=small(a)
    f=factor(a,m)
    x*=f
    y*=f
    for h in extensions(a,m):
        if h[-1]!=m:
            u,w=small(h)
            x-=u
            y-=w
    return x,y
x=y=0
other=[]
for k,w in coeff.items():
    if not w: continue
    g=graphs[k]
    if len(g)<=6:
        u,v=small(g)
        x+=u*w
        y+=v*w
    elif k not in [canon(t)[0] for t in (R,D,star)]:
        other.append(w*canon(g)[1])
print('constant, P',x,y)
print('R,D,star',*[coeff[canon(t)[0]]*canon(t)[1] for t in (R,D,star)])
print('other',sorted(other))
print('induced hexagon',*[Q(k,canon(C)[1]) for k in small(C)])

assert (x,y)==(-37255680,40320)
assert [coeff[canon(t)[0]]*canon(t)[1] for t in (R,D,star)]==[53760,6720,Q(-69440,3)]
assert sorted(other)==[480,640,640,800,1120,2240,2240,4480,5760]
assert tuple(Q(k,canon(C)[1]) for k in small(C))==(213444,-3)
# Check the motif used in the discussion of equality.
one_tip = tuple(mask ^ sum(1<<j for j in range(9)
    if (min(i,j),max(i,j)) in {(6,7),(6,8)}) for i,mask in enumerate(R))
assert coeff[canon(one_tip)[0]]*canon(one_tip)[1]==4480
print("Residual labelled graphs as canonical backward masks, and unlabelled coefficients")
for k,w in sorted(coeff.items()):
    if w and len(k)>6 and k not in [canon(t)[0] for t in (R,D,star)]:
        assert len(k)==9
        print(k, w*canon(graphs[k])[1])
print("PASS")
