// Fast screen of Graffiti fullerene conjectures (Written on the Wall 841-861).
// Input: buckygen -d planar code on stdin. Args: n [ipr]
// Prints per-conjecture minimum slack and violation counts; prints violating graph indices.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXN 256
static int n, adj[MAXN][3];
static double a[MAXN][MAXN], d_[MAXN], e_[MAXN];

static void tred2(int N){ // Householder reduction (eigenvalues only), NR-style, 0-based
  for(int i=N-1;i>0;i--){ int l=i-1; double h=0,scale=0;
    if(l>0){ for(int k=0;k<=l;k++) scale+=fabs(a[i][k]);
      if(scale==0.0) e_[i]=a[i][l];
      else{ for(int k=0;k<=l;k++){a[i][k]/=scale; h+=a[i][k]*a[i][k];}
        double f=a[i][l], g=(f>=0?-sqrt(h):sqrt(h)); e_[i]=scale*g; h-=f*g; a[i][l]=f-g; f=0;
        for(int j=0;j<=l;j++){ g=0; for(int k=0;k<=j;k++) g+=a[j][k]*a[i][k]; for(int k=j+1;k<=l;k++) g+=a[k][j]*a[i][k]; e_[j]=g/h; f+=e_[j]*a[i][j]; }
        double hh=f/(h+h);
        for(int j=0;j<=l;j++){ f=a[i][j]; e_[j]=g=e_[j]-hh*f; for(int k=0;k<=j;k++) a[j][k]-=(f*e_[k]+g*a[i][k]); } }
    } else e_[i]=a[i][l];
    d_[i]=h; }
  e_[0]=0; for(int i=0;i<N;i++) d_[i]=a[i][i];
}
static double pythag(double x,double y){ return hypot(x,y); }
static int tqli(int N){
  for(int i=1;i<N;i++) e_[i-1]=e_[i]; e_[N-1]=0;
  for(int l=0;l<N;l++){ int iter=0,m;
    do{ for(m=l;m<N-1;m++){ double dd=fabs(d_[m])+fabs(d_[m+1]); if(fabs(e_[m])<=1e-15*dd) break; }
      if(m!=l){ if(iter++==60) return -1;
        double g=(d_[l+1]-d_[l])/(2.0*e_[l]), r=pythag(g,1.0); g=d_[m]-d_[l]+e_[l]/(g+(g>=0?fabs(r):-fabs(r)));
        double s=1,c=1,p=0; int i;
        for(i=m-1;i>=l;i--){ double f=s*e_[i], b=c*e_[i]; e_[i+1]=(r=pythag(f,g));
          if(r==0.0){ d_[i+1]-=p; e_[m]=0; break; }
          s=f/r; c=g/r; g=d_[i+1]-p; r=(d_[i]-g)*s+2.0*c*b; d_[i+1]=g+(p=s*r); g=c*r-b; }
        if(r==0.0 && i>=l) continue;
        d_[l]-=p; e_[l]=g; e_[m]=0; }
    }while(m!=l); }
  return 0;
}
static int cmpd(const void*x,const void*y){ double p=*(double*)x,q=*(double*)y; return p<q?-1:p>q; }

#define NC 16
static const char *name[NC]={"841 npos>=nneg","846 spos>=1+npos-lmin(comp)","848 nneg<=mean e","849 strict (all maximizers fail)","849b lenient (some maximizer fails)",
 "851 rad>=s-2 (sphere at ecc)","852 nneg>=max h","853 avgdist<=rad-1","855 npos>=2(maxh-minh)","856 spos>=1+#(eig>=-1)","858 centers<=n-3+min h_odd","859 min h<=2rad","861 IPR spos>=3n/4+1.6","zero-eig ambiguity","",""};
static double minsl[NC]; static long viol[NC]; static long firstv[NC][8];

