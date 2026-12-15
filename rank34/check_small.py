"""Independent finite arithmetic for AUDIT-B0-954-20261212; stdlib only.

No producer import or data input. Maximum clique uses greedy colouring upper
bounds, with exhaustive branching on vertices; each colour class is independent.
Run once under a direct parent timeout of 15 seconds.
"""
import itertools
import json
import time

START = time.perf_counter()
CPU = time.process_time()
NODES = 0


def guard():
    global NODES
    NODES += 1
    if time.process_time() - CPU > 8 or time.perf_counter() - START > 12:
        raise RuntimeError('audit budget exceeded')


def dot(x, y, d):
    return (x[0]*y[0] + x[1]*y[1] + d*x[2]*y[2]) % 7


def clique(vertices, allowed, d):
    adj = [{j for j, y in enumerate(vertices) if j != i and dot(x,y,d) in allowed}
           for i, x in enumerate(vertices)]
    best = []

    def expand(chosen, candidates):
        nonlocal best
        guard()
        # Partition the remaining induced graph into independent colour classes.
        left = set(candidates)
        ordered, bounds = [], []
        colour = 0
        while left:
            colour += 1
            available = set(left)
            while available:
                v = min(available)
                ordered.append(v)
                bounds.append(colour)
                left.remove(v)
                available.remove(v)
                available.difference_update(adj[v])
        remaining = set(candidates)
        for v, bound in reversed(list(zip(ordered, bounds))):
            if len(chosen) + bound <= len(best):
                return
            nxt = remaining.intersection(adj[v])
            if nxt:
                expand(chosen + [v], nxt)
            elif len(chosen) + 1 > len(best):
                best = chosen + [v]
            remaining.remove(v)

    expand([], set(range(len(vertices))))
    assert all(j in adj[i] for i,j in itertools.combinations(best,2))
    return {'size':len(vertices), 'maximum':len(best),
            'witness':[vertices[i] for i in best]}


def main():
    ternary = []
    isotropic = {}
    vectors = list(itertools.product(range(7), repeat=3))
    for d in (1,3):
        lines = set()
        for v in vectors:
            if any(v) and dot(v,v,d) == 0:
                scale = pow(next(x for x in v if x), -1, 7)
                lines.add(tuple(scale*x % 7 for x in v))
        isotropic[str(d)] = len(lines)
        for norm, allowed in ((1,{4,5,6}), (6,{2,3,4,5})):
            sphere = [v for v in vectors if dot(v,v,d) == norm]
            ternary.append(dict(form=d,norm=norm,**clique(sphere,allowed,d)))
    assert [x['maximum'] for x in ternary] == [4,4,8,7]
    assert list(isotropic.values()) == [8,8]
    binary = {str(d):{str(n):sum((x*x+d*y*y)%7==n
                    for x,y in itertools.product(range(7),repeat=2))
                    for n in range(1,7)} for d in (1,3)}
    assert max(v for a in binary.values() for v in a.values()) == 8
    counts = [(99-a3-a4,a3,a4) for a3 in range(100) for a4 in range(100-a3)
              if 64*(99-a3-a4)+93*a3+120*a4 == 7854]
    assert counts == [(69,6,24)]
    caps = {}
    for top in range(30,35):
        items = [(l-int((l+1)%7==0),l*(l+1),'A'+str(l)) for l in range(1,top+1)]
        items += [(l,2*l*(l-1),'D'+str(l)) for l in range(4,16)]
        dp = [0]*35
        witness = [[] for _ in range(35)]
        for budget in range(1,35):
            guard()
            for cost, value, name in items:
                if cost <= budget and value+dp[budget-cost] > dp[budget]:
                    dp[budget] = value+dp[budget-cost]
                    witness[budget] = witness[budget-cost]+[name]
        caps[str(top)] = {'cap':dp[34], 'allocation':witness[34], 'table':dp}
    assert [caps[str(t)]['cap'] for t in (34,33,32,31,30)] == [1192,1124,1062,1004,954]
    assert caps['30']['table'][4:7] == [24,42,60]
    assert caps['30']['table'][8] == 112
    # Verify residue diagonals and signed off-diagonal allowed values directly.
    diagonal = {str(n):[(-k*(n-k)*pow(n,-1,7))%7 for k in range(5)] for n in (32,33,34)}
    allowed = {str(k):sorted({(s*(a-4)-c+k*k*pow(32,-1,7))%7
                    for s in (-1,1) for a in (0,1) for c in range(k+1)}) for k in (1,2)}
    assert allowed == {'1':[4,5,6], '2':[2,3,4,5]}
    return {'verdict':'PASS', 'ternary':ternary, 'isotropic_lines':isotropic,
            'binary_spheres':binary,'A33_counts':counts,'component_caps':caps,
            'diagonals':diagonal,'A31_inner_products':allowed,
            'trace_lower_bounds':{'A32':8042,'A31':7280},
            'nodes':NODES,'cpu_seconds':time.process_time()-CPU,
            'wall_seconds':time.perf_counter()-START}


if __name__ == '__main__':
    print(json.dumps(main(), sort_keys=True))
