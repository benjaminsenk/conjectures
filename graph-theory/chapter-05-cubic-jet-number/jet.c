/* Jet and counter-independence conjectures from Fajtlowicz's Written on the Wall.
   Sp(X) = union of open neighbourhoods of X.  X independent is counter-independent if V \ Sp(X) is
   independent; a jet if moreover V \ Sp(X) is a maximum independent set.
   ci(G) = min |X| over counter-independent X, jet(G) = min |X| over jets (X nonempty, n>=1).
   Red pairs: distance exactly 2 in G; blue pairs: distance >= 3 or different components.
   Modes (graph6 on stdin):
     777 : G cubic. Check jet(G) <= ceil(n/4).
     878 : G cubic triangle-free. Check omega(Red) >= 1 + ci(complement of Red).
     870 : G triangle-free. Check jet(complement of Red) <= pi(n).
     836 : G triangle-free. Check omega(Red) <= (1 + jet(Blue)) * residue(Blue).
   Prints violations; summary with minimum slack on stderr. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t U;
#define PC __builtin_popcount
static int n;
static int best;
static void misr(const U*a,U cand,int sz){
    if(!cand){if(sz>best)best=sz;return;}
    if(sz+PC(cand)<=best)return;
    int bv=-1,bd=99; U c=cand;
    while(c){int u=__builtin_ctz(c);c&=c-1;int d=PC(a[u]&cand);if(d<bd){bd=d;bv=u;if(d<=1)break;}}
    misr(a,cand&~(a[bv]|(1u<<bv)),sz+1);
    if(bd>=1) misr(a,cand&~(1u<<bv),sz);
}
static int alpha(const U*a){best=0;misr(a,(n==32)?~0u:((1u<<n)-1),0);return best;}
static int omega(const U*a){U c[32];U all=(n==32)?~0u:((1u<<n)-1);for(int i=0;i<n;i++)c[i]=all&~a[i]&~(1u<<i);return alpha(c);}
static int isindep(const U*a,U S){U s=S;while(s){int u=__builtin_ctz(s);s&=s-1;if(a[u]&S)return 0;}return 1;}
/* search independent X of size exactly k (vertices > last), test predicate */
static const U*GA; static int needA; static int found; static U ALL;
static int test(U X){
    U sp=0,x=X; while(x){int u=__builtin_ctz(x);x&=x-1;sp|=GA[u];}
    U rest=ALL&~sp;
    if(!isindep(GA,rest))return 0;
    if(needA>=0 && PC(rest)!=needA)return 0;
    return 1;
}
static void rec(U X,int start,int k,U forb){
    if(found)return;
    if(k==0){if(test(X))found=1;return;}
    for(int v=start;v<n && !found;v++){ if(forb>>v&1)continue; if(n-v<k)break; rec(X|(1u<<v),v+1,k-1,forb|GA[v]); }
}
/* min size of X: counter-independent (jet=0) or jet (jet=1) */
static int minX(const U*a,int jet){
    GA=a; ALL=(n==32)?~0u:((1u<<n)-1); needA= jet? alpha(a): -1;
    for(int k=0;k<=n;k++){ if(k==0 && n>0){ /* X empty: rest = V */ int ok=isindep(a,ALL)&&(needA<0||needA==n); if(ok) return 0; continue;}
        found=0; rec(0,0,k,0); if(found) return k; }
    return -1;
}
static int residue(int*deg){ int d[32]; int m=n; memcpy(d,deg,sizeof(int)*n);
    while(1){ /* sort desc */ for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(d[j]>d[i]){int t=d[i];d[i]=d[j];d[j]=t;}
        if(m==0||d[0]==0) return m; int k=d[0]; for(int i=1;i<=k;i++)d[i]--; for(int i=0;i<m-1;i++)d[i]=d[i+1]; m--; } }
static int primepi(int x){int c=0;for(int p=2;p<=x;p++){int ok=1;for(int q=2;q*q<=p;q++)if(p%q==0){ok=0;break;}c+=ok;}return c;}
int main(int argc,char**argv){
    int mode=atoi(argv[1]); char s[512]; long cnt=0,viol=0; long minslack=1<<30;
    while(fgets(s,sizeof s,stdin)){
        int L=strlen(s); while(L&&(s[L-1]=='\n'||s[L-1]=='\r'))s[--L]=0; if(!L)continue;
        n=s[0]-63; U adj[32]; memset(adj,0,sizeof adj);
        int k=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=(s[1+k/6]-63)>>(5-k%6)&1;k++;if(b){adj[i]|=1u<<j;adj[j]|=1u<<i;}}
        cnt++;
        int D[32][32];
        for(int v=0;v<n;v++){for(int x=0;x<n;x++)D[v][x]=999;D[v][v]=0;int q[32],h=0,t=0;q[t++]=v;
            while(h<t){int u=q[h++];U a=adj[u];while(a){int x=__builtin_ctz(a);a&=a-1;if(D[v][x]==999){D[v][x]=D[v][u]+1;q[t++]=x;}}}}
        U red[32],blue[32],cred[32]; U all=(n==32)?~0u:((1u<<n)-1);
        for(int i=0;i<n;i++){red[i]=blue[i]=0;for(int j=0;j<n;j++)if(j!=i){if(D[i][j]==2)red[i]|=1u<<j;if(D[i][j]>=3)blue[i]|=1u<<j;}
            cred[i]=all&~red[i]&~(1u<<i);}
        long slack; char info[128];
        if(mode==777){int j=minX(adj,1); slack=(n+3)/4-j; sprintf(info,"jet=%d ceil(n/4)=%d alpha=%d",j,(n+3)/4,alpha(adj));}
        else if(mode==878){int w=omega(red),c=minX(cred,0); slack=w-1-c; sprintf(info,"omega_red=%d ci(compl red)=%d",w,c);}
        else if(mode==870){int j=minX(cred,1); slack=primepi(n)-j; sprintf(info,"jet(compl red)=%d pi(n)=%d",j,primepi(n));}
        else {int w=omega(red); int deg[32]; for(int i=0;i<n;i++)deg[i]=PC(blue[i]); int r=residue(deg); int j=minX(blue,1);
              slack=(long)(1+j)*r-w; sprintf(info,"omega_red=%d jet_blue=%d residue_blue=%d",w,j,r);}
        if(slack<minslack)minslack=slack;
        if(slack<0){viol++;printf("%d %s n=%d %s\n",mode,s,n,info);fflush(stdout);}
    }
    fprintf(stderr,"mode %d: %ld graphs, %ld violations, min slack %ld\n",mode,cnt,viol,minslack);
}
