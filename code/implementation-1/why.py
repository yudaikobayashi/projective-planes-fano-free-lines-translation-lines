import subprocess
R=[l.split() for l in open("pair25.txt")]+[l.split() for l in open("pair27.txt")]
for t in R:
    if len(t)>9 and t[9]=="UNEXPLAINED" or "UNEXPLAINED" in t:
        if int(t[t.index("UNEXPLAINED")+1])==0: continue
        nm=t[0]; 
        if nm.startswith("a6") and nm in("a6","a6Dual"): continue
        n=27 if nm=="sherkDual" else 25;b=nm.replace("Dual","")
        print(subprocess.run(["./why.exe",str(n),"0" if "Dual" in nm else "1",nm,f"data/o{n}/{b}",f"data/g{n}/{b}"],capture_output=True,text=True).stdout,end="",flush=True)
