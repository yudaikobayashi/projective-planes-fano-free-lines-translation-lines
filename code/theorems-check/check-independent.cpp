// d1: independent check of UT(V;Z) consequences. usage: chk n file...
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <cstring>
#include <algorithm>
using namespace std; typedef vector<int> P;
int n,N; vector<P> Ln; vector<P> J,M; // J[p][q]=line, M[l][m]=point
void die(const char*s){printf("FATAL %s\n",s);exit(1);}
void load(const char*f){FILE*h=fopen(f,"r");if(!h)die("open");P t;int x;while(fscanf(h,"%d",&x)==1)t.push_back(x);fclose(h);
 N=n*n+n+1;if((int)t.size()!=N*(n+1)){printf("size %d\n",(int)t.size());die("size");}
 Ln.assign(N,P());J.assign(N,P(N,-1));M.assign(N,P(N,-1));vector<P> on(N);
 for(int i=0;i<N;i++)for(int j=0;j<=n;j++){int p=t[i*(n+1)+j];Ln[i].push_back(p);on[p].push_back(i);}
 for(int i=0;i<N;i++)for(int a:Ln[i])for(int b:Ln[i])if(a!=b){if(J[a][b]>=0)die("dup");J[a][b]=i;}
 for(int p=0;p<N;p++)for(int a:on[p])for(int b:on[p])if(a!=b){if(M[a][b]>=0)die("dup2");M[a][b]=p;}
 for(int a=0;a<N;a++)for(int b=0;b<N;b++)if(a!=b&&(J[a][b]<0||M[a][b]<0))die("not a plane");}
int inc(int p,int l){for(int q:Ln[l])if(q==p)return 1;return 0;}
// |E(V,l)| straight from the plane
int elat(int V,int l){int c=-1;for(int q=0;q<N&&c<0;q++)if(!inc(q,l))c=J[V][q];
 P cp;for(int q:Ln[c])if(q!=V)cp.push_back(q);int a=cp[0],cnt=1;
 for(int t=1;t<n;t++){int b=cp[t];P g(N,-1);for(int q:Ln[l])g[q]=q;g[a]=b;int q0=-1;
  for(int q=0;q<N;q++)if(g[q]<0&&J[V][q]!=c){int m=M[J[q][a]][l];g[q]=M[J[V][q]][J[m][b]];q0=q;}
  for(int q:cp)if(q!=a){int m=M[J[q][q0]][l];g[q]=M[c][J[m][g[q0]]];}
  bool ok=true;for(int i=0;i<N&&ok;i++){int k=J[g[Ln[i][0]]][g[Ln[i][1]]>=0?g[Ln[i][1]]:0];if(g[Ln[i][0]]==g[Ln[i][1]]||k<0){ok=false;break;}
   for(int q:Ln[i])if(!inc(g[q],k)){ok=false;break;}}
  if(ok)cnt++;}
 return cnt;}
