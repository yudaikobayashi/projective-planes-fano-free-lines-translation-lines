import re,sys,numpy as np,collections
for n in (25,27):
    sub=dict(l.split() for l in open(f"sub{n}.txt")); R={}
    for l in list(open(f"res{n}.txt"))+(list(open("a6res.txt")) if n==25 else []):
        t=l.split()
        if len(t)<9: continue
        d={k:int(v) for k,v in re.findall(r"(\w+) (-?\d+)(?= |$)",l.split(" ck ")[0].split("{")[0])}
        d["ck"]=list(map(int,l.split(" ck ")[1].split()));d["V0"]={a:int(b) for a,b in re.findall(r"\{(V0=\d):(\d+)\}",l)};d["gt"]=re.findall(r"\{((?:non)?abelian exp\d+):(\d+)\}",l);R[t[0]]=d
    print("n",n,"planes",len(R),"count mismatch with Moorhouse:",[k for k in R if (b:=k.replace("Dual","")) in sub and int(sub[b])!=R[k]["fano"]],"unmatched",[k for k in R if k.replace("Dual","") not in sub])
    ND=[k for k in R if R[k]["fano"]>0]; print("Fano>0:",len(ND),"zero:",[k for k in R if k not in ND])
    print("Fano min/max",min((R[k]["fano"],k) for k in ND),max((R[k]["fano"],k) for k in ND))
    print("lines0>0:",sum(R[k]["lines0"]>0 for k in ND),sorted(k for k in ND if R[k]["lines0"]>0), {R[k]["lines0"] for k in ND})
    print("dual ck equal:",all(R[k]["ck"]==R[k+"Dual"]["ck"] for k in R if k+"Dual" in R))
    print("group types",collections.Counter(a for k in ND for a,b in R[k]["gt"]))
    print("planes with nongroup N2",sum(R[k]["nongroup"]>0 for k in ND),"with V0=0 N2",sum("V0=0" in R[k]["V0"] for k in ND),"no N2 at all",sum(R[k]["N2"]==0 for k in ND))
    tot=collections.Counter()
    for k in ND:
        tot["nets"]+=R[k]["nets"];tot["N2"]+=R[k]["N2"];tot["group"]+=R[k]["group"];tot["ng"]+=R[k]["nongroup"]
        for a,b in R[k]["V0"].items(): tot[a]+=b
    print(dict(tot)); print("max N2 fraction",max((R[k]["N2"]/R[k]["nets"],k) for k in ND), "min",min((R[k]["N2"]/R[k]["nets"],k) for k in ND))
    C=np.array([R[k]["ck"] for k in ND if not k.endswith("Dual")],float); D=C-C.mean(0); s=np.linalg.svd(D/np.maximum(D.std(0),1),compute_uv=False); print("singular values of standardized ck",np.round(s,4))
    f=C[:,0]
    print("corr of c_k with c_2:",{k+2:round(float(np.corrcoef(f,C[:,k])[0,1]),2) for k in range(n-1) if C[:,k].std()>0})
    des=R["s1" if n==25 else "desarg"]["ck"]; print("desarg",[(i+2,x) for i,x in enumerate(des) if x])
    for k in sorted(ND,key=lambda k:R[k]["fano"])[:5]+["|"]+sorted(ND,key=lambda k:R[k]["fano"])[-3:]:
        if k!="|": print(k,R[k]["fano"],"N2",R[k]["N2"],"ng",R[k]["nongroup"],R[k]["V0"],"c3,c5,cn/1e6",R[k]["ck"][1]//10**6,R[k]["ck"][3]//10**6,R[k]["ck"][-1]//10**6)
    P=n*(n-1)//2; mi=[];cl=collections.Counter();mxI=0;mxz=0
    for l in list(open(f"orb{n}.txt"))+(list(open("a6orb.txt")) if n==25 else []):
        d=dict(x.split("=") for x in l.split()[1:]);nm=l.split()[0]
        if nm not in ND: continue
        if int(d["sumI"]): mi.append((int(d["sumI"]),nm,d["orb"]));cl[(int(d["clique"]),int(d["cliqueNG"]))]+=1;mxI=max(mxI,int(d["maxI"]))
    print("nonzero lines: min/max sumI",min(mi),max(mi),"random expectation approx nets*(n choose 2)^2/n.. avg per net",min(mi)[0]/((n+1)*n*(n-1)/6),max(mi)[0]/((n+1)*n*(n-1)/6),"max I",mxI)
    print("(clique,cliqueNG) line orbits:",sorted(cl.items()))
