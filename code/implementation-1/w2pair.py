# the zero pair {X,Y} of a plane: is S = {perspectivities X-lines -> Y-lines} a coset of a group? types of the 24 nets; collineation group on it
import sys,itertools,collections
n=25;N=651;nm=sys.argv[1]
a=list(map(int,open(f"data/o25/{nm}").read().split()));row=[a[i*26:i*26+26] for i in range(N)]
L=[[] for _ in range(N)]   # lines of the plane = columns
for p,r in enumerate(row):
    for j in r:L[j].append(p)
M=row; inc={}
for j in range(N):
    for x in L[j]:
        for y in L[j]:
            if x!=y: inc[x,y]=j
meet={}
for x in range(N):
    for i in M[x]:
        for j in M[x]:
            if i!=j: meet[i,j]=x
def zero(X,Y,first_only=True):
    l=inc[X,Y]; nets={}
    xl=[j for j in M[X] if j!=l]; yl=[j for j in M[Y] if j!=l]; yi={j:i for i,j in enumerate(yl)}
    S={}
    for Z in L[l]:
        if Z in(X,Y):continue
        S[Z]=[tuple(yi[inc[Y,meet[j,s]]] for j in xl) for s in M[Z] if s!=l]
    return S
def cyc(p):
    seen=set();c=[]
    for i in range(len(p)):
        if i not in seen:
            k=0;x=i
            while x not in seen: seen.add(x);x=p[x];k+=1
            c.append(k)
    return tuple(sorted(c))
def quo(s,t): # s^-1 t on x-lines
    inv=[0]*n
    for i,v in enumerate(s): inv[v]=i
    return tuple(inv[t[i]] for i in range(n))
g=list(map(int,open(f"data/g25/{nm}").read().split()));G=[g[i:i+2*N] for i in range(0,len(g),2*N)]
def isz(X,Y):
    S=zero(X,Y)
    return all(2 not in cyc(quo(s,t)) for Z in S for s,t in itertools.combinations(S[Z],2))
# orbits of points (points are rows 0..N-1), find candidates on small orbits
orb={};
for x in range(N):
    if x in orb: continue
    st=[x];orb[x]=x
    while st:
        y=st.pop()
        for h in G:
            z=h[y]
            if z not in orb: orb[z]=x;st.append(z)
c=collections.Counter(orb.values());print("point orbits",dict(c))
small=[x for x in range(N) if c[orb[x]]<=30]
for X,Y in itertools.combinations(small,2):
    if not isz(X,Y): continue
    S=zero(X,Y);print("zero pair",X,Y,"orbits",c[orb[X]],c[orb[Y]])
    allS=[s for Z in S for s in S[Z]];s0=allS[0];T={quo(s0,s) for s in allS}
    cl=sum(tuple(b[i] for i in a) in T for a in T for b in list(T)[:60]);print("|S|",len(T),"closure",cl,"of",len(T)*60)
    par=collections.Counter(cyc(quo(s,t)) for Z in S for s,t in itertools.combinations(S[Z],2));print("parallel quotients",par.most_common(12))
    print("all quotients from s0",collections.Counter(cyc(t) for t in T).most_common(12))
    for Z in S:
        U={quo(S[Z][0],s) for s in S[Z]};print(Z,c[orb[Z]],"group" if all(tuple(b[i] for i in a) in U for a in U for b in U) else "not",end="; ")
    print();break
