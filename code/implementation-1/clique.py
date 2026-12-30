# patches nets.cpp -> cliq.cpp : adds, per line orbit, the largest set S of points of l such that all 3-nets inside S are N_2 (hypergraph clique), overall and containing a non-group triple
s=open("nets.cpp").read()
s=s.replace("ll ls=0,ln2=0,lng=0;","ll ls=0,ln2=0,lng=0;static u8 H[32][32][32];memset(H,0,sizeof H);",1)
s=s.replace("if(!I){h0+=m;ln2++;","if(!I){H[a][b][d]=1;h0+=m;ln2++;",1)
s=s.replace("else{lng++;","else{lng++;H[a][b][d]=2;",1)
s=s.replace("""  F+=m*ls;""","""  int b1=0,b2=0;ll n4=0,n4g=0;vector<int>S;function<void(int,bool)>rec=[&](int st,bool g){int z=S.size();if(z>=3){b1=max(b1,z);if(g)b2=max(b2,z);}if(z==4){n4++;n4g+=g;}for(int x=st;x<=n;x++){bool ok=true,gg=g;for(int i=0;i<z&&ok;i++)for(int j=i+1;j<z;j++){int h=H[S[i]][S[j]][x];if(!h){ok=false;break;}if(h==2)gg=true;}if(!ok)continue;S.push_back(x);rec(x+1,gg);S.pop_back();}};
  if(ln2==(n+1)*n*(n-1)/6){b1=n+1;b2=lng?n+1:0;}else if(ln2)rec(0,false);
  F+=m*ls;""",1)
s=s.replace("""nongroupN2=%lld\\n\"""","""nongroupN2=%lld clique=%d cliqueNG=%d N2_4nets=%lld with_nongroup=%lld\\n\"""",1).replace("ls,mx,ln2,lng);","ls,mx,ln2,lng,b1,b2,n4,n4g);",1)
open("cliq.cpp","w").write(s)
