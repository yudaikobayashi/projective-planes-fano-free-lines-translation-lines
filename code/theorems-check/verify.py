# verify.py n planefile dual maxpairs [stride] [stop]   (stop: end the scan as soon as maxpairs UT pairs were checked)
# For ordered pairs (V,Z) on a line l with UT(V;Z): check every step of PROOF.md numerically.
# Output one line per UT pair with the results of each check, then a summary.
import sys, itertools
n = int(sys.argv[1]); N = n*n+n+1
toks = [int(t) for l in open(sys.argv[2]) for t in l.split()]
L = [toks[i*(n+1):(i+1)*(n+1)] for i in range(N)]
M = [[] for _ in range(N)]
for j, l in enumerate(L):
    for x in l: M[x].append(j)
if int(sys.argv[3]): L, M = M, L
maxpairs = int(sys.argv[4]); stride = int(sys.argv[5]) if len(sys.argv) > 5 else 1
inc = {}
for j, l in enumerate(L):
    for a in l:
        for b in l:
            if a != b: inc[a, b] = j
meet = {}
for x in range(N):
    for a in M[x]:
        for b in M[x]:
            if a != b: meet[a, b] = x

def quickUT(l, V, Z):
    # early-exit test of UT(V;Z) in the geometric form
    for c in M[V]:
        if c == l: continue
        for O in L[c]:
            if O == V: continue
            zo = inc[O, Z]
            for P in L[c]:
                if P in (V, O): continue
                row = -1
                for Q in L[zo]:
                    if Q in (Z, O): continue
                    X = meet[inc[P, Q], l]; R = meet[inc[O, X], inc[Q, V]]; r = inc[R, Z]
                    if row < 0: row = r
                    elif row != r: return False
    return True

def elord(l, V):
    # order of E(V,l) computed directly from the plane (independent of the pi's): try to build the elation P -> O
    cols = [c for c in M[V] if c != l]
    m, m2 = cols[0], cols[1]
    P = [x for x in L[m] if x != V][0]; P2 = [x for x in L[m2] if x != V][0]
    def im(A, B, C): return meet[inc[V, C], inc[B, meet[inc[A, C], l]]]
    cnt = 1
    for O in L[m]:
        if O in (V, P): continue
        g = {x: x for x in L[l]}
        for C in range(N):
            if C not in g and inc[V, C] != m: g[C] = im(P, O, C)
        for C in L[m]:
            if C != V: g[C] = im(P2, g[P2], C)
        ok = True
        for j in range(N):
            a = g[L[j][0]]; b = g[L[j][1]]; k = inc[a, b]
            if any(g[x] != a and inc[g[x], a] != k for x in L[j]): ok = False; break
        cnt += ok
    return cnt

def perm_cycles(p):
    seen = [False]*len(p); out = []
    for i in range(len(p)):
        if not seen[i]:
            k = 0; j = i
            while not seen[j]: seen[j] = True; j = p[j]; k += 1
            out.append(k)
    return out

