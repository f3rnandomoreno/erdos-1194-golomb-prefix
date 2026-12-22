import random, subprocess, sys
random.seed(int(sys.argv[1]))
def golomb_random(Lmax):
    B=[0]; D=set()
    cand=list(range(1,Lmax+1)); random.shuffle(cand)
    for p in cand:
        nd=[abs(p-b) for b in B]
        if len(set(nd))==len(nd) and not (set(nd)&D):
            B.append(p); D|=set(nd)
    return sorted(B)
def prefix(B):
    D=set(y-x for i,x in enumerate(B) for y in B[i+1:]); n=0
    while n+1 in D: n+=1
    return n
fails=0; tot=0
for t in range(int(sys.argv[2])):
    L=random.randint(86,133)
    B=golomb_random(L); B=[b-B[0] for b in B]; l=B[-1]; n=prefix(B)
    if n==0: continue
    out=subprocess.run(["./dec","Q",str(l),str(n)],capture_output=True,text=True).stdout
    tot+=1
    if not (out.startswith("SAT") and " ok " in out): fails+=1; print("FALLO",B,n,out)
print("planted", tot, "fallos", fails)
