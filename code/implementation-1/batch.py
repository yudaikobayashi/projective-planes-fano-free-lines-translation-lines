# runs nets.exe over a list of planes, one at a time; resumable (skips names already in the output)
import subprocess,sys,os
n=sys.argv[1];out=sys.argv[2];done=set()
if os.path.exists(out): done={l.split()[0] for l in open(out)}
base=[f for f in sorted(os.listdir("data/o"+n))]
for b in base:
    for d in (0,1):
        nm=b+("" if d else "Dual")  # rows of the files are points (checked against the orbit lengths in the table), so transpose = the named plane
        if nm in done: continue
        r=subprocess.run(["./cliq.exe",n,str(d),nm,f"data/o{n}/{b}",f"data/g{n}/{b}",f"orb{n}.txt",f"ng{n}.txt"],capture_output=True,text=True)
        open(out,"a").write(nm+" ERR "+r.stdout+"\n" if r.returncode else r.stdout)
print("finished")


