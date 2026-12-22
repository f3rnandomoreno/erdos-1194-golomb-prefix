import sys
# comprobador propio de testigos: N L marcas...
claimed = {}
table = {}
for N in range(22,28): table[N]=45
for N in range(28,36): table[N]=55
for N in range(36,38): table[N]=73
for N in range(38,48): table[N]=85
for N in range(48,56): table[N]=127
for N in range(56,61): table[N]=133
small=[1,3,3,6,6,6,11,11,11,17,17,17,17,26,26,31,31,31,35,35,35]
for i,v in enumerate(small): table[i+1]=v
bad=0
for line in open(sys.argv[1]):
    if line.startswith('#') or not line.strip(): continue
    a=list(map(int,line.split())); N,L,B=a[0],a[1],a[2:]
    S=sorted(B)
    diffs=[y-x for i,x in enumerate(S) for y in S[i+1:]]
    golomb = len(diffs)==len(set(diffs)) and len(set(S))==len(S)
    meas = all(d in set(diffs) for d in range(1,N+1))
    ok = golomb and meas and S[0]==0 and S[-1]==L and table[N]==L
    if not ok: bad+=1; print("MAL",N,L,B,golomb,meas)
    pref=0
    while pref+1 in set(diffs): pref+=1
    print(N,L,len(S),"golomb" if golomb else "NO-golomb","prefijo",pref)
print("errores",bad)
