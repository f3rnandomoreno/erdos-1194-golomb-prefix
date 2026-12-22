import random, subprocess, sys
random.seed(int(sys.argv[1]))
bases=[[0,3,9,16,20,21,35,43,45],[0,1,6,10,23,26,34,41,53,55],[0,16,17,28,36,42,46,49,51,73],
 [0,9,10,17,30,42,45,56,61,79,83,85],[0,2,5,25,37,43,59,70,85,89,98,99,106]]
def prefix(B):
    D=set(y-x for i,x in enumerate(B) for y in B[i+1:]); n=0
    while n+1 in D: n+=1
    return n
fails=0; tot=0
for t in range(int(sys.argv[2])):
    B=list(random.choice(bases))
    if random.random()<0.5: B=[B[-1]-b for b in B]
    s=random.randint(0,20); B=[b+s for b in B]
    D=set(y-x for i,x in enumerate(sorted(B)) for y in sorted(B)[i+1:])
    Lmax=random.randint(max(B),133)
    for _ in range(random.randint(0,3)):
        for tries in range(200):
            p=random.randint(0,Lmax)
            if p in B: continue
            nd=[abs(p-b) for b in B]
            if len(set(nd))==len(nd) and not (set(nd)&D): B.append(p); D|=set(nd); break
    B=sorted(B); B=[b-B[0] for b in B]; l=B[-1]; n=prefix(B)
    out=subprocess.run(["./dec","Q",str(l),str(n)],capture_output=True,text=True).stdout
    tot+=1
    if not (out.startswith("SAT") and " ok " in out): fails+=1; print("FALLO",B,n,out)
    else: print(l,n,len(B),out.split()[4])
print("planted", tot, "fallos", fails)
