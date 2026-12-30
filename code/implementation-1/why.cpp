// zero pairs: {X,Y} contained in no Fano subplane; explained if the plane is (X,XY)- or (Y,XY)-transitive
// usage: pair0.exe n dual name plane gens|-
#include <bits/stdc++.h>
using namespace std;typedef long long ll;int n,N;vector<vector<int>>L,M;static int inc[800][800],meet_[800][800];
bool has(int l,int X,int Y,int Z){ // is there an intercalate in the 3-net (X,Y,Z) on l
 static int Q[32][32],inv[32][32],my[800],mz[800];int a=0;for(int j:M[Y])if(j!=l)my[j]=a++;a=0;for(int j:M[Z])if(j!=l)mz[j]=a++;
 a=0;for(int j:M[X])if(j!=l){for(int x:L[j])if(x!=X){int y=my[inc[x][Y]],z=mz[inc[x][Z]];Q[a][y]=z;inv[a][z]=y;}a++;}
 for(int r=0;r<n;r++)for(int s=r+1;s<n;s++)for(int y=0;y<n;y++){int z=inv[s][Q[r][y]];if(inv[s][Q[r][z]]==y)return true;}return false;}
// is the plane (X,l)-transitive (elations with centre X, axis l)?
bool trans(int X,int l){int m=-1;for(int j:M[X])if(j!=l){m=j;break;}int A=-1;for(int x:L[m])if(x!=X){A=x;break;}int m2=-1;for(int j:M[X])if(j!=l&&j!=m)m2=j;
 for(int B:L[m]){if(B==X||B==A)continue;vector<int>g(N,-1);for(int x:L[l])g[x]=x;auto im=[&](int A,int B,int C){return meet_[inc[X][C]][inc[B][meet_[inc[A][C]][l]]];};
  for(int C=0;C<N;C++)if(inc[X][C]!=m&&g[C]<0)g[C]=im(A,B,C);int A2=-1;for(int x:L[m2])if(x!=X)A2=x;for(int C:L[m])if(C!=X)g[C]=im(A2,g[A2],C);
  for(int j=0;j<N;j++){int k=inc[g[L[j][0]]][g[L[j][1]]];for(int x:L[j])if(find(L[k].begin(),L[k].end(),g[x])==L[k].end())return false;}}
 return true;}
// order of the group of (C,ax)-central collineations (C on ax: elations; off ax: homologies)
int pers(int C,int ax){int m=-1,m2=-1;for(int j:M[C])if(j!=ax){if(m<0)m=j;else if(m2<0)m2=j;}set<int>axs(L[ax].begin(),L[ax].end());int A=-1,A2=-1;for(int x:L[m])if(x!=C&&!axs.count(x))A=x;for(int x:L[m2])if(x!=C&&!axs.count(x))A2=x;int cnt=1;
 for(int B:L[m]){if(B==C||B==A||axs.count(B))continue;vector<int>g(N,-1);for(int x:L[ax])g[x]=x;g[C]=C;auto im=[&](int A,int B,int P){return meet_[inc[C][P]][inc[B][meet_[inc[A][P]][ax]]];};
  for(int P=0;P<N;P++)if(g[P]<0&&inc[C][P]!=m)g[P]=im(A,B,P);for(int P:L[m])if(g[P]<0)g[P]=im(A2,g[A2],P);
  bool ok=true;for(int j=0;j<N&&ok;j++){int k=inc[g[L[j][0]]][g[L[j][1]]];for(int x:L[j])if(find(L[k].begin(),L[k].end(),g[x])==L[k].end()){ok=false;break;}}cnt+=ok;}
 return cnt;}
