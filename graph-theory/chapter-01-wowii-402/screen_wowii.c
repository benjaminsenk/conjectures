// Exhaustive screen of open "Written on the Wall II" (Graffiti.pc) conjectures,
// using the statements as formalized in google-deepmind/formal-conjectures.
// Input: graph6 lines (connected graphs, n <= 12). Output: violations.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint32_t U;
#define MAXN 16
static int n, m; static U adj[MAXN], cadj[MAXN], ALL; static int deg[MAXN];
static unsigned char ec[1<<MAXN], conn[1<<MAXN], al[1<<MAXN], mu[1<<MAXN], bip[1<<MAXN], ncomp[1<<MAXN];
static U ends[1<<MAXN];
static int dist[MAXN][MAXN];
static char line[256];
static long viol[1000]; static long cnt; static double minsl[1000]; static long tight[1000]; static char argm[1000][64]; static int used[1000];
static double cursl[1000];
static void track(int k,double sl){ cursl[k]=sl; used[k]=1; if(sl<minsl[k]){minsl[k]=sl; strcpy(argm[k],line);} if(sl<1e-9) tight[k]++; }

#define POP __builtin_popcount
#define LOW __builtin_ctz
static int parse(const char *s){
  n=s[0]-63; if(n<1||n>MAXN) return 0; memset(adj,0,sizeof adj); m=0;
  const char*p=s+1; int bit=5,v=*p-63;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){ if(bit<0){p++;v=*p-63;bit=5;}
    if((v>>bit)&1){adj[i]|=1u<<j;adj[j]|=1u<<i;m++;} bit--; }
  ALL=(1u<<n)-1; for(int i=0;i<n;i++){deg[i]=POP(adj[i]); cadj[i]=ALL&~adj[i]&~(1u<<i);} return 1;
}
static void report(const char*c,const char*fmt,...);
#include <stdarg.h>
static void report(const char*c,const char*fmt,...){
  int k=atoi(c); viol[k]++; if(viol[k]>5) return;
  va_list ap; va_start(ap,fmt); printf("C%s %s ",c,line); vprintf(fmt,ap); printf("\n"); va_end(ap); fflush(stdout);
}
static int cmpi(const void*a,const void*b){return *(int*)a-*(int*)b;}
// path cover number of graph with adjacency A on vertex set ALL (lazy)
static unsigned char pcf[1<<MAXN][MAXN];
static int pathcover(U *A){
  int N=1<<n; for(int S=1;S<N;S++) for(int v=0;v<n;v++) pcf[S][v]=99;
  for(int v=0;v<n;v++) pcf[1u<<v][v]=1;
  for(U S=1;S<(U)N;S++) for(int v=0;v<n;v++){ int c=pcf[S][v]; if(c==99) continue;
    for(U R=ALL&~S;R;R&=R-1){int u=LOW(R); int nc=c+(((A[v]>>u)&1)?0:1); if(nc<pcf[S|(1u<<u)][u]) pcf[S|(1u<<u)][u]=nc;}}
  int b=99; for(int v=0;v<n;v++) if(pcf[ALL][v]<b) b=pcf[ALL][v]; return b;
}
static int hampath_c(void){ // Hamiltonian path in complement
  static U e[1<<MAXN]; int N=1<<n; for(int S=1;S<N;S++){ if(!(S&(S-1))){e[S]=S;continue;} U r=0;
    for(U R=S;R;R&=R-1){int v=LOW(R); if(cadj[v]&e[S&~(1u<<v)]) r|=1u<<v;} e[S]=r;} return e[ALL]!=0; }

