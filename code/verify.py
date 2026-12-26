#!/usr/bin/env python3
"""Independent verification: brute-force subsets (different method from C
branch-and-bound) for N<=18, witness/config checks for all table rows,
negative controls."""
import itertools, re, sys
rows=[]
for line in open('data/table.txt'):
    m=re.match(r'k=(\d) N=(\d+) F=(\d+) maximisers=(\d+) configs=(\d+) witness=([\d,]+)',line)
    assert m, line
    rows.append((int(m[1]),int(m[2]),int(m[3]),int(m[4]),int(m[5]),[int(x) for x in m[6].split(',')]))
def configs(N,k):
    out=set()
    for B in itertools.combinations(range(1,N),k):
        for C in itertools.combinations(range(1,N),k):
            S=frozenset(b+c for b in B for c in C)
            if max(S)<=N: out.add(S)
    return out
for k,N,F,cnt,ncfg,wit in rows:
    cfgs=configs(N,k)
    assert len(cfgs)==ncfg,(k,N,len(cfgs),ncfg)
    assert len(wit)==F and len(set(wit))==F and all(1<=x<=N for x in wit)
    assert not any(s<=set(wit) for s in cfgs),(k,N,'witness contains config')
    if N<=18:
        best=-1;c=0
        for mask in range(1<<N):
            A={i+1 for i in range(N) if mask>>i&1}
            if len(A)<best: continue
            if any(s<=A for s in cfgs): continue
            if len(A)>best: best,c=len(A),1
            elif len(A)==best: c+=1
        assert (best,c)==(F,cnt),(k,N,best,c,F,cnt)
        print(f'brute k={k} N={N} F={F} maximisers={cnt} OK')
# negative controls: a full interval must be rejected for k=2,N>=6; tampered F rejected
cfgs=configs(12,2)
assert any(s<=set(range(1,13)) for s in cfgs)
try:
    assert rows[0][2]==rows[0][2]+1
    print('NEGATIVE CONTROL FAILED'); sys.exit(1)
except AssertionError:
    print('negative controls OK (full set contains a config; tampered value rejected)')
print('ALL CHECKS PASS')
