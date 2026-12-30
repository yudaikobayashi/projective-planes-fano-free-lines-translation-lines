// all 3-nets on line-orbit representatives of a projective plane: cycle types of parallel pairs, intercalates, group test
// usage: nets.exe n dual(0/1) name planefile gensfile|- orbitlog nongroupfile
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned char u8;
int n,N; vector<vector<int>> L; // lines
static int inc[800][800]; // line through two points
int L3[32][32];
int rankp(vector<vector<int>>&A,int p){int r=0,R=A.size(),C=A[0].size();for(int c=0;c<C&&r<R;c++){int s=r;while(s<R&&!A[s][c])s++;if(s==R)continue;swap(A[r],A[s]);int iv=1;while(iv*A[r][c]%p!=1)iv++;for(int j=c;j<C;j++)A[r][j]=A[r][j]*iv%p;for(int i=r+1;i<R;i++)if(A[i][c]){int f=p-A[i][c];for(int j=c;j<C;j++)A[i][j]=(A[i][j]+f*A[r][j])%p;}r++;}return r;}
int main(int c,char**v){
 n=atoi(v[1]);int dual=atoi(v[2]);string nm=v[3];N=n*n+n+1;int p=n%5==0?5:n%3==0?3:n%7==0?7:n;
 L.assign(N,{});{ifstream f(v[4]);for(int j=0;j<N;j++)for(int k=0;k<=n;k++){int x;if(!(f>>x)||x<0||x>=N){puts("bad file");return 1;}L[j].push_back(x);}}
 if(dual){vector<vector<int>>M(N);for(int j=0;j<N;j++)for(int x:L[j])M[x].push_back(j);L=M;}
 memset(inc,-1,sizeof inc);
 for(int j=0;j<N;j++){if((int)L[j].size()!=n+1){puts("bad line");return 1;}for(int a:L[j])for(int b:L[j])if(a!=b){if(inc[a][b]!=-1){puts("not a plane");return 1;}inc[a][b]=j;}}
 vector<int>u(N);iota(u.begin(),u.end(),0);function<int(int)>fd=[&](int x){return u[x]==x?x:u[x]=fd(u[x]);};
 int ngen=0;if(string(v[5])!="-"){ifstream f(v[5]);vector<int>g(2*N);while(1){bool ok=true;for(int i=0;i<2*N;i++)if(!(f>>g[i])){ok=false;break;}if(!ok)break;ngen++;
   // checked: lines are 0..N-1, points N..2N-1 in the gens files
   auto P=[&](int x){return dual?g[x]:g[N+x]-N;};
   for(int j=0;j<N;j++){int im=inc[P(L[j][0])][P(L[j][1])];for(int x:L[j])for(int y:L[j])if(x!=y&&inc[P(x)][P(y)]!=im){puts("generator is not a collineation");return 1;}u[fd(j)]=fd(im);}}}
 map<int,int>orb;for(int j=0;j<N;j++)orb[fd(j)]++;
 FILE*ol=fopen(v[6],"a"),*ng=fopen(v[7],"a");
 ll nn=0,grp=0,eab=0,F=0;vector<ll>ck(n+1,0);map<vector<int>,pair<ll,int>>non;map<string,ll>gt;ll h0=0;int fanolines=0;
 for(auto&o:orb){int l=o.first,m=o.second;auto inf=L[l];vector<int>af;vector<char>on(N,0);for(int x:inf)on[x]=1;for(int x=0;x<N;x++)if(!on[x])af.push_back(x);
  vector<vector<int>>co(n*n,vector<int>(n+1));
  for(int k=0;k<=n;k++){map<int,int>lab;for(int i=0;i<n*n;i++){int j=inc[inf[k]][af[i]];auto it=lab.emplace(j,(int)lab.size()).first;co[i][k]=it->second;}}
  ll ls=0,ln2=0,lng=0;static u8 H[32][32][32];memset(H,0,sizeof H);int mx=0;map<int,int>dist;
  for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)for(int d=b+1;d<=n;d++){
   int T[3]={a,b,d};static int Q[3][32][32];ll cc[3][32];memset(cc,0,sizeof cc);
   for(int i=0;i<n*n;i++){int x=co[i][a],y=co[i][b],z=co[i][d];Q[0][x][y]=z;Q[1][y][z]=x;Q[2][z][x]=y;}
   for(int q=0;q<3;q++){static int inv[32][32];for(int x=0;x<n;x++)for(int y=0;y<n;y++)inv[x][Q[q][x][y]]=y;
     for(int r=0;r<n;r++)for(int s=r+1;s<n;s++){unsigned done=0;int*A=Q[q][r],*B=inv[s];for(int y=0;y<n;y++)if(!(done>>y&1)){int len=0,z=y;do{done|=1u<<z;z=B[A[z]];len++;}while(z!=y);cc[q][len]++;}}}
   if(cc[0][2]!=cc[1][2]||cc[0][2]!=cc[2][2]){puts("intercalate mismatch");return 1;}
   int I=cc[0][2];ls+=I;mx=max(mx,I);dist[I]++;nn+=m;for(int q=0;q<3;q++)for(int k=2;k<=n;k++)ck[k]+=m*cc[q][k];
   if(!I){H[a][b][d]=1;h0+=m;ln2++;
     // principal loop isotope: identity (row0,col0)
     static int M[32][32];int rl[32],cl[32];for(int y=0;y<n;y++)cl[y]=Q[0][0][y];for(int x=0;x<n;x++)rl[x]=Q[0][x][0];
     for(int x=0;x<n;x++)for(int y=0;y<n;y++)M[rl[x]][cl[y]]=Q[0][x][y];int e=Q[0][0][0];
     bool as=true;for(int x=0;x<n&&as;x++)for(int y=0;y<n&&as;y++)for(int z=0;z<n;z++)if(M[M[x][y]][z]!=M[x][M[y][z]]){as=false;break;}
     bool ab=true;for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(M[x][y]!=M[y][x])ab=false;
     if(as){grp+=m;int ex=1;for(int x=0;x<n;x++){int o=1,z=x;while(z!=e)z=M[z][x],o++;ex=max(ex,o);}if(ab&&ex==p)eab+=m;gt[string(ab?"abelian":"nonabelian")+" exp"+to_string(ex)]+=m;}
     else{lng++;H[a][b][d]=2;vector<int>key;vector<vector<int>>ks;for(int q=0;q<3;q++){vector<int>w;for(int k=2;k<=n;k++)w.push_back(cc[q][k]);ks.push_back(w);}sort(ks.begin(),ks.end());for(auto&w:ks)for(int x:w)key.push_back(x);
       auto it=non.find(key);if(it==non.end()){vector<vector<int>>A(n*n,vector<int>(3*n,0));for(int i=0;i<n*n;i++)for(int q=0;q<3;q++)A[i][q*n+co[i][T[q]]]=1;int V0=3*n-2-rankp(A,p);non[key]={m,V0};
         if(ng){fprintf(ng,"%s line %d classes %d %d %d V0 %d cyc",nm.c_str(),l,a,b,d,V0);for(int q=0;q<3;q++){fprintf(ng," |");for(int k=2;k<=n;k++)if(ks[q][k-2])fprintf(ng," %d^%d",k,ks[q][k-2]);}fprintf(ng," sq ");for(int x=0;x<n;x++)for(int y=0;y<n;y++)fprintf(ng,"%c",Q[0][x][y]<10?'0'+Q[0][x][y]:'a'+Q[0][x][y]-10);fprintf(ng,"\n");}}
       else it->second.first+=m;}
   }}
  int b1=0,b2=0;ll n4=0,n4g=0;vector<int>S;function<void(int,bool)>rec=[&](int st,bool g){int z=S.size();if(z>=3){b1=max(b1,z);if(g)b2=max(b2,z);}if(z==4){n4++;n4g+=g;}for(int x=st;x<=n;x++){bool ok=true,gg=g;for(int i=0;i<z&&ok;i++)for(int j=i+1;j<z;j++){int h=H[S[i]][S[j]][x];if(!h){ok=false;break;}if(h==2)gg=true;}if(!ok)continue;S.push_back(x);rec(x+1,gg);S.pop_back();}};
  if(ln2==(n+1)*n*(n-1)/6){b1=n+1;b2=lng?n+1:0;}else if(ln2)rec(0,false);
  F+=m*ls;if(ls==0)fanolines+=m;
  fprintf(ol,"%s l=%d orb=%d sumI=%lld maxI=%d N2=%lld nongroupN2=%lld clique=%d cliqueNG=%d N2_4nets=%lld with_nongroup=%lld\n",nm.c_str(),l,m,ls,mx,ln2,lng,b1,b2,n4,n4g);fflush(ol);
 }
 ll ngt=0;map<int,ll>v0;for(auto&x:non){ngt+=x.second.first;v0[x.second.second]+=x.second.first;}
 printf("%s gens %d orbits %d F7 %lld fano %lld rem %lld lines0 %d nets %lld N2 %lld group %lld eab %lld nongroup %lld ngtypes %d",nm.c_str(),ngen,(int)orb.size(),F,F/7,F%7,fanolines,nn,h0,grp,eab,ngt,(int)non.size());
 for(auto&x:gt)printf(" {%s:%lld}",x.first.c_str(),x.second);for(auto&x:v0)printf(" {V0=%d:%lld}",x.first,x.second);
 printf(" ck");for(int k=2;k<=n;k++)printf(" %lld",ck[k]);puts("");}