static void evaluate(void){
    cnt++; int N=1<<n;
    // subset DPs
    ec[0]=0; conn[0]=0; al[0]=0; mu[0]=0; bip[0]=1; ncomp[0]=0; ends[0]=0;
    int gam2=99,gamt=99,gamc=99,idom=99,tree=0,forest=0,bmax=0,pathn=0,kappa=n-1;
    for(int S=1;S<N;S++){
      int v=LOW(S); U Sv=S&~(1u<<v);
      ec[S]=ec[Sv]+POP(adj[v]&Sv);
      // component of v within S
      U c=1u<<v,f=c; while(f){U nf=0; for(U R=f;R;R&=R-1) nf|=adj[LOW(R)]; nf&=S&~c; c|=nf; f=nf;}
      ncomp[S]=1+ncomp[S&~c]; conn[S]=(c==(U)S);
      al[S]=al[Sv]; { int t=1+al[S&~adj[v]&~(1u<<v)]; if(t>al[S]) al[S]=t; }
      mu[S]=mu[Sv]; for(U R=adj[v]&Sv;R;R&=R-1){int u=LOW(R); int t=1+mu[Sv&~(1u<<u)]; if(t>mu[S]) mu[S]=t;}
      // bipartite: S bipartite iff each component 2-colourable; test component c by BFS colouring
      { int ok=1; U col0=1u<<v,col1=0,fr=1u<<v,seen=1u<<v; int side=0;
        while(fr&&ok){U nx=0; for(U R=fr;R;R&=R-1) nx|=adj[LOW(R)]&S;
          if(side==0){ if(nx&col0) ok=0; col1|=nx&~seen; } else { if(nx&col1) ok=0; col0|=nx&~seen; }
          fr=nx&~seen; seen|=nx; side^=1; }
        bip[S]=ok && bip[S&~c]; }
      if(!(S&(S-1))) ends[S]=S; else { U r=0; for(U R=S;R;R&=R-1){int w=LOW(R); if(adj[w]&ends[S&~(1u<<w)]) r|=1u<<w;} ends[S]=r; }
      int sz=POP(S);
      U one=0,two=0,nb=0; for(U R=S;R;R&=R-1){U a=adj[LOW(R)]; two|=one&a; one|=a; nb|=a;}
      if(((ALL&~S)&~two)==0 && sz<gam2) gam2=sz;
      if(nb==ALL && sz<gamt) gamt=sz;
      if(((S|nb)==ALL)){ if(conn[S]&&sz<gamc) gamc=sz; if(ec[S]==0&&sz<idom) idom=sz; }
      if(conn[S]&&ec[S]==sz-1){ if(sz>tree) tree=sz; int mx=0; for(U R=S;R;R&=R-1) if(POP(adj[LOW(R)]&S)>2) mx=1; if(!mx&&sz>pathn) pathn=sz; }
      if(ec[S]==sz-ncomp[S] && sz>forest) forest=sz;
      if(bip[S]&&sz>bmax) bmax=sz;
    }
    if(!conn[ALL]) return;
    for(int S=0;S<N;S++){ U T=ALL&~S; if(POP(T)>=2 && !conn[T] && POP(S)<kappa) kappa=POP(S); }
    int hp = ends[ALL]!=0;
    // distances
    for(int s=0;s<n;s++){ for(int t=0;t<n;t++) dist[s][t]=-1; dist[s][s]=0; U seen=1u<<s,fr=seen; int d=0;
      while(fr){ d++; U nx=0; for(U R=fr;R;R&=R-1) nx|=adj[LOW(R)]; nx&=~seen; for(U R=nx;R;R&=R-1) dist[s][LOW(R)]=d; seen|=nx; fr=nx; } }
    int ecc[MAXN],rad=99,diam=0; for(int s=0;s<n;s++){int e=0; for(int t=0;t<n;t++) if(dist[s][t]>e) e=dist[s][t]; ecc[s]=e; if(e<rad)rad=e; if(e>diam)diam=e;}
    U center=0,B=0; for(int s=0;s<n;s++){ if(ecc[s]==rad) center|=1u<<s; if(ecc[s]==diam) B|=1u<<s; }
    int de[MAXN],demax=0,demin=99; for(int s=0;s<n;s++){int c=0; for(int t=0;t<n;t++) if(dist[s][t]%2==0) c++; de[s]=c; if(c>demax)demax=c; if(c<demin)demin=c;}
    int sd[MAXN]; memcpy(sd,deg,sizeof(int)*n); qsort(sd,n,sizeof(int),cmpi);
    int dmin=sd[0], dmax=sd[n-1], sigma=(n>=2)?sd[1]:0;
    int Ls = (n==2)?2:(n==1?0:n-gamc);
    int alpha=al[ALL], muG=mu[ALL];
    int sumL=0, lmin=99; int lv[MAXN]; for(int s=0;s<n;s++){ lv[s]=al[adj[s]]; sumL+=lv[s]; if(lv[s]<lmin) lmin=lv[s]; }
    U Ml=0; for(int s=0;s<n;s++) if(lv[s]==lmin) Ml|=1u<<s;
    int hasC4=0; for(int u=0;u<n&&!hasC4;u++) for(int w=u+1;w<n;w++) if(POP(adj[u]&adj[w])>=2){hasC4=1;break;}
    U Ad=0,AD=0,A2=0,Ale2=0; for(int s=0;s<n;s++){ if(deg[s]==dmin)Ad|=1u<<s; if(deg[s]==dmax)AD|=1u<<s; if(deg[s]==2)A2|=1u<<s; if(deg[s]<=2)Ale2|=1u<<s; }
    U NA2=0; for(U R=A2;R;R&=R-1) NA2|=adj[LOW(R)];
    U NAd=0; for(U R=Ad;R;R&=R-1) NAd|=adj[LOW(R)];
    int mult=0; for(int i=0;i<n;){int j=i; while(j<n&&sd[j]==sd[i]) j++; if(j-i>mult) mult=j-i; i=j;}
    int f1=0; for(int s=0;s<n;s++) if(deg[s]==1) f1++;
    int annih=0,sacc=0; while(annih<n && sacc+sd[annih]<=m){sacc+=sd[annih];annih++;}
    // Szekeres-Wilf of complement (degeneracy)
    int SWc=0; { U S=ALL; while(S){ int bv=-1,bd=99; for(U R=S;R;R&=R-1){int v=LOW(R); int d=POP(cadj[v]&S); if(d<bd){bd=d;bv=v;}} if(bd>SWc) SWc=bd; S&=~(1u<<bv);} }
    if(getenv("DBG")){ printf("%s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",line,gam2,gamt,Ls,idom,tree,forest,bmax,pathn,kappa,alpha,muG,hp,SWc,pathcover(adj),demax); return; }
    // ---- conjectures ----
    // 111
    { U S=0; int cmax=-1; for(int s=0;s<n;s++){int d=POP(cadj[s]); if(d>cmax){cmax=d;S=0;} if(d==cmax) S|=1u<<s;}
      U NS=0; for(U R=S;R;R&=R-1) NS|=cadj[LOW(R)];
      long num=(long)n+(long)POP(NS)*(sumL-n); long rhs = (num>=0)?(num+n-1)/n : -((-num)/n);
      track(111,rhs-alpha); if(alpha>rhs) report("111","alpha=%d rhs=%ld",alpha,rhs); }
    // 133
    if(!hasC4){ track(133,(double)pathn-rad-(double)sumL/n); if((long)n*pathn < (long)n*rad+sumL) report("133","path=%d rad=%d lavg=%d/%d",pathn,rad,sumL,n); }
    else if(pathn<rad+1) report("133","C4 branch path=%d rad=%d",pathn,rad);
    // 137
    if(n>=2 && pathn<4){ int pc = hampath_c()?1:pathcover(cadj); track(137,pathn-4.0/pc); if((long)pathn*pc<4) report("137","path=%d pc(Gc)=%d",pathn,pc); }
    // 157
    { int maxE=0; for(int v=0;v<n;v++) if(ecc[v]==rad){ U R=0; for(int t=0;t<n;t++) if(dist[v][t]==rad) R|=1u<<t; if(ec[R]>maxE) maxE=ec[R]; }
      int d=Ls-f1; track(157,d-sqrt(2.0*maxE)); if(d<0 || d*d<2*maxE) report("157","Ls=%d f1=%d maxE=%d",Ls,f1,maxE); }
    if(n>=2){
      track(169,Ls-(1+demax-demin)); if(1+demax-demin>Ls) report("169","Ls=%d demax=%d demin=%d",Ls,demax,demin);
      track(177,Ls+bmax-2*alpha-sigma); if(2*alpha+sigma>Ls+bmax) report("177","Ls=%d b=%d alpha=%d sigma=%d",Ls,bmax,alpha,sigma);
      track(180,Ls+bmax-1-alpha-demax); if(1+alpha+demax>Ls+bmax) report("180","Ls=%d b=%d alpha=%d demax=%d",Ls,bmax,alpha,demax);
      { int D2=0,r2=99; for(int s=0;s<n;s++){ int c=0; for(int t=0;t<n;t++) if(t!=s&&dist[s][t]<=2) c++; if(c>D2)D2=c; int e2=(ecc[s]+1)/2; if(e2<r2) r2=e2; }
        track(183,Ls+bmax-D2-2*r2); if(D2+2*r2>Ls+bmax) report("183","Ls=%d b=%d D2=%d rad2=%d",Ls,bmax,D2,r2); }
      if(!hp && demax<=1+sigma) report("189","demax=%d sigma=%d",demax,sigma);
      if(!hp && Ls+1<=2*sigma) report("190","Ls=%d sigma=%d",Ls,sigma);
      if(!hp && tree-2<=kappa) report("199","tree=%d kappa=%d",tree,kappa);
      // 40
      { int need=forest; // ceil((p+b+1)/2) <= forest  <=> p+b+1 <= 2*forest
        int p = hp?1:-1; if(p<0 && bmax+1+2>2*need) p=pathcover(adj); if(p<0) p=2; // lower bound 2 suffices when not computed
        if(!hp) p=pathcover(adj); track(40,2*need-p-bmax-1); if(p+bmax+1>2*need){ if(p+bmax+1>2*need) report("40","p=%d b=%d forest=%d",p,bmax,forest);} }
    }
    if(dmin>0) track(84,tree-2.0*rad/dmin); if(dmin>0 && 2*rad > tree*dmin) report("84","tree=%d rad=%d delta=%d",tree,rad,dmin);
    if(n>2){
      track(298,annih+(hasC4?0:1)-gamt); if(gamt>annih+(hasC4?0:1)) report("298","gt=%d a=%d C4=%d",gamt,annih,hasC4);
      { int tv[MAXN]; for(int s=0;s<n;s++){int t=0; for(U R=adj[s];R;R&=R-1) t+=POP(adj[s]&adj[LOW(R)]); tv[s]=t/2;}
        int distinct=0; for(int s=0;s<n;s++){int dup=0; for(int r=0;r<s;r++) if(tv[r]==tv[s]) dup=1; if(!dup) distinct++;}
        track(384,n-(distinct+1)/2-gam2); if(gam2 > n-(distinct+1)/2) report("384","g2=%d T=%d",gam2,distinct); }
      if(n%4==0){ int q=sd[n/4-1]; track(389,mult*(q+POP(Ale2))-1-gam2); if(gam2 > mult*(q+POP(Ale2))-1) report("389","g2=%d mult=%d q=%d A2=%d",gam2,mult,q,POP(Ale2)); }
      track(392,muG+mu[NA2]+POP(Ad)-gam2); if(gam2 > muG+mu[NA2]+POP(Ad)) report("392","e g2=%d mu=%d muNA2=%d Ad=%d",gam2,muG,mu[NA2],POP(Ad));
      { int cnt1=0; for(int s=0;s<n;s++) if(POP(adj[s]&NAd)==1) cnt1++; track(393,muG+mu[NA2]+cnt1-gam2); if(gam2 > muG+mu[NA2]+cnt1) report("393","(392f) g2=%d mu=%d muNA2=%d cnt=%d",gam2,muG,mu[NA2],cnt1); }
      track(394,muG+ec[A2]+POP(Ml)-gam2); if(gam2 > muG+ec[A2]+POP(Ml)) report("394","g2=%d mu=%d EA2=%d M=%d",gam2,muG,ec[A2],POP(Ml));
      track(395,mult+mu[ALL&~Ad]+mu[NA2]-gam2); if(gam2 > mult+mu[ALL&~Ad]+mu[NA2]) report("395","(395a) g2=%d mult=%d",gam2,mult);
      { int WP=0; for(int k=1;k<=n;k++) if(k+sd[k-1]<=n) WP=k; track(399,(2.0*WP+6*POP(Ml))/3-gam2); if(3*gam2 > 2*WP+6*POP(Ml)) report("399","(399c) g2=%d WP=%d M=%d",gam2,WP,POP(Ml)); }
      { int iso=0; for(U R=Ad;R;R&=R-1) if(!(adj[LOW(R)]&Ad)) iso++; int c1=0; for(int s=0;s<n;s++) if(POP(adj[s]&AD)==1) c1++;
        track(402,2*(iso+c1+gamt)-gam2); if(gam2 > 2*(iso+c1+gamt)) report("402","g2=%d iso=%d c1=%d gt=%d",gam2,iso,c1,gamt); }
    }
    if(n>3){
      int E=ec[NAd]; int rhs0=al[ALL&~Ad];
      { int p_=hp?1:pathcover(adj); track(418,rhs0+E*p_-idom); } if(idom > rhs0 + E*1){ int p=hp?1:pathcover(adj); if(idom > rhs0+E*p) report("418","(418b) i=%d alphaVA=%d E=%d p=%d",idom,rhs0,E,p); }
      { U NB=B; for(U R=B;R;R&=R-1) NB|=adj[LOW(R)]; int c=ncomp[NB]; track(434,SWc-c+2-idom); if(idom > SWc-c+2) report("434","(434d) i=%d SWc=%d comps=%d",idom,SWc,c); }
      { int ec2=0; for(int s=0;s<n;s++) if(!((center>>s)&1)){ int d=99; for(U R=center;R;R&=R-1) if(dist[s][LOW(R)]<d) d=dist[s][LOW(R)]; if(d>ec2) ec2=d; }
        track(435,SWc-ec2+2-idom); if(idom > SWc-ec2+2) report("435","(434e) i=%d SWc=%d eccC=%d",idom,SWc,ec2); }
    }
  }

