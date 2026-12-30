import re,collections
def load(f): 
    R={}
    for l in open(f):
        t=l.split()
        if t and len(t)>3 and t[1]!="ERR": R[t[0]]=l
    return R
for n in(25,27):
    P=load(f"pair{n}.txt");I=load(f"inv{n}.txt")
    if n==25:
        for f,D in(("a6pair.txt",P),("a6inv.txt",I)): 
            try: D.update(load(f))
            except OSError: print("no a6")
    g=lambda l,k:int(re.search(r"\b"+k+r" (-?\d+)",l)[1])
    ND=[k for k in P if not k.startswith(("desarg","s1"))or k.startswith("s1a")]
    print("n",n,len(P),len(I)); 
    print("zerolines",collections.Counter(g(P[k],"zerolines") for k in ND),"zeropoints",collections.Counter(g(P[k],"zeropoints") for k in ND))
    print("zeroflags==transitive_flags",all(g(P[k],"zeroflags")==g(P[k],"transitive_flags") for k in ND),[(k,P[k].split()[11:15]) for k in ND if g(P[k],"zeroflags")!=g(P[k],"transitive_flags")])
    print("transitive flags hist",collections.Counter(g(P[k],"transitive_flags") for k in ND))
    print("planes with no zero pair",sum(g(P[k],"zeropairs")==0 for k in ND))
    print("unexplained",[(k,g(P[k],"zeropairs"),g(P[k],"UNEXPLAINED")) for k in ND if g(P[k],"UNEXPLAINED")])
    print("maxZeroZ",sorted(collections.Counter(g(P[k],"maxZeroZ") for k in ND).items()))
    t=collections.Counter()
    for k in ND:
        for q in("N2","group","nongroup","rho2_all_isotopes_all_conj","rho2_all_isotopes_some_conj","rho2_no_isotope","group_control_bad"): t[q]+=g(I[k],q)
        for a,b,c,m in re.findall(r"\((\d+),(\d+),(\d+)\):(\d+)",I[k]): t["equal" if a==b==c else "unequal"]+=int(m); t["max"]=max(t["max"],int(c))
    print(dict(t)); print("nongroup-free",sum(g(I[k],"nongroup")==0 for k in ND))
