// Exact maximum independent set by branch and bound (n <= 128), graph6 on stdin.
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 W;
static int n; static W adj[128]; static int best; static W bestset; static long nodes;
static int pc(W x){ return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64)); }
static int lowb(W x){ uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64)); }
static int ub(W R){ // |R| - greedy matching size  (valid upper bound on alpha(G[R]))
  W left=R; int m=0;
  while(left){ int v=lowb(left); left&=~((W)1<<v); W nb=adj[v]&left; if(nb){ int u=lowb(nb); left&=~((W)1<<u); m++; } }
  return pc(R)-m; }
static void rec(W R, W cur, int sz){
  nodes++;
  // reductions: vertices of degree 0 or 1 in R can be taken
  for(;;){ int done=1; for(W t=R;t;){ int v=lowb(t); t&=~((W)1<<v); int d=pc(adj[v]&R); if(d<=1){ cur|=(W)1<<v; sz++; R&=~(adj[v]|((W)1<<v)); done=0; break; } } if(done) break; }
  if(!R){ if(sz>best){best=sz; bestset=cur;} return; }
  if(sz+ub(R)<=best) return;
  int bv=-1,bd=-1; for(W t=R;t;){ int v=lowb(t); t&=~((W)1<<v); int d=pc(adj[v]&R); if(d>bd){bd=d;bv=v;} }
  rec(R&~(adj[bv]|((W)1<<bv)), cur|((W)1<<bv), sz+1);
  rec(R&~((W)1<<bv), cur, sz);
}
int main(){ char s[4096];
  while(scanf("%4095s",s)==1){
    const char*p; if(s[0]==126){ n=((s[1]-63)<<12)|((s[2]-63)<<6)|(s[3]-63); p=s+4; } else { n=s[0]-63; p=s+1; } memset(adj,0,sizeof adj);
    int bit=5,v=*p-63;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ if(bit<0){p++;v=*p-63;bit=5;} if((v>>bit)&1){adj[i]|=(W)1<<j;adj[j]|=(W)1<<i;} bit--; }
    best=0; nodes=0; W all=(n==128)?~(W)0:(((W)1<<n)-1); rec(all,0,0);
    printf("alpha=%d nodes=%ld set=",best,nodes); for(int i=0;i<n;i++) if((bestset>>i)&1) printf("%d,",i); printf("\n"); fflush(stdout);
  }
}