int main(int argc,char**argv){
  int N=atoi(argv[1]); int ipr=argc>2;
  for(int k=0;k<NC;k++) minsl[k]=1e18;
  char hdr[16]; if(fread(hdr,1,15,stdin)!=15) return 1;
  long idx=0; int c;
  while((c=getchar())!=EOF){
    n=c; if(n!=N){fprintf(stderr,"size mismatch %d\n",n); return 1;}
    for(int v=0;v<n;v++){ int k=0,x; while((x=getchar())!=0){ if(k<3) adj[v][k]=x-1; k++; } if(k!=3){fprintf(stderr,"not cubic\n");return 1;} }
    // eigenvalues
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) a[i][j]=0;
    for(int v=0;v<n;v++) for(int k=0;k<3;k++) a[v][adj[v][k]]=1;
    tred2(n); if(tqli(n)){fprintf(stderr,"tqli fail\n");return 1;}
    qsort(d_,n,sizeof(double),cmpd);
    int npos=0,nneg=0,ge_m1=0,amb=0; double spos=0;
    for(int i=0;i<n;i++){ double x=d_[i]; if(x>1e-8){npos++;spos+=x;} else if(x<-1e-8) nneg++; if(fabs(x)>1e-11&&fabs(x)<1e-6) amb=1; if(x>=-1-1e-8) ge_m1++; if(fabs(x+1)>1e-11&&fabs(x+1)<1e-6) amb=1; }
    double lam2=d_[n-2]; double lmin_comp=-1-lam2; if(n-4<lmin_comp) lmin_comp=n-4;
    // distances
    static int D[MAXN][MAXN]; int q[MAXN];
    for(int s=0;s<n;s++){ for(int t=0;t<n;t++) D[s][t]=-1; D[s][s]=0; int h=0,tl=0; q[tl++]=s;
      while(h<tl){int u=q[h++]; for(int k=0;k<3;k++){int w=adj[u][k]; if(D[s][w]<0){D[s][w]=D[s][u]+1; q[tl++]=w;}}} }
    int hv[MAXN],hodd[MAXN],ev[MAXN],ecc[MAXN]; long sumd=0;
    for(int v=0;v<n;v++){ int h=0,ho=0,e=0,m=0;
      for(int x=0;x<n;x++){ int dx=D[v][x]; sumd+=dx; if(dx%2==0) e++; if(dx>m) m=dx;
        for(int k=0;k<3;k++){int y=adj[x][k]; if(y>x && D[v][y]==dx){h++; if(dx%2) ho++;}} }
      hv[v]=h; hodd[v]=ho; ev[v]=e; ecc[v]=m; }
    int rad=1e9,diam=0,hmax=-1,hmin=1e9,homin=1e9,ncent=0; double emean=0;
    for(int v=0;v<n;v++){ if(ecc[v]<rad)rad=ecc[v]; if(ecc[v]>diam)diam=ecc[v]; if(hv[v]>hmax)hmax=hv[v]; if(hv[v]<hmin)hmin=hv[v]; if(hodd[v]<homin)homin=hodd[v]; emean+=ev[v]; }
    emean/=n; for(int v=0;v<n;v++) if(ecc[v]==rad) ncent++;
    int emaxarg=-1,eminarg=1e9; for(int v=0;v<n;v++) if(hv[v]==hmax){ if(ev[v]>emaxarg)emaxarg=ev[v]; if(ev[v]<eminarg)eminarg=ev[v]; }
    int smax=0; for(int v=0;v<n;v++) if(ecc[v]==diam){ int s=0; for(int x=0;x<n;x++) if(D[v][x]==diam) s++; if(s>smax) smax=s; }
    double avgd=(double)sumd/((double)n*(n-1));
    double sl[NC];
    sl[0]=npos-nneg; sl[1]=spos-(1+npos-lmin_comp); sl[2]=emean-nneg; sl[3]=emaxarg-nneg; sl[4]=eminarg-nneg;
    sl[5]=rad-(smax-2); sl[6]=nneg-hmax; sl[7]=(rad-1)-avgd; sl[8]=npos-2*(hmax-hmin); sl[9]=spos-(1+ge_m1);
    sl[10]=n-3+homin-ncent; sl[11]=2*rad-hmin; sl[12]=ipr? spos-(0.75*n+1.6) : 1e18; sl[13]=amb?-1:0;
    for(int k=0;k<14;k++){ if(sl[k]<minsl[k]) minsl[k]=sl[k]; if(sl[k]< -1e-9){ if(viol[k]<8) firstv[k][viol[k]]=idx; viol[k]++; } }
    idx++;
  }
  printf("C%d%s: %ld graphs\n",N,ipr?" IPR":"",idx);
  for(int k=0;k<14;k++){ if(k==12&&!ipr) continue; printf("  %-40s minslack=%9.4f violations=%ld",name[k],minsl[k],viol[k]);
    if(viol[k]){ printf("  idx="); for(int j=0;j<viol[k]&&j<8;j++) printf("%ld ",firstv[k][j]); } printf("\n"); }
  return 0;
}
