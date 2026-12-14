/* Screen cubic graphs (graph6 on stdin) for Written on the Wall 766, 766-even, 767, 768, 773.
   766 : alpha >= min_v w(v) - min_v hodd(v)      w = #vertices at odd distance, hodd = horizontal edges at odd distance
   766e: alpha >= min_v e(v) - min_v heven(v)     e = #vertices at even distance (incl v)
   767 : alpha >= avg e(v) - avg heven(v)
   768 : alpha >= avg e(v) - min h(v)              h = all v-horizontal edges
   773 : rad <= (n - ceil(n/4))/2
   Prints each violating graph with its tag; prints min slack (scaled by n where averages occur) at the end. */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t U;
static int n; static U adj[32];
static int best;
static void mis(U cand, int sz){
    if(!cand){ if(sz>best) best=sz; return; }
    if(sz+__builtin_popcount(cand)<=best) return;
    int v=__builtin_ctz(cand);
    /* pick vertex of min degree in cand for branching: if deg<=1 take it */
    int bv=v, bd=99; U c=cand;
    while(c){ int u=__builtin_ctz(c); c&=c-1; int d=__builtin_popcount(adj[u]&cand); if(d<bd){bd=d;bv=u; if(d<=1)break;} }
    if(bd<=1){ mis(cand&~(adj[bv]|(1u<<bv)), sz+1); return; }
    mis(cand&~(adj[bv]|(1u<<bv)), sz+1);
    /* branch excluding bv: then some neighbour must be taken (else bv could be added) */
    mis(cand&~(1u<<bv), sz);
}
int main(){
    char s[256]; long cnt=0;
    long min766=1<<30,min766e=1<<30,min767=1L<<40,min768=1L<<40,min773=1<<30;
    long v766=0,v766e=0,v767=0,v768=0,v773=0;
    while(fgets(s,sizeof s,stdin)){
        int L=strlen(s); while(L&&(s[L-1]=='\n'||s[L-1]=='\r'))s[--L]=0; if(!L)continue;
        n=s[0]-63; memset(adj,0,sizeof adj);
        int k=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int b=(s[1+k/6]-63)>>(5-k%6)&1; k++; if(b){adj[i]|=1u<<j;adj[j]|=1u<<i;} }
        cnt++;
        int D[32][32];
        for(int v=0;v<n;v++){ for(int x=0;x<n;x++)D[v][x]=-1; D[v][v]=0; int q[32],h=0,t=0; q[t++]=v;
            while(h<t){int u=q[h++]; U a=adj[u]; while(a){int x=__builtin_ctz(a);a&=a-1; if(D[v][x]<0){D[v][x]=D[v][u]+1;q[t++]=x;}}} }
        int minw=99,mine=99,minho=999,minhe=999,minh=999,rad=99; long sume=0,sumhe=0;
        for(int v=0;v<n;v++){
            int e=0,ecc=0; for(int x=0;x<n;x++){ if(D[v][x]%2==0)e++; if(D[v][x]>ecc)ecc=D[v][x]; }
            int ho=0,he=0;
            for(int a=0;a<n;a++){U m=adj[a]&~((2u<<a)-1); while(m){int b=__builtin_ctz(m);m&=m-1; if(D[v][a]==D[v][b]){ if(D[v][a]%2)ho++; else he++; }}}
            int w=n-e;
            if(w<minw)minw=w; if(e<mine)mine=e; if(ho<minho)minho=ho; if(he<minhe)minhe=he; if(ho+he<minh)minh=ho+he; if(ecc<rad)rad=ecc;
            sume+=e; sumhe+=he;
        }
        best=0; mis((n==32)?0xffffffffu:((1u<<n)-1),0); int al=best;
        long s766=al-(minw-minho), s766e=al-(mine-minhe), s767=(long)n*al-(sume-sumhe), s768=(long)n*al-(sume-(long)n*minh);
        int res=(n+3)/4; long s773=(n-res)-2*rad; /* 2*slack */
        if(s766<min766)min766=s766; if(s766e<min766e)min766e=s766e; if(s767<min767)min767=s767; if(s768<min768)min768=s768; if(s773<min773)min773=s773;
        if(s766<0){v766++;printf("766 %s alpha=%d minw=%d minhodd=%d\n",s,al,minw,minho);}
        if(s766e<0){v766e++;printf("766e %s alpha=%d mine=%d minheven=%d\n",s,al,mine,minhe);}
        if(s767<0){v767++;printf("767 %s alpha=%d sume=%ld sumheven=%ld\n",s,al,sume,sumhe);}
        if(s768<0){v768++;printf("768 %s alpha=%d sume=%ld minh=%d\n",s,al,sume,minh);}
        if(s773<0){v773++;printf("773 %s rad=%d\n",s,rad);}
        fflush(stdout);
    }
    fprintf(stderr,"%ld graphs; violations 766:%ld 766e:%ld 767:%ld 768:%ld 773:%ld; minslack 766:%ld 766e:%ld 767(xn):%ld 768(xn):%ld 773(x2):%ld\n",
        cnt,v766,v766e,v767,v768,v773,min766,min766e,min767,min768,min773);
}
