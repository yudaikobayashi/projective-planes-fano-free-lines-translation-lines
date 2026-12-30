// zero pairs: {X,Y} contained in no Fano subplane; explained if the plane is (X,XY)- or (Y,XY)-transitive
// usage: pair0.exe n dual name plane gens|-
#include <bits/stdc++.h>
using namespace std;typedef long long ll;int n,N;vector<vector<int>>L,M;static int inc[800][800],meet_[800][800];
bool has(int l,int X,int Y,int Z){ // is there an intercalate in the 3-net (X,Y,Z) on l
 static int Q[32][32],inv[32][32],my[800],mz[800];int a=0;for(int j:M[Y])if(j!=l)my[j]=a++;a=0;for(int j:M[Z])if(j!=l)mz[j]=a++;
 a=0;for(int j:M[X])if(j!=l){for(int x:L[j])if(x!=X){int y=my[inc[x][Y]],z=mz[inc[x][Z]];Q[a][y]=z;inv[a][z]=y;}a++;}
 for(int r=0;r<n;r++)for(int s=r+1;s<n;s++)for(int y=0;y<n;y++){int z=inv[s][Q[r][y]];if(inv[s][Q[r][z]]==y)return true;}return false;}

static int Q3[3][32][32];
void net(int l,int X,int Y,int Z){static int mx[800],my[800],mz[800];int a=0;for(int j:M[X])if(j!=l)mx[j]=a++;a=0;for(int j:M[Y])if(j!=l)my[j]=a++;a=0;for(int j:M[Z])if(j!=l)mz[j]=a++;
 for(int j:M[X])if(j!=l)for(int p:L[j])if(p!=X){int x=mx[j],y=my[inc[p][Y]],z=mz[inc[p][Z]];Q3[0][x][y]=z;Q3[1][y][z]=x;Q3[2][z][x]=y;}}
bool group(){auto&Q=Q3[0];static int T[32][32];for(int x=0;x<n;x++)for(int y=0;y<n;y++)T[Q[x][0]][Q[0][y]]=Q[x][y];for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<n;z++)if(T[T[x][y]][z]!=T[x][T[y][z]])return false;return true;}
// number of base cells (r0,c0) for which the principal loop isotope has left inverse = right inverse for all elements
int good(int q){auto&Q=Q3[q];static int cr[32][32],rc[32][32];for(int x=0;x<n;x++)for(int y=0;y<n;y++)cr[y][Q[x][y]]=x,rc[x][Q[x][y]]=y;int g=0;
 for(int r=0;r<n;r++)for(int c=0;c<n;c++){int e=Q[r][c];bool ok=true;for(int i=0;i<n&&ok;i++){int j=rc[i][e];int x=Q[i][c],y=Q[r][j];if(Q[cr[c][y]][rc[r][x]]!=e)ok=false;}g+=ok;}return g;}
int main(int c,char**v){n=atoi(v[1]);int dual=atoi(v[2]);N=n*n+n+1;L.assign(N,{});ifstream f(v[4]);for(int j=0;j<N;j++)for(int k=0;k<=n;k++){int x;f>>x;L[j].push_back(x);}
 M.assign(N,{});for(int j=0;j<N;j++)for(int x:L[j])M[x].push_back(j);if(dual)swap(L,M);
 for(int j=0;j<N;j++)for(int a:L[j])for(int b:L[j])if(a!=b)inc[a][b]=j;
 for(int x=0;x<N;x++)for(int a:M[x])for(int b:M[x])if(a!=b)meet_[a][b]=x;
 vector<int>u(N),w(N);iota(u.begin(),u.end(),0);w=u;function<int(vector<int>&,int)>fd=[&](vector<int>&u,int x){return u[x]==x?x:u[x]=fd(u,u[x]);};
 if(string(v[5])!="-"){ifstream g(v[5]);vector<int>h(2*N);while(1){bool ok=true;for(auto&x:h)if(!(g>>x)){ok=false;break;}if(!ok)break;for(int j=0;j<N;j++){auto P=[&](int x){return dual?h[x]:h[N+x]-N;};u[fd(u,j)]=fd(u,inc[P(L[j][0])][P(L[j][1])]);w[fd(w,j)]=fd(w,P(j));}}}
 map<int,int>orb;for(int j=0;j<N;j++)orb[fd(u,j)]++;

 ll N2=0,gr=0,ng=0,all3=0,all1=0,none=0,zl=0,grbad=0;map<array<int,3>,ll>h;
 for(auto&o:orb){int l=o.first,m=o.second;auto&I=L[l];ll z=0;for(int a=0;a<=n;a++)for(int b=a+1;b<=n;b++)for(int d=b+1;d<=n;d++)if(!has(l,I[a],I[b],I[d])){z++;N2+=m;net(l,I[a],I[b],I[d]);
   if(group()){gr+=m;if(gr<200*m&&(good(0)!=n*n))grbad++;continue;}ng+=m;array<int,3>k={good(0),good(1),good(2)};sort(k.begin(),k.end());h[k]+=m;if(k[0]==n*n)all3+=m;if(k[2]==n*n)all1+=m;if(!k[2])none+=m;}
  if(z==(ll)(n+1)*n*(n-1)/6)zl+=m;}
 printf("%s N2 %lld group %lld nongroup %lld rho2_all_isotopes_all_conj %lld rho2_all_isotopes_some_conj %lld rho2_no_isotope %lld zerolines %lld group_control_bad %lld | good base cells of %d (3 conjugates sorted):",v[3],N2,gr,ng,all3,all1,none,zl,grbad,n*n);
 int k=0;for(auto&x:h)if(k++<12)printf(" (%d,%d,%d):%lld",x.first[0],x.first[1],x.first[2],x.second);puts("");}