static void encode(char*out){ out[0]=63+n; int k=1,bit=5,v=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++){ if((adj[i]>>j)&1) v|=1<<bit; bit--; if(bit<0){out[k++]=63+v;v=0;bit=5;} } if(bit<5) out[k++]=63+v; out[k]=0; }
#ifdef SEARCH
static uint64_t rs=88172645463325252ULL; static uint64_t rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double U01(void){return (rnd()>>11)*(1.0/9007199254740992.0);}
static int isconn(void){U s=1,f=1; while(f){U nf=0; for(U R=f;R;R&=R-1) nf|=adj[LOW(R)]; nf&=~s; s|=nf; f=nf;} return s==ALL;}
static void setup(void){ ALL=(1u<<n)-1; m=0; for(int i=0;i<n;i++){deg[i]=POP(adj[i]); m+=deg[i]; cadj[i]=ALL&~adj[i]&~(1u<<i);} m/=2; }
static double score(int K){ for(int k=0;k<1000;k++) cursl[k]=1e9; setup(); encode(line); evaluate(); return cursl[K]; }
int main(int argc,char**argv){
  int K=atoi(argv[1]), nmin=atoi(argv[2]), nmax=atoi(argv[3]); long iters=atol(argv[4]); rs^=atol(argv[5])*2654435761ULL;
  for(int k=0;k<1000;k++) minsl[k]=1e9;
  double best=1e9; long restarts=0;
  while(1){
    restarts++; n=nmin+rnd()%(nmax-nmin+1); memset(adj,0,sizeof adj);
    for(int v=1;v<n;v++){int u=rnd()%v; adj[u]|=1u<<v; adj[v]|=1u<<u;}
    double p=U01()*0.5; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(U01()<p){adj[i]|=1u<<j;adj[j]|=1u<<i;}
    double cur=score(K); double T=1.0;
    for(long it=0; it<iters; it++){
      int i=rnd()%n,j=rnd()%n; if(i==j) continue;
      adj[i]^=1u<<j; adj[j]^=1u<<i; ALL=(1u<<n)-1;
      if(!isconn()){adj[i]^=1u<<j; adj[j]^=1u<<i; continue;}
      double s2=score(K);
      if(s2<=cur || U01()<exp(-(s2-cur)/T)){ cur=s2; if(cur<best){best=cur;} if(cur<0){ printf("VIOLATION C%d slack=%f %s\n",K,cur,line); fflush(stdout); } }
      else { adj[i]^=1u<<j; adj[j]^=1u<<i; }
      T*=0.999; if(T<0.05) T=0.05;
    }
    if(restarts%5==0){ fprintf(stderr,"C%d restarts=%ld best=%f\n",K,restarts,best); }
  }
}
#else
int main(void){ for(int k=0;k<1000;k++) minsl[k]=1e9;
  while(fgets(line,sizeof line,stdin)){
    line[strcspn(line,"\n")]=0; if(!line[0]||line[0]=='>') continue; if(!parse(line)) continue;
    evaluate(); continue;
    cnt++; int N=1<<n;
    // subset DPs
    ec[0]=0; conn[0]=0; al[0]=0; mu[0]=0; bip[0]=1; ncomp[0]=0; ends[0]=0;
    int gam2=99,gamt=99,gamc=99,idom=99,tree=0,forest=0,bmax=0,pathn=0,kappa=n-1;
    for(int S=1;S<N;S++){
      int v=LOW(S); U Sv=S&~(1u<<v);
      ec[S]=ec[Sv]+POP(adj[v]&Sv);
      // component of v within S
      U c=1u<<v,f=c; while(f){U nf=0; for(U R=f;R;R&=R-1) nf|=adj[LOW(R)]; nf&=S&~c; c|=nf; f=nf;}
      ncomp[S]=1+ncomp[S&~c]; conn[S]=(c==(U)S);
      al[S]=al[Sv]; { int t=1+al[S&~adj[v]&~(1u<<v)]; if(t>al[S]) al[S]=t; }
      mu[S]=mu[Sv]; for(U R=adj[v]&Sv;R;R&=R-1){int u=LOW(R); int t=1+mu[Sv&~(1u<<u)]; if(t>mu[S]) mu[S]=t;}
      // bipartite: S bipartite iff each component 2-colourable; test component c by BFS colouring
      { int ok=1; U col0=1u<<v,col1=0,fr=1u<<v,seen=1u<<v; int side=0;
        while(fr&&ok){U nx=0; for(U R=fr;R;R&=R-1) nx|=adj[LOW(R)]&S;
          if(side==0){ if(nx&col0) ok=0; col1|=nx&~seen; } else { if(nx&col1) ok=0; col0|=nx&~seen; }
          fr=nx&~seen; seen|=nx; side^=1; }
        bip[S]=ok && bip[S&~c]; }
      if(!(S&(S-1))) ends[S]=S; else { U r=0; for(U R=S;R;R&=R-1){int w=LOW(R); if(adj[w]&ends[S&~(1u<<w)]) r|=1u<<w;} ends[S]=r; }
      int sz=POP(S);
      U one=0,two=0,nb=0; for(U R=S;R;R&=R-1){U a=adj[LOW(R)]; two|=one&a; one|=a; nb|=a;}
      if(((ALL&~S)&~two)==0 && sz<gam2) gam2=sz;
      if(nb==ALL && sz<gamt) gamt=sz;
      if(((S|nb)==ALL)){ if(conn[S]&&sz<gamc) gamc=sz; if(ec[S]==0&&sz<idom) idom=sz; }
      if(conn[S]&&ec[S]==sz-1){ if(sz>tree) tree=sz; int mx=0; for(U R=S;R;R&=R-1) if(POP(adj[LOW(R)]&S)>2) mx=1; if(!mx&&sz>pathn) pathn=sz; }
      if(ec[S]==sz-ncomp[S] && sz>forest) forest=sz;
      if(bip[S]&&sz>bmax) bmax=sz;
    }
    if(!conn[ALL]) continue;
    for(int S=0;S<N;S++){ U T=ALL&~S; if(POP(T)>=2 && !conn[T] && POP(S)<kappa) kappa=POP(S); }
    int hp = ends[ALL]!=0;
    // distances
    for(int s=0;s<n;s++){ for(int t=0;t<n;t++) dist[s][t]=-1; dist[s][s]=0; U seen=1u<<s,fr=seen; int d=0;
      while(fr){ d++; U nx=0; for(U R=fr;R;R&=R-1) nx|=adj[LOW(R)]; nx&=~seen; for(U R=nx;R;R&=R-1) dist[s][LOW(R)]=d; seen|=nx; fr=nx; } }
    int ecc[MAXN],rad=99,diam=0; for(int s=0;s<n;s++){int e=0; for(int t=0;t<n;t++) if(dist[s][t]>e) e=dist[s][t]; ecc[s]=e; if(e<rad)rad=e; if(e>diam)diam=e;}
    U center=0,B=0; for(int s=0;s<n;s++){ if(ecc[s]==rad) center|=1u<<s; if(ecc[s]==diam) B|=1u<<s; }
    int de[MAXN],demax=0,demin=99; for(int s=0;s<n;s++){int c=0; for(int t=0;t<n;t++) if(dist[s][t]%2==0) c++; de[s]=c; if(c>demax)demax=c; if(c<demin)demin=c;}
    int sd[MAXN]; memcpy(sd,deg,sizeof(int)*n); qsort(sd,n,sizeof(int),cmpi);
    int dmin=sd[0], dmax=sd[n-1], sigma=(n>=2)?sd[1]:0;
    int Ls = (n==2)?2:(n==1?0:n-gamc);
    int alpha=al[ALL], muG=mu[ALL];
    int sumL=0, lmin=99; int lv[MAXN]; for(int s=0;s<n;s++){ lv[s]=al[adj[s]]; sumL+=lv[s]; if(lv[s]<lmin) lmin=lv[s]; }
    U Ml=0; for(int s=0;s<n;s++) if(lv[s]==lmin) Ml|=1u<<s;
    int hasC4=0; for(int u=0;u<n&&!hasC4;u++) for(int w=u+1;w<n;w++) if(POP(adj[u]&adj[w])>=2){hasC4=1;break;}
    U Ad=0,AD=0,A2=0,Ale2=0; for(int s=0;s<n;s++){ if(deg[s]==dmin)Ad|=1u<<s; if(deg[s]==dmax)AD|=1u<<s; if(deg[s]==2)A2|=1u<<s; if(deg[s]<=2)Ale2|=1u<<s; }
    U NA2=0; for(U R=A2;R;R&=R-1) NA2|=adj[LOW(R)];
    U NAd=0; for(U R=Ad;R;R&=R-1) NAd|=adj[LOW(R)];
    int mult=0; for(int i=0;i<n;){int j=i; while(j<n&&sd[j]==sd[i]) j++; if(j-i>mult) mult=j-i; i=j;}
    int f1=0; for(int s=0;s<n;s++) if(deg[s]==1) f1++;
    int annih=0,sacc=0; while(annih<n && sacc+sd[annih]<=m){sacc+=sd[annih];annih++;}
    // Szekeres-Wilf of complement (degeneracy)
    int SWc=0; { U S=ALL; while(S){ int bv=-1,bd=99; for(U R=S;R;R&=R-1){int v=LOW(R); int d=POP(cadj[v]&S); if(d<bd){bd=d;bv=v;}} if(bd>SWc) SWc=bd; S&=~(1u<<bv);} }
    if(getenv("DBG")){ printf("%s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",line,gam2,gamt,Ls,idom,tree,forest,bmax,pathn,kappa,alpha,muG,hp,SWc,pathcover(adj),demax); continue; }
    // ---- conjectures ----
    // 111
    { U S=0; int cmax=-1; for(int s=0;s<n;s++){int d=POP(cadj[s]); if(d>cmax){cmax=d;S=0;} if(d==cmax) S|=1u<<s;}
      U NS=0; for(U R=S;R;R&=R-1) NS|=cadj[LOW(R)];
      long num=(long)n+(long)POP(NS)*(sumL-n); long rhs = (num>=0)?(num+n-1)/n : -((-num)/n);
      track(111,rhs-alpha); if(alpha>rhs) report("111","alpha=%d rhs=%ld",alpha,rhs); }
    // 133
    if(!hasC4){ track(133,(double)pathn-rad-(double)sumL/n); if((long)n*pathn < (long)n*rad+sumL) report("133","path=%d rad=%d lavg=%d/%d",pathn,rad,sumL,n); }
    else if(pathn<rad+1) report("133","C4 branch path=%d rad=%d",pathn,rad);
    // 137
    if(n>=2 && pathn<4){ int pc = hampath_c()?1:pathcover(cadj); track(137,pathn-4.0/pc); if((long)pathn*pc<4) report("137","path=%d pc(Gc)=%d",pathn,pc); }
    // 157
    { int maxE=0; for(int v=0;v<n;v++) if(ecc[v]==rad){ U R=0; for(int t=0;t<n;t++) if(dist[v][t]==rad) R|=1u<<t; if(ec[R]>maxE) maxE=ec[R]; }
      int d=Ls-f1; track(157,d-sqrt(2.0*maxE)); if(d<0 || d*d<2*maxE) report("157","Ls=%d f1=%d maxE=%d",Ls,f1,maxE); }
    if(n>=2){
      track(169,Ls-(1+demax-demin)); if(1+demax-demin>Ls) report("169","Ls=%d demax=%d demin=%d",Ls,demax,demin);
      track(177,Ls+bmax-2*alpha-sigma); if(2*alpha+sigma>Ls+bmax) report("177","Ls=%d b=%d alpha=%d sigma=%d",Ls,bmax,alpha,sigma);
      track(180,Ls+bmax-1-alpha-demax); if(1+alpha+demax>Ls+bmax) report("180","Ls=%d b=%d alpha=%d demax=%d",Ls,bmax,alpha,demax);
      { int D2=0,r2=99; for(int s=0;s<n;s++){ int c=0; for(int t=0;t<n;t++) if(t!=s&&dist[s][t]<=2) c++; if(c>D2)D2=c; int e2=(ecc[s]+1)/2; if(e2<r2) r2=e2; }
        track(183,Ls+bmax-D2-2*r2); if(D2+2*r2>Ls+bmax) report("183","Ls=%d b=%d D2=%d rad2=%d",Ls,bmax,D2,r2); }
      if(!hp && demax<=1+sigma) report("189","demax=%d sigma=%d",demax,sigma);
      if(!hp && Ls+1<=2*sigma) report("190","Ls=%d sigma=%d",Ls,sigma);
      if(!hp && tree-2<=kappa) report("199","tree=%d kappa=%d",tree,kappa);
      // 40
      { int need=forest; // ceil((p+b+1)/2) <= forest  <=> p+b+1 <= 2*forest
        int p = hp?1:-1; if(p<0 && bmax+1+2>2*need) p=pathcover(adj); if(p<0) p=2; // lower bound 2 suffices when not computed
        if(!hp) p=pathcover(adj); track(40,2*need-p-bmax-1); if(p+bmax+1>2*need){ if(p+bmax+1>2*need) report("40","p=%d b=%d forest=%d",p,bmax,forest);} }
    }
    if(dmin>0) track(84,tree-2.0*rad/dmin); if(dmin>0 && 2*rad > tree*dmin) report("84","tree=%d rad=%d delta=%d",tree,rad,dmin);
    if(n>2){
      track(298,annih+(hasC4?0:1)-gamt); if(gamt>annih+(hasC4?0:1)) report("298","gt=%d a=%d C4=%d",gamt,annih,hasC4);
      { int tv[MAXN]; for(int s=0;s<n;s++){int t=0; for(U R=adj[s];R;R&=R-1) t+=POP(adj[s]&adj[LOW(R)]); tv[s]=t/2;}
        int distinct=0; for(int s=0;s<n;s++){int dup=0; for(int r=0;r<s;r++) if(tv[r]==tv[s]) dup=1; if(!dup) distinct++;}
        track(384,n-(distinct+1)/2-gam2); if(gam2 > n-(distinct+1)/2) report("384","g2=%d T=%d",gam2,distinct); }
      if(n%4==0){ int q=sd[n/4-1]; track(389,mult*(q+POP(Ale2))-1-gam2); if(gam2 > mult*(q+POP(Ale2))-1) report("389","g2=%d mult=%d q=%d A2=%d",gam2,mult,q,POP(Ale2)); }
      track(392,muG+mu[NA2]+POP(Ad)-gam2); if(gam2 > muG+mu[NA2]+POP(Ad)) report("392","e g2=%d mu=%d muNA2=%d Ad=%d",gam2,muG,mu[NA2],POP(Ad));
      { int cnt1=0; for(int s=0;s<n;s++) if(POP(adj[s]&NAd)==1) cnt1++; track(393,muG+mu[NA2]+cnt1-gam2); if(gam2 > muG+mu[NA2]+cnt1) report("393","(392f) g2=%d mu=%d muNA2=%d cnt=%d",gam2,muG,mu[NA2],cnt1); }
      track(394,muG+ec[A2]+POP(Ml)-gam2); if(gam2 > muG+ec[A2]+POP(Ml)) report("394","g2=%d mu=%d EA2=%d M=%d",gam2,muG,ec[A2],POP(Ml));
      track(395,mult+mu[ALL&~Ad]+mu[NA2]-gam2); if(gam2 > mult+mu[ALL&~Ad]+mu[NA2]) report("395","(395a) g2=%d mult=%d",gam2,mult);
      { int WP=0; for(int k=1;k<=n;k++) if(k+sd[k-1]<=n) WP=k; track(399,(2.0*WP+6*POP(Ml))/3-gam2); if(3*gam2 > 2*WP+6*POP(Ml)) report("399","(399c) g2=%d WP=%d M=%d",gam2,WP,POP(Ml)); }
      { int iso=0; for(U R=Ad;R;R&=R-1) if(!(adj[LOW(R)]&Ad)) iso++; int c1=0; for(int s=0;s<n;s++) if(POP(adj[s]&AD)==1) c1++;
        track(402,2*(iso+c1+gamt)-gam2); if(gam2 > 2*(iso+c1+gamt)) report("402","g2=%d iso=%d c1=%d gt=%d",gam2,iso,c1,gamt); }
    }
    if(n>3){
      int E=ec[NAd]; int rhs0=al[ALL&~Ad];
      { int p_=hp?1:pathcover(adj); track(418,rhs0+E*p_-idom); } if(idom > rhs0 + E*1){ int p=hp?1:pathcover(adj); if(idom > rhs0+E*p) report("418","(418b) i=%d alphaVA=%d E=%d p=%d",idom,rhs0,E,p); }
      { U NB=B; for(U R=B;R;R&=R-1) NB|=adj[LOW(R)]; int c=ncomp[NB]; track(434,SWc-c+2-idom); if(idom > SWc-c+2) report("434","(434d) i=%d SWc=%d comps=%d",idom,SWc,c); }
      { int ec2=0; for(int s=0;s<n;s++) if(!((center>>s)&1)){ int d=99; for(U R=center;R;R&=R-1) if(dist[s][LOW(R)]<d) d=dist[s][LOW(R)]; if(d>ec2) ec2=d; }
        track(435,SWc-ec2+2-idom); if(idom > SWc-ec2+2) report("435","(434e) i=%d SWc=%d eccC=%d",idom,SWc,ec2); }
    }
  }
  fprintf(stderr,"graphs=%ld\n",cnt);
  for(int k=0;k<1000;k++) if(used[k]) fprintf(stderr,"  conj %d: viol=%ld minslack=%.4f tight=%ld arg=%s\n",k,viol[k],minsl[k],tight[k],argm[k]);
  return 0;
}

#endif
