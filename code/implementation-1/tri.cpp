// B, C: triangle nets (Latin squares of order n-1) and harmonic graphs w_{AB}
// usage: tri.exe n dual name file samples(0=all)
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n,N;vector<vector<int>>L;static int inc[800][800],meet_[800][800];
int main(int c,char**v){n=atoi(v[1]);int dual=atoi(v[2]);N=n*n+n+1;ll S=atoll(v[5]);L.assign(N,{});ifstream f(v[4]);for(int j=0;j<N;j++)for(int k=0;k<=n;k++){int x;f>>x;L[j].push_back(x);}
 vector<vector<int>>M(N);for(int j=0;j<N;j++)for(int x:L[j])M[x].push_back(j);if(dual)swap(L,M);
 memset(inc,-1,sizeof inc);memset(meet_,-1,sizeof meet_);
 for(int j=0;j<N;j++)for(int a:L[j])for(int b:L[j])if(a!=b)inc[a][b]=j;for(int x=0;x<N;x++)for(int a:M[x])for(int b:M[x])if(a!=b)meet_[a][b]=x;
 // B
 auto NT=[&](int P,int Q,int R){int pq=inc[P][Q],pr=inc[P][R],qr=inc[Q][R];vector<int>a,b;for(int l:M[P])if(l!=pq&&l!=pr)a.push_back(l);for(int l:M[Q])if(l!=pq&&l!=qr)b.push_back(l);
   vector<vector<int>>s(n-1,vector<int>(n-1));vector<int>id(N,-1);int m=0;for(int i=0;i<n-1;i++)for(int j=0;j<n-1;j++){int l=inc[R][meet_[a[i]][b[j]]];if(id[l]<0)id[l]=m++;s[i][j]=id[l];}
   int I=0;vector<int>inv(n);for(int i=0;i<n-1;i++){for(int j=0;j<n-1;j++)inv[s[i][j]]=j;for(int k=i+1;k<n-1;k++)for(int j=0;j<n-1;j++){int z=inv[s[k][j]];if(z>j&&inv[s[k][z]]==j)I++;}}return I;};
 map<int,ll>h;ll tot=0,cnt=0;double s2=0;auto add=[&](int x){h[x]++;tot+=x;cnt++;s2+=(double)x*x;};
 if(!S){for(int P=0;P<N;P++)for(int Q=P+1;Q<N;Q++)for(int R=Q+1;R<N;R++)if(inc[P][Q]!=inc[P][R])add(NT(P,Q,R));}
 else{mt19937_64 g(12345);while(cnt<S){int P=g()%N,Q=g()%N,R=g()%N;if(P==Q||P==R||Q==R||inc[P][Q]==inc[P][R])continue;add(NT(P,Q,R));}}
 ll QQ=(ll)N*(n*n+n)*n*n*(n-1)*(n-1)/24;double mean=(double)tot/cnt;
 printf("%s B triangles %lld sum %lld Q %lld Q-sum %lld mean %.4f sd %.3f min %d max %d D/4=%d | hist",v[3],cnt,tot,QQ,S?-1:QQ-tot,mean,sqrt(max(0.0,s2/cnt-mean*mean)),h.begin()->first,h.rbegin()->first,(n-1)*(n-1)/4);
 if(h.size()<40)for(auto&x:h)printf(" %d:%lld",x.first,x.second);puts("");
 // C: all pairs (order 9) or 400 random pairs; print W types: (loops sum, max weight, sum w^2, eigen moments tr W^3)
 map<vector<ll>,ll>ty;mt19937_64 g(99);ll pairs=S?400:(ll)N*(N-1)/2;int A=0,B=0;FILE*o=0;if(!S){o=fopen((string("W9_")+v[3]+".txt").c_str(),"w");}
 for(ll t=0;t<pairs;t++){if(S){do{A=g()%N;B=g()%N;}while(A==B);}else{if(++B>=N){A++;B=A+1;}}
   int l=inc[A][B];vector<int>p;for(int x:L[l])if(x!=A&&x!=B)p.push_back(x);vector<int>id(N,-1);for(int i=0;i<n-1;i++)id[p[i]]=i;
   vector<int>a,b;for(int x:M[A])if(x!=l)a.push_back(x);for(int x:M[B])if(x!=l)b.push_back(x);
   vector<vector<ll>>W(n-1,vector<ll>(n-1));
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=0;k<n;k++)for(int m=k+1;m<n;m++){int e=inc[meet_[a[i]][b[k]]][meet_[a[j]][b[m]]],d=inc[meet_[a[i]][b[m]]][meet_[a[j]][b[k]]];int x=id[meet_[e][l]],y=id[meet_[d][l]];W[x][y]++;W[y][x]++;}
   ll tr=0,s=0,mx=0,t3=0;for(int i=0;i<n-1;i++){tr+=W[i][i]/2;ll r=0;for(int j=0;j<n-1;j++){r+=W[i][j];s+=W[i][j]*W[i][j];if(i!=j)mx=max(mx,W[i][j]);for(int k=0;k<n-1;k++)t3+=W[i][j]*W[j][k]*W[k][i];}if(r!=(ll)n*n*(n-1)/2)puts("degree error");}
   ll ml=0;for(int i=0;i<n-1;i++)ml=max(ml,W[i][i]/2);
   ty[{tr,ml,mx,s,t3}]++;if(o){for(auto&r:W)for(ll x:r)fprintf(o,"%lld ",x);fprintf(o,"\n");}}
 printf("%s C pairs %lld types %d (loops, maxloop, max offdiag, tr W^2, tr W^3): count\n",v[3],pairs,(int)ty.size());int k=0;for(auto&x:ty){if(k++<14)printf("   %lld %lld %lld %lld %lld : %lld\n",x.first[0],x.first[1],x.first[2],x.first[3],x.first[4],x.second);}
}
