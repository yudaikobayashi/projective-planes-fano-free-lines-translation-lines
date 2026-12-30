# 位数9の4平面を自前で構成. python -I mk9.py outdir
import sys,itertools
out=sys.argv[1]
F=[(a,b) for a in range(3) for b in range(3)] # a+bi, i^2=-1
ix={x:i for i,x in enumerate(F)}
add=[[ix[((a+c)%3,(b+d)%3)] for c,d in F] for a,b in F]
mul=[[ix[((a*c-b*d)%3,(a*d+b*c)%3)] for c,d in F] for a,b in F]
neg=[ix[((-a)%3,(-b)%3)] for a,b in F]
real={ix[(a,0)] for a in range(3)}
one=ix[(1,0)]; two=ix[(2,0)]
def save(name,lines):
    assert len(lines)==91 and all(len(set(l))==10 for l in lines)
    assert len({(p,q) for l in lines for p in l for q in l if p!=q})==91*90
    open(out+'/'+name,'w').write('\n'.join(' '.join(map(str,l)) for l in lines)+'\n')
def dual(L):
    return [[j for j,l in enumerate(L) if p in l] for p in range(91)]
def affine(L81): # 平行類から無限遠直線を付ける
    S=[frozenset(l) for l in L81]; classes=[]
    for l in S:
        for c in classes:
            if all(not(l&m) for m in c): c.append(l);break
        else: classes.append([l])
    assert len(classes)==10 and all(len(c)==9 for c in classes)
    return [sorted(l)+[81+i] for i,c in enumerate(classes) for l in c]+[list(range(81,91))]
pt=lambda x,y:9*x+y
AG=[[pt(x,add[mul[m][x]][b]) for x in range(9)] for m in range(9) for b in range(9)]+[[pt(c,y) for y in range(9)] for c in range(9)]
save('desarg',affine(AG))
# Hall: derivation. 傾きが F3∪{∞} の直線を Baer 部分平面 {(a u + b, a v + c): u,v in F3} に置換
keep=[l for i,l in enumerate(AG[:81]) if i//9 not in real]
baer={frozenset(pt(add[mul[a][u]][b],add[mul[a][v]][c]) for u in real for v in real) for a in range(9) if a!=ix[(0,0)] for b in range(9) for c in range(9)}
assert len(baer)==36
H=affine(keep+[sorted(b) for b in baer]); save('hall',H); save('dhall',dual(H))
# Hughes: 右 nearfield a∘b = a*b (b が平方) , a^3*b (b が非平方)  -> (a+b)∘c=a∘c+b∘c
sq={mul[a][a] for a in range(9)}
fro=[mul[a][mul[a][a]] for a in range(9)]
nm=[[mul[a][b] if b in sq else mul[fro[a]][b] for b in range(9)] for a in range(9)]
z=ix[(0,0)]
for a,b,c in itertools.product(range(9),repeat=3):
    assert nm[nm[a][b]][c]==nm[a][nm[b][c]] and nm[add[a][b]][c]==add[nm[a][c]][nm[b][c]]
V=[v for v in itertools.product(range(9),repeat=3) if v!=(z,z,z)]
# 点 = {(x∘k,y∘k,z∘k)}: 右倍。 F3 行列は右/左とも加法的に作用
cls={};n=0
for v in V:
    if v in cls: continue
    for k in range(9):
        if k!=z: cls[tuple(nm[x][k] for x in v)]=n
    n+=1
assert n==91
r=[z,one,two]
def lin(M,v):
    o=[]
    for row in M:
        s=z
        for c,x in zip(row,v): s=add[s][nm[x][r[c]]]
        o.append(s)
    return tuple(o)
def order(M):
    I=[[1,0,0],[0,1,0],[0,0,1]];P=M;k=1
    while P!=I:
        P=[[sum(P[i][t]*M[t][j] for t in range(3))%3 for j in range(3)] for i in range(3)];k+=1
        if k>30: return 0
    return k
for e in itertools.product(range(3),repeat=3):
    M=[[0,1,0],[0,0,1],list(e)]
    if e[0] and order(M)==13: break
L=[]
for t in [one]+[x for x in range(9) if x not in real]:
    base=[v for v in V if add[add[v[0]][nm[t][v[1]]]][v[2]]==z]
    cur=base
    for i in range(13):
        L.append(sorted({cls[v] for v in cur})); cur=[lin(M,v) for v in cur]
save('hughes',L)