def check(l, V, Z):
    res = {}
    cols = [c for c in M[V] if c != l]; rows = [r for r in M[Z] if r != l]
    ci = {c: i for i, c in enumerate(cols)}; ri = {r: i for i, r in enumerate(rows)}
    Xs = [X for X in L[l] if X not in (V, Z)]
    pt = [[meet[cols[c], rows[r]] for r in range(n)] for c in range(n)]
    # f[X][line] : col -> row ; pi[X][c][x] = tuple(row->row)
    pi = {}
    for X in Xs:
        fl = []
        for Lx in M[X]:
            if Lx == l: continue
            f = [0]*n
            for A in L[Lx]:
                if A != X: f[ci[inc[A, V]]] = ri[inc[A, Z]]
            fl.append(f)
        pX = [[None]*n for _ in range(n)]
        for c in range(n):
            for x in range(n):
                p = [0]*n
                for f in fl: p[f[c]] = f[x]
                pX[c][x] = tuple(p)
        pi[X] = (pX, fl)
    # Lemma 2: S well defined (independent of c,x,X), involution
    S = [[-1]*n for _ in range(n)]  # S[o][p]
    ok = True
    for X in Xs:
        pX = pi[X][0]
        for c in range(n):
            for x in range(n):
                if c == x: continue
                p_ = pX[c][x]
                for p in range(n):
                    o = p_[p]; s = p_[o]
                    if S[o][p] < 0: S[o][p] = s
                    elif S[o][p] != s: ok = False
    for o in range(n): S[o][o] = o
    res['L2_S_welldef'] = ok
    res['L2_involution'] = all(S[o][S[o][p]] == p for o in range(n) for p in range(n))
    fix = [sum(1 for p in range(n) if S[o][p] == p) for o in range(n)]
    res['T3_fixpts'] = (min(fix), max(fix))
    # Lemma 3(c): S_a S_b S_a = S_{S_a b}
    res['L3c_distrib'] = all(all(S[a][S[b][S[a][p]]] == S[S[a][b]][p] for p in range(n)) for a in range(n) for b in range(n))
    # Lemma 3(a): sigma_o is a net automorphism (for two X): image of each X-line lies in one column, image of each column on one X-line
    ok = True
    for X in Xs[:2]:
        pX, fl = pi[X]
        lineof = {}
        for k, f in enumerate(fl):
            for c in range(n): lineof[c, f[c]] = k
        for o in range(0, n, max(1, n//5)):
            def sig(c, p):
                k = lineof[c, p]; x = fl[k].index(o); return (x, S[o][p])
            for c in range(n):
                if len({lineof[sig(c, p)] for p in range(n)}) != 1: ok = False
            for f in fl:
                if len({sig(c, f[c])[0] for c in range(n)}) != 1: ok = False
    res['L3a_reflection_autom'] = ok
    # Lemma 4: geodesics, periods divide n, S_{x_a}(x_b)=x_{2a-b}; column permutation rho^C has all cycles of length m
    periods = {}; ok_idx = True; ok_colcyc = True
    X0 = Xs[0]; pX0, fl0 = pi[X0]
    lineof0 = {}
    for k, f in enumerate(fl0):
        for c in range(n): lineof0[c, f[c]] = k
    for p in range(n):
        for o in range(n):
            if p == o: continue
            g = [p, o]
            while True:
                nx = S[g[-1]][g[-2]]
                if nx == p or len(g) > n: break
                g.append(nx)
            m = len(g)
            if S[g[0]][g[-1]] != g[1 % m]: ok_idx = False
            periods[m] = periods.get(m, 0) + 1
            if p < 3:
                for a in range(m):
                    for b in range(m):
                        if S[g[a]][g[b]] != g[(2*a-b) % m]: ok_idx = False
                # (sigma_o sigma_p)^C : c -> column where the X0-line through (c,p) meets row o
                rc = [fl0[lineof0[c, p]].index(o) for c in range(n)]
                if set(perm_cycles(rc)) != {m}: ok_colcyc = False
    res['T1_periods'] = dict(sorted(periods.items()))
    res['T1_periods_divide_n'] = all(n % m == 0 for m in periods)
    res['L4b_index_rule'] = ok_idx
    res['L4c_colperm_cycles_eq_m'] = ok_colcyc
    # Lemma 4(d) / (star): cycle types of the pi's
    allpi = set(); cyc = {}
    for X in Xs:
        pX = pi[X][0]
        for c in range(n):
            for x in range(n):
                if c != x: allpi.add(pX[c][x])
    for p_ in allpi:
        t = tuple(sorted(perm_cycles(list(p_)))); cyc[t] = cyc.get(t, 0) + 1
    res['num_distinct_pi'] = len(allpi)
    res['pi_cycle_types'] = {''.join(str(k)+',' for k in sorted(set(t))): v for t, v in cyc.items()}
    res['T3b_no_2cycles'] = all(all(p_[p_[i]] != i for i in range(n)) for p_ in allpi)
    # conclusion: <Pi_all> regular  <=> Pi_all u {1} has n elements and is closed
    G = allpi | {tuple(range(n))}
    closed = len(G) == n and all(tuple(a[b[i]] for i in range(n)) in G for a in G for b in G)
    res['CONCL_Pi_regular_group'] = closed
    if closed:
        res['CONCL_abelian'] = all(tuple(a[b[i]] for i in range(n)) == tuple(b[a[i]] for i in range(n)) for a in G for b in G)
    res['elord_direct'] = elord(l, V)
    # Theorem 4 steps (n = p^2, all periods p)
    ps = [q for q in range(2, n) if q*q == n]
    if ps and set(periods) == {ps[0]}:
        p0 = ps[0]
        line = {}
        ok = True
        for p in range(n):
            for o in range(n):
                if p == o: continue
                g = [p, o]
                while True:
                    nx = S[g[-1]][g[-2]]
                    if nx == p: break
                    g.append(nx)
                line[p, o] = frozenset(g)
        lines = set(line.values())
        res['T4s2_num_lines'] = (len(lines), n + p0)      # affine plane of order p has p^2+p lines
        res['T4s2_two_points_one_line'] = all(line[a, b] == line[b, a] for (a, b) in line) and all(sum(1 for Ln in lines if a in Ln and b in Ln) == 1 for a in range(0, n, 3) for b in range(n) if a != b)
        # S_a S_b fixed point free for a != b ; translations T = {S_a S_0}: n elements, group, contains all pi
        T = {tuple(S[a][S[0][x]] for x in range(n)) for a in range(n)}
        res['T4s3_SaSb_fpf'] = all(all(S[a][S[b][x]] != x for x in range(n)) for a in range(n) for b in range(n) if a != b)
        res['T4s3_T_is_group_of_order_n'] = len(T) == n and all(tuple(a[b[i]] for i in range(n)) in T for a in T for b in T)
        res['T4s4_cycles_are_lines'] = all(frozenset((i, p_[i], p_[p_[i]])) <= line[i, p_[i]] and line[i, p_[i]] == line[p_[i], p_[p_[i]]] for p_ in allpi for i in range(n))
        res['T4s7_all_pi_in_T'] = allpi <= T
        # step 5: Gamma_0 for X0: generated by sigma_a sigma_0 acting on (cols, rows); |K|
        gens = []
        for a in range(1, n):
            colp = tuple(fl0[lineof0[c, 0]].index(a) for c in range(n))
            rowp = tuple(S[a][S[0][x]] for x in range(n))
            gens.append((colp, rowp))
        idt = (tuple(range(n)), tuple(range(n)))
        grp = {idt}; frontier = [idt]
        while frontier and len(grp) <= n*n*n:
            new = []
            for g in frontier:
                for h in gens:
                    k = (tuple(h[0][g[0][i]] for i in range(n)), tuple(h[1][g[1][i]] for i in range(n)))
                    if k not in grp: grp.add(k); new.append(k)
            frontier = new
        K = sum(1 for g in grp if g[1] == idt[1])
        res['T4s5_|Gamma0|,|K|'] = (len(grp), K)
    return res

found = 0; tested = 0; summary = {}
stop = len(sys.argv) > 6
for l in range(0, N, stride):
    if stop and found >= maxpairs: break
    for V in L[l]:
        for Z in L[l]:
            if V == Z or (stop and found >= maxpairs): continue
            tested += 1
            if not quickUT(l, V, Z): continue
            found += 1
            if found <= maxpairs:
                r = check(l, V, Z)
                print("UT pair l=%d V=%d Z=%d :" % (l, V, Z), r, flush=True)
                for k, v in r.items(): summary.setdefault(k, set()).add(str(v))
print("tested ordered pairs:", tested, " UT pairs found:", found, " fully checked:", min(found, maxpairs))
for k, v in summary.items(): print("  ", k, ":", sorted(v))
