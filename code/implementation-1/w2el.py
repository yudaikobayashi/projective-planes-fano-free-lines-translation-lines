# elations with axis l and homologies with axis l, or with centre X/Y, for the zero pair (4,5) of w2; tests the reflection structure
import sys
src=open("w2pair.py").read().split("# orbits of points")[0]
exec(src)
X,Y=4,5;l=inc[X,Y];on=set(L[l]);LS={frozenset(x) for x in L}
def persp(C,ax,A,B): # central collineation centre C axis ax, A->B
    axs=set(L[ax]);g={x:x for x in axs};g[C]=C;m=inc[C,A] if A!=C else None
    def im(A,B,P): return meet[inc[C,P],inc[B,meet[inc[A,P],ax]]] if True else 0
    for P in range(N):
        if P not in g and inc[C,P]!=m: g[P]=im(A,B,P)
    A2=next(P for P in range(N) if P not in axs and P!=C and inc[C,P]!=m)
    for P in L[m]:
        if P not in g: g[P]=im(A2,g[A2],P)
    return g if all(frozenset(g[x] for x in li) in LS for li in L) else None
def group(C,ax):
    A=next(P for P in range(N) if P not in L[ax] and P!=C); m=inc[C,A]
    return 1+sum(1 for B in L[m] if B!=A and B!=C and B not in L[ax] and persp(C,ax,A,B))
print("elations axis l, by centre:",{Z:group(Z,l) for Z in L[l]})
hom=[P for P in range(N) if P not in on]
cnt={}
for P in hom:
    k=group(P,l); cnt[k]=cnt.get(k,0)+1
print("homologies axis l: number of centres by group size",cnt)
for C,D in((X,Y),(Y,X)):
    c={}
    for m in M[D]:
        if m!=l: k=group(C,m); c[k]=c.get(k,0)+1
    print("homologies centre",C,"axis through",D,c)
for C in (X,Y): print("elations centre",C,"other axes",sum(group(C,m)>1 for m in M[C] if m!=l))
# W matrix of the pair is a perfect matching?
S=zero(X,Y); s0=S[0][0]
import collections
r=collections.Counter()
for Z in S:
    for i,s in enumerate(S[Z][:3]):
        w=[(Z2) for Z2 in S for t in S[Z2] if cyc(quo(s,t)).count(2)==12]; r[(Z,tuple(sorted(set(w))))]+=1
print("partner classes of involutive quotients:",dict(r))
