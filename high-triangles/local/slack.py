"""Which local diagrams can give a negative contribution in Appendix A?"""
from itertools import combinations,permutations,product
from collections import Counter
import time
start=time.process_time()
V=tuple(range(7))
E=tuple(combinations(V,2))
def degrees(F):
    d=[0]*7
    for i,j in F:
        d[i]+=1
        d[j]+=1
    return d
def canon(F,d):
    groups=[tuple(i for i in V if d[i]==k) for k in sorted(set(d))]
    def image(p):
        return tuple(sorted((min(p[x],p[y]),max(p[x],p[y])) for x,y in F))
    return min(image(sum(t,())) for t in product(*(permutations(g) for g in groups)))
def diagrams():
    for e in range(10,13):
        seen=set()
        for n,F in enumerate(combinations(E,e)):
            if not n%8192 and time.process_time()-start>25:raise TimeoutError()
            d=degrees(F)
            if d!=sorted(d) or 5 in d or d.count(6)>1:continue
            if (e-11)**2-1-d.count(1)+2*d.count(6)>=0:continue
            f=canon(F,d)
            if f in seen:continue
            seen.add(f)
            yield e,f
def patterns(F):
    for x,y in F:
        missing=[(i,j) for i,j in E if x not in (i,j) and y not in (i,j) and (i,j) not in F]
        d=degrees(missing)
        # Of the six four-edge shapes, star and cycle are not tested.
        if len(missing)<=3 or (len(missing)==4 and max(d)<4 and 1 in d):
            yield len(missing),''.join(map(str,sorted(d)[2:]))
if __name__=='__main__':
    expected=set('04 14 23 25 26 35 36 45 46 56;13 24 25 26 34 35 36 45 46 56;06 16 24 25 26 34 35 36 45 46 56;12 13 14 25 26 34 35 36 45 46 56;12 13 24 25 26 34 35 36 45 46 56;13 14 15 23 24 26 35 36 45 46 56'.split(';'))
    hist=Counter()
    outside=set()
    for e,F in diagrams():
        p=min(patterns(F),default=None)
        hist[e,bool(p)]+=1
        if not p:
            outside.add(' '.join(str(i)+str(j) for i,j in F))
    print(sorted(hist.items()),sorted(outside),time.process_time()-start)
    if outside!=expected:raise ValueError('exception list changed')
