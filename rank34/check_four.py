"""Independent A30 necessary-graph audit; no producer inputs or imports.

Generate stabilizer orbits by closure under ALL nonisotropic reflections in
v-perpendicular. Each generator fixes v and preserves the exact bilinear
form. Search all resulting second-vertex orbits; transitivity is not assumed.
Use a direct parent timeout35s in addition to cooperative20CPU/30wall.
"""
import itertools
import json
import time

START = time.perf_counter()
CPU = time.process_time()
NODES = 0
REPORT = {'checks': [], 'status': 'INCOMPLETE'}


def guard():
    global NODES
    NODES += 1
    if time.process_time()-CPU > 20 or time.perf_counter()-START > 30:
        raise TimeoutError('20CPU/30wall limit')


def dot(x, y, d):
    return (sum(x[i]*y[i] for i in range(3)) + d*x[3]*y[3]) % 7


def reflect(x, w, d):
    c = 2*dot(x,w,d)*pow(dot(w,w,d),-1,7) % 7
    return tuple((x[i]-c*w[i]) % 7 for i in range(4))


def exists_clique(vertices, adjacency, target):
    # Static induced-degree ordering is purely a permutation.
    vs = sorted(vertices, key=lambda x:(len(adjacency[x].intersection(vertices)),x))
    masks = [sum(1<<j for j,y in enumerate(vs) if y in adjacency[x]) for x in vs]

    def visit(candidates, need):
        guard()
        if need == 0:
            return []
        if candidates.bit_count() < need:
            return None
        order, colours = [], []
        left, colour = candidates, 0
        while left:
            colour += 1
            avail = left
            while avail:
                bit = avail & -avail
                i = bit.bit_length()-1
                order.append(i)
                colours.append(colour)
                left ^= bit
                avail &= ~bit
                avail &= ~masks[i]
        for i,c in reversed(list(zip(order,colours))):
            if c < need:
                return None
            found = visit(candidates & masks[i], need-1)
            if found is not None:
                return [i]+found
            candidates &= ~(1<<i)
        return None

    found = visit((1<<len(vs))-1,target)
    return None if found is None else [vs[i] for i in found]


def check(d, allowed, forbidden_size):
    allv = list(itertools.product(range(7),repeat=4))
    sphere = [x for x in allv if dot(x,x,d)==4]
    index = {x:i for i,x in enumerate(sphere)}
    adjacency = [{j for j,y in enumerate(sphere) if i!=j and dot(x,y,d) in allowed}
                 for i,x in enumerate(sphere)]
    v = sphere[0]
    basis = [tuple(int(i==j) for i in range(4)) for j in range(4)]
    # Certify first-vertex transitivity directly by each reflection formula.
    for x in sphere:
        guard()
        minus = tuple((x[i]-v[i])%7 for i in range(4))
        plus = tuple((x[i]+v[i])%7 for i in range(4))
        if x == v:
            continue
        w, sign = (minus,1) if dot(minus,minus,d) else (plus,-1)
        assert dot(w,w,d)
        transformed = [tuple(sign*z%7 for z in reflect(e,w,d)) for e in basis]
        assert all(dot(transformed[i],transformed[j],d)==dot(basis[i],basis[j],d)
                   for i in range(4) for j in range(4))
        assert tuple(sign*z%7 for z in reflect(x,w,d)) == v
    # One representative per perpendicular projective anisotropic line suffices.
    roots = set()
    for w in allv:
        if dot(w,v,d)==0 and dot(w,w,d)!=0:
            z = pow(next(a for a in w if a),-1,7)
            roots.add(tuple(a*z%7 for a in w))
    neighbours = adjacency[0]
    permutations = []
    for w in sorted(roots):
        guard()
        assert reflect(v,w,d)==v
        images = [reflect(e,w,d) for e in basis]
        assert all(dot(images[i],images[j],d)==dot(basis[i],basis[j],d)
                   for i in range(4) for j in range(4))
        perm = {i:index[reflect(sphere[i],w,d)] for i in neighbours}
        assert set(perm.values())==neighbours
        permutations.append(perm)
    left = set(neighbours)
    orbits = []
    while left:
        seed = min(left)
        orbit, stack = {seed}, [seed]
        while stack:
            guard()
            x = stack.pop()
            for perm in permutations:
                y = perm[x]
                if y not in orbit:
                    orbit.add(y)
                    stack.append(y)
        assert orbit <= left
        left.difference_update(orbit)
        common = neighbours.intersection(adjacency[seed])
        found = exists_clique(common, adjacency, forbidden_size-2)
        record = {'representative':sphere[seed], 'orbit_size':len(orbit),
                  'dot':dot(v,sphere[seed],d), 'common_size':len(common),
                  'forbidden_common_clique':forbidden_size-2, 'found':found}
        orbits.append(record)
        if found is not None:
            raise AssertionError(('counterexample',d,allowed,record))
    assert sum(o['orbit_size'] for o in orbits)==len(neighbours)
    return {'d':d,'allowed':sorted(allowed),'sphere_size':len(sphere),
            'fixed_vertex':v,'fixed_degree':len(neighbours),
            'stabilizer_reflections':len(roots),'second_orbits':orbits,
            'upper_bound':forbidden_size-1,'status':'COMPLETE'}


try:
    for args in ((1,{0,1,2},12),(1,{0,1,2,3},14),
                 (3,{0,1,2},9),(3,{0,1,2,3},21)):
        REPORT['checks'].append(check(*args))
    items = [(l-int((l+1)%7==0),l*(l+1)) for l in range(1,30)]
    items += [(l,2*l*(l-1)) for l in range(4,16)]
    dp = [0]*35
    for c in range(1,35):
        dp[c] = max([0]+[value+dp[c-cost] for cost,value in items if cost<=c])
    assert dp[34]==912
    REPORT.update(component_cap=dp[34], component_table=dp,
                  trace_bounds=[84*89-54*11-26*13,84*89-54*8-26*20],
                  trace_required=7*30*31,status='PASS')
except (TimeoutError,AssertionError) as e:
    REPORT['failure'] = str(e)
finally:
    REPORT.update(nodes=NODES,cpu_seconds=time.process_time()-CPU,
                  wall_seconds=time.perf_counter()-START)
    print(json.dumps(REPORT,sort_keys=True))
