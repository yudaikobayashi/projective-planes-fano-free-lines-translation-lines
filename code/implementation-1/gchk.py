import sys,collections
n=int(sys.argv[1]);N=n*n+n+1
for nm in sys.argv[4:]:
    a=list(map(int,open(f"{sys.argv[2]}/{nm}").read().split()));g=list(map(int,open(f"{sys.argv[3]}/{nm}").read().split()))
    L=[frozenset(a[i*(n+1):(i+1)*(n+1)]) for i in range(N)];S={l:i for i,l in enumerate(L)}
    for k in range(len(g)//(2*N)):
        h=g[2*N*k:2*N*(k+1)]
        res=[]
        res.append(sorted(h)==list(range(2*N)))
        res.append(min(h),)
        P=h[:N];res.append(max(P)<N)
        if max(P)<N: res.append(sum(frozenset(P[x] for x in l) in S for l in L)); res.append(sum(frozenset(P[x] for x in l)==L[h[N+j]-N] for j,l in enumerate(L)))
        Q=[x-N for x in h[N:]]
        if min(Q)>=0: res.append(sum(frozenset(Q[x] for x in l) in S for l in L))
        print(nm,k,res)
