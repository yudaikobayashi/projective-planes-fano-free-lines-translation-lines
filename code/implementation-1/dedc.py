import re
# number of planes (up to duality) used in the rank computation and exact rank over a large prime
R=[l for f in("res25.txt","a6res.txt") for l in open(f) if " ck " in l]
C=[list(map(int,l.split(" ck ")[1].split())) for l in R if not l.split()[0].endswith("Dual") and l.split()[0]!="s1"]
p=2**61-1;M=[[(a-b)%p for a,b in zip(r,C[0])] for r in C[1:]];r=0
for c in range(24):
    s=next((i for i in range(r,len(M)) if M[i][c]),None)
    if s is None: continue
    M[r],M[s]=M[s],M[r];iv=pow(M[r][c],-1,p)
    for i in range(r+1,len(M)):
        f=M[i][c]*iv%p
        if f: M[i]=[(x-f*y)%p for x,y in zip(M[i],M[r])]
    r+=1
print(len(C),"planes, affine rank",r)