int main(int ac,char**av){n=atoi(av[1]);for(int fi=2;fi<ac;fi++){load(av[fi]);printf("== %s\n",av[fi]);
 long nut=0,trans_noUT=0,bad=0;map<string,long> stat;vector<P> E(N,P(N,-1));
 for(int l=0;l<N;l++)for(int V:Ln[l])E[V][l]=elat(V,l);
 map<int,int> eh;for(int l=0;l<N;l++)for(int V:Ln[l])eh[E[V][l]]++;
 printf("flags by |E|:");for(auto&k:eh)printf(" %d:%d",k.first,k.second);puts("");
 for(int l=0;l<N;l++)for(int V:Ln[l])for(int Z:Ln[l])if(V!=Z){
  P C,R,X;for(int i=0;i<N;i++)if(i!=l){if(inc(V,i))C.push_back(i);if(inc(Z,i))R.push_back(i);}
  for(int q:Ln[l])if(q!=V&&q!=Z)X.push_back(q);
  static P rowof;rowof.assign(N,-1);for(int r=0;r<n;r++)for(int q:Ln[R[r]])if(q!=Z)rowof[q]=r;
  // definition, column by column: s[c][p][o]
  vector<vector<P>> s(n,vector<P>(n,P(n,-1)));bool ut=true;
  for(int c=0;c<n&&ut;c++)for(int p=0;p<n&&ut;p++){int Pp=M[C[c]][R[p]];for(int o=0;o<n&&ut;o++)if(o!=p){int O=M[C[c]][R[o]];
   for(int x=0;x<n;x++)if(x!=c){int Q=M[C[x]][R[o]];int w=M[J[Pp][Q]][l];int r=rowof[M[J[O][w]][C[x]]];
    if(s[c][p][o]<0)s[c][p][o]=r;else if(s[c][p][o]!=r){ut=false;break;}}}}
  if(!ut){if(E[V][l]==n){trans_noUT++;}continue;}
  nut++;auto fail=[&](const char*w){bad++;if(bad<20)printf("FAIL %s V=%d Z=%d l=%d\n",w,V,Z,l);};
  // E(a)
  vector<P> S(n,P(n));for(int o=0;o<n;o++)for(int p=0;p<n;p++){S[o][p]=o==p?o:s[0][p][o];if(o!=p)for(int c=1;c<n;c++)if(s[c][p][o]!=S[o][p]){fail("S depends on column");break;}}
  int fx=0;for(int o=0;o<n;o++){int f=0;for(int p=0;p<n;p++){if(S[o][S[o][p]]!=p)fail("S not involution");f+=S[o][p]==p;}fx=max(fx,f);}
  // E(b): reflections of each 3-net
  vector<P> col(1,P(N,-1));for(int c=0;c<n;c++)for(int q:Ln[C[c]])if(q!=V)col[0][q]=c;
  if(n<=16||nut<=40)for(int x:X)for(int o=0;o<n;o++){P g(N,-1);
    for(int c=0;c<n;c++)for(int p=0;p<n;p++){int q=M[C[c]][R[p]];g[q]=M[C[col[0][M[J[q][x]][R[o]]]]][R[S[o][p]]];}
    bool ok=true;for(int q=0;q<N;q++)if(g[q]>=0&&g[g[q]]!=q)ok=false;
    for(int i=0;i<N;i++)if(i!=l){int cl=M[i][l];if(cl!=V&&cl!=x&&cl!=Z)continue;int to=cl==V?x:cl==x?V:Z;int im=-1;
      for(int q:Ln[i])if(q!=cl){int k=J[g[q]][to];if(im<0)im=k;else if(im!=k)ok=false;}}
    if(!ok)fail("reflection not a net automorphism");}
  // all pi
  set<P> Pi;int two=0;set<int> cyc;
  for(int x:X)for(int c=0;c<n;c++)for(int d=0;d<n;d++)if(c!=d){P f(n);for(int r=0;r<n;r++)f[r]=rowof[M[J[M[C[c]][R[r]]][x]][C[d]]];Pi.insert(f);}
  for(auto&f:Pi){P seen(n,0);for(int r=0;r<n;r++)if(!seen[r]){int k=0,t=r;while(!seen[t]){seen[t]=1;t=f[t];k++;}cyc.insert(k);if(n%k)fail("cycle length does not divide n");if(k==2)two=1;if(k==n&&E[V][l]!=n)fail("n-cycle but not transitive");}}
  // Fano subplanes through V,Z, pure geometry
  long fano=0;for(int c=0;c<n;c++)for(int d=c+1;d<n;d++)for(int p=0;p<n;p++)for(int o=p+1;o<n;o++)
    if(M[J[M[C[c]][R[p]]][M[C[d]][R[o]]]][l]==M[J[M[C[c]][R[o]]][M[C[d]][R[p]]]][l])fano++;
  if((fano>0)!=(two>0))fail("fano vs 2-cycle");
  if(n%2){if(fano)fail("Fano");if(fx!=1)fail("fixed pts");if(E[V][l]!=n)fail("not transitive");}
  // closed group & abelian
  bool grp=(int)Pi.size()==n-1,ab=true;for(auto&f:Pi)for(auto&g:Pi){if(!grp)break;P h(n);bool id=true;for(int r=0;r<n;r++){h[r]=f[g[r]];if(h[r]!=r)id=false;if(f[g[r]]!=g[f[r]])ab=false;}if(!id&&!Pi.count(h))grp=false;}
  if((E[V][l]==n)!=grp)fail("transitive iff Pi regular group");
  char b[200];string cy;for(int k:cyc)cy+=to_string(k)+",";sprintf(b,"|E|=%d #pi=%d group=%d abelian=%d cycles=%s maxfix=%d fano=%s",E[V][l],(int)Pi.size(),grp,grp&&ab,cy.c_str(),fx,fano?"yes":"no");stat[b]++;}
 printf("UT ordered pairs %ld, transitive without UT %ld, failures %ld\n",nut,trans_noUT,bad);
 for(auto&k:stat)printf("  %ld x %s\n",k.second,k.first.c_str());fflush(stdout);}}
