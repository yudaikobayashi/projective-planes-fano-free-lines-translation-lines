import re
ok={l.strip() for l in open("data/l25.txt")}; s27={"desarg","twisted","fig"}
def load(fs):
    R={}
    for f in fs:
        for l in open(f):
            t=l.split()
            if len(t)>8: R[t[0]]=l
    return R
g=lambda l,k:int(re.search(r"\b"+k+r" (-?\d+)",l)[1])
for n in(25,27):
    e=(["a6%s.txt"] if n==25 else [])
    P=load([f"pair{n}.txt"]+[x%"pair" for x in e]);I=load([f"inv{n}.txt"]+[x%"inv" for x in e]);R=load([f"res{n}.txt"]+[x%"res" for x in e])
    K=[k for k in P if k not in("s1","desarg","s1Dual","desargDual") and (k in ok if n==25 else not(k.endswith("Dual") and k[:-4] in s27))]
    print(n,"nonDes planes",len(K),"in res",sum(k in R for k in K),{q:sum(g(I[k],q) for k in K) for q in("N2","group","nongroup","rho2_no_isotope","rho2_all_isotopes_some_conj","zerolines")},
     "zeropoints",sum(g(P[k],"zeropoints") for k in K),"no zero pair",sum(g(P[k],"zeropairs")==0 for k in K),"planes unexplained",sum(g(P[k],"UNEXPLAINED")>0 for k in K),
     "ng planes",sum(g(I[k],"nongroup")>0 for k in K),"V0=0 planes","".join(str(sum("V0=0" in R[k] for k in K))), "min Fano",min(g(R[k],"fano") for k in K),"all F%7=0",all(g(R[k],"rem")==0 for k in K),"control",sum(g(I[k],"group_control_bad") for k in K))
    print([k for k in R if g(R[k],"N2")!=g(I[k],"N2") or g(R[k],"group")!=g(I[k],"group")])