int main(int c,char**v){n=atoi(v[1]);int dual=atoi(v[2]);N=n*n+n+1;L.assign(N,{});ifstream f(v[4]);for(int j=0;j<N;j++)for(int k=0;k<=n;k++){int x;f>>x;L[j].push_back(x);}
 M.assign(N,{});for(int j=0;j<N;j++)for(int x:L[j])M[x].push_back(j);if(dual)swap(L,M);
 for(int j=0;j<N;j++)for(int a:L[j])for(int b:L[j])if(a!=b)inc[a][b]=j;
 for(int x=0;x<N;x++)for(int a:M[x])for(int b:M[x])if(a!=b)meet_[a][b]=x;
 vector<int>u(N),w(N);iota(u.begin(),u.end(),0);w=u;function<int(vector<int>&,int)>fd=[&](vector<int>&u,int x){return u[x]==x?x:u[x]=fd(u,u[x]);};
 if(string(v[5])!="-"){ifstream g(v[5]);vector<int>h(2*N);while(1){bool ok=true;for(auto&x:h)if(!(g>>x)){ok=false;break;}if(!ok)break;for(int j=0;j<N;j++){auto P=[&](int x){return dual?h[x]:h[N+x]-N;};u[fd(u,j)]=fd(u,inc[P(L[j][0])][P(L[j][1])]);w[fd(w,j)]=fd(w,P(j));}}}
 map<int,int>orb;for(int j=0;j<N;j++)orb[fd(u,j)]++;
 map<int,bool>zp;auto zeroP=[&](int X){int r=fd(w,X);if(zp.count(r))return zp[r];for(int l:M[X])for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)if(L[l][a]!=X&&L[l][b]!=X&&has(l,X,L[l][a],L[l][b]))return zp[r]=false;return zp[r]=true;};
 int mz=0;ll ntr=0,zl=0,z=0,ex=0,un=0,fl0=0;map<string,ll>why;
 for(auto&o:orb){int l=o.first,m=o.second;auto&I=L[l];vector<vector<char>>bad(n+1,vector<char>(n+1,0));vector<char>pb(n+1,0),tr(n+1,0);for(int a=0;a<=n;a++)tr[a]=trans(I[a],l),ntr+=m*tr[a];vector<vector<int>>zc(n+1,vector<int>(n+1,0));bool any=false;
  for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)for(int d=b+1;d<=n;d++){if(has(l,I[a],I[b],I[d]))bad[a][b]=bad[a][d]=bad[b][d]=pb[a]=pb[b]=pb[d]=1,any=true;else zc[a][b]++,zc[a][d]++,zc[b][d]++;}
  for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)if(!tr[a]&&!tr[b])mz=max(mz,zc[a][b]);
  if(!any)zl+=m;for(int a=0;a<=n;a++)if(!pb[a])fl0+=m;
  for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)if(!bad[a][b]){z+=m;if(tr[a]||tr[b])ex+=m;else{un+=m;int X=I[a],Y=I[b],tl=1,hx=0,hy=0,ex=0,ey=0,pr=0,prh=0;for(int Z:L[l])tl+=pers(Z,l)-1;for(int j:M[Y])if(j!=l)hx+=pers(X,j)-1;for(int j:M[X])if(j!=l)hy+=pers(Y,j)-1;for(int j:M[X])ex+=pers(X,j)-1;for(int j:M[Y])ey+=pers(Y,j)-1;
   for(int P=0;P<N;P++)if(find(I.begin(),I.end(),P)==I.end())prh+=pers(P,l)-1;
   printf("%s pair orb %d |T(l)|=%d |E(X,l)|=%d |E(Y,l)|=%d homol(X,axes thru Y)=%d homol(Y,axes thru X)=%d elations centre X=%d Y=%d homol axis l=%d\n",v[3],m,tl,pers(X,l),pers(Y,l),hx,hy,ex,ey,prh);}}}
 ll pz=0;for(int x=0;x<N;x++)pz+=zeroP(x);
 printf("%s orbits %d zerolines %lld zeropoints %lld zeropairs %lld explained %lld UNEXPLAINED %lld zeroflags %lld transitive_flags %lld maxZeroZ %d of %d\n",v[3],(int)orb.size(),zl,pz,z,ex,un,fl0,ntr,mz,n-1);}
