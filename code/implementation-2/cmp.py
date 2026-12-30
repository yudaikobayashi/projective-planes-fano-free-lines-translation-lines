# python -I cmp.py idx.html r.txt linkdir : Moorhouse の表の 2^{個数} と照合し、集計する
import sys,re
h=open(sys.argv[1],encoding='utf-8',errors='replace').read(); d=sys.argv[3]
tab={}
for tr in re.split(r'<tr',h)[1:]:
    names=re.findall(r'href="'+d+r'/([^"]+)"',tr); m=re.search(r'>\s*2<sup>(\d+)</sup>',tr)
    for x in names: tab[x]=int(m.group(1)) if m else None
R={}
for l in open(sys.argv[2]):
    f=l.rstrip('\n').split('\t'); R[f[0]]={k:v for k,v in (x.split('=') for x in f[1:] if '=' in x)}
bad=[(x,tab.get(x),r['fano']) for x,r in R.items() if tab.get(x)!=int(r['fano'])]
print('planes',len(R),'table match',len(R)-len(bad),'mismatch',bad)
nd={x:r for x,r in R.items() if x not in('s1','desarg')}
g=lambda k:sum(int(r[k]) for r in nd.values())
print('nonDes',len(nd),'fano=0:',[x for x,r in nd.items() if r['fano']=='0'])
for k in('N2','grp','grp_norel','nongrp_rel','nongrp_norel','free_lines','pairs','exc','by_axis','by_center'): print(k,g(k))
fl=[x for x,r in nd.items() if r['free_lines']!='0']; print('planes with free line',len(fl),{nd[x]['free_lines'] for x in fl},fl)
nr=[x for x,r in nd.items() if r['nongrp_norel']!='0']; print('planes with N2 no-relation',len(nr),nr if len(nr)<9 else '')
print('planes with pairs',sum(r['pairs']!='0' for r in nd.values()),'min of max',min([int(r['minmax']) for r in nd.values() if r['pairs']!='0'],default=None))
print('sec',sum(float(r['sec']) for r in R.values()))
