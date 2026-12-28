// VU1's own light routines, run on made-up vertices, against notes/VU1.md's
// formulas: they check the notes, and the timing of host/vu.cpp (the spot light
// reads Q in the last cycle before the next one comes). The program is read
// from your own ELF, so GitHub cannot run it. In the root of the repository:
//   g++ -m32 -std=c++17 -O2 -msse4.1 -mfpmath=sse -DTARGET_PC -Iport/src -Iport/src/host -Iinclude \
//       port/tests/vu1_lights.cpp port/src/host/vu.cpp -o vu1_lights && ./vu1_lights disc/SLUS_214.48
// ALL=1 shows every vertex of what differs, BENCH=1 the time of each routine.
#include "host/vu.h"
#include <time.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <vector>
#include <algorithm>
namespace ror { void log(const char *f, ...) { va_list a; va_start(a,f); vfprintf(stderr,f,a); va_end(a); fputc('\n',stderr); }
void finish(int c, const char *w) { fprintf(stderr,"%s\n",w); exit(c); } const char *guest_symbol(uint32_t, uint32_t *) { return nullptr; } }
using namespace ror;
alignas(16) static uint8_t micro[16384], mem[16384];
typedef double V[3];
static float *F(int q) { return (float *)(mem + 16*q); }
static int32_t *I(int q) { return (int32_t *)(mem + 16*q); }
static void set(int q, double x, double y, double z, double w) { float *f=F(q); f[0]=x; f[1]=y; f[2]=z; f[3]=w; }
static double rnd(double a, double b) { return a + (b-a)*rand()/RAND_MAX; }
static double dot(const double *a, const double *b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }
static void unit(double *a) { double l=sqrt(dot(a,a)); for(int k=0;k<3;k++) a[k]/=l; }
static const double S[4]={0.3,0.5,-0.2,0.4};
static double shine(double s) { double s2=s*s,s4=s2*s2; return std::max(0.0, S[0]*s+S[1]*s2+S[2]*s4+S[3]*s4*s4); }
static const int N=12, P=100;
static Vu vu;
static int g_bad;
static V p[N], n[N], eye={0.2,0.3,0.9};
static void start() {
    memset(mem,0,sizeof mem);
    // the identity everywhere: model space is the world
    for (int m : {978,982,986,989,994}) for (int k=0;k<4;k++) if (!((m==986||m==989)&&k==3) ) set(m+k, k==0,k==1,k==2,k==3);
    set(985,0,0,0,1); set(1010,0,0,0,30); set(1015,S[0],S[1],S[2],S[3]); set(1017,eye[0],eye[1],eye[2],0);
    I(1011)[0]=0; I(1011)[1]=0; I(1011)[3]=N;
    for (int i=0;i<N;i++) { set(476+i,p[i][0],p[i][1],p[i][2],1); set(556+i,n[i][0],n[i][1],n[i][2],1); set(716+i,0,0,0,0); }
}
static int at;                          // the list being written
static void quad(double x,double y,double z,double w){ set(at++,x,y,z,w); }
static void entry(int r){ I(at)[0]=r; I(at)[1]=0; at++; }
static bool go() { entry(0); FloatMode m; vu.reset(); vu.top=P; vu.vi[15]=5; vu.new_code(); return vu.run(1); }
template<class Fn> static void compare(const char *name, Fn f, int base=716, int comps=3) {
    if(getenv("BENCH")){ go(); FloatMode m; vu.reset(); timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a); for(int r=0;r<150000;r++){vu.top=P;vu.vi[15]=5;vu.run(1);} clock_gettime(CLOCK_MONOTONIC,&b); printf("%-22s %.2f us\n",name,((b.tv_sec-a.tv_sec)*1e9+b.tv_nsec-a.tv_nsec)/1.5e8); return; } bool ok=go(); double worst=0, most=0;
    for (int i=0;i<N;i++) { double e[4]={0,0,0,0}; f(i,e); for(int k=0;k<comps;k++){ worst=std::max(worst,fabs(F(base+i)[k]-e[k])); most=std::max(most,fabs(e[k])); } }
    if (getenv("ALL")&&worst>1e-3) for (int i=0;i<N;i++) { double e[4]={0,0,0,0}; f(i,e); printf("   %2d program %9.6f formula %9.6f ratio %8.4f\n",i,F(base+i)[0],e[0],e[0]?F(base+i)[0]/e[0]:0); }
    const bool same=ok&&most>0&&worst<=most*2e-5+1e-6; g_bad+=!same;
    printf("%-22s %s  largest value %8.4f  largest error %.6f  %s\n",name,ok?"ran":"STOPPED",most,worst, same?"EQUAL":"DIFFERENT");
}
int main(int c, char **v) {
    FILE *f=c>1?fopen(v[1],"rb"):nullptr;
    if(!f){ fprintf(stderr,"usage: vu1_lights ELF\n"); return 2; }
    std::vector<uint8_t> d(4000000); d.resize(fread(d.data(),1,d.size(),f)); fclose(f);
    // VU1's blocks: upper words sane, the first block at 0 begins, the next at 0 is VU0's
    bool begun=false;
    for (size_t o=0;o+12<d.size();) { uint32_t w; memcpy(&w,&d[o],4); uint32_t k=w>>16&255; if(!k)k=256; uint32_t a=w&0xFFFF;
        if ((w>>24&0x7F)==0x4A&&a<=0x7FF&&k>=8&&o+4+8*k<=d.size()) { uint32_t good=0,nops=0; for(uint32_t i=0;i<k;i++){uint32_t u;memcpy(&u,&d[o+8+8*i],4); good+=(u>>25&3)==0; nops+=(u&0x7FF)==0x2FF;}
            if (good>=0.98*k&&nops>=0.05*k) { if(a==0&&begun)break; begun=true; memcpy(micro+8*a,&d[o+4],8*k); o+=4+8*k; continue; } } o+=4; }
    vu.micro=micro; vu.mem=mem; vu.micro_mask=2047; vu.mem_mask=1023; vu.itop=0;
    srand(5); unit(eye);
    for (int i=0;i<N;i++) { for(int k=0;k<3;k++){ p[i][k]=rnd(-10,10); n[i][k]=rnd(-1,1);} unit(n[i]); }
    V L[4]; double C[4][3]; for(int j=0;j<4;j++){ for(int k=0;k<3;k++){L[j][k]=rnd(-1,1);C[j][k]=rnd(.2,1);} unit(L[j]); }
    V pos={3,14,-6}, dir={-0.2,-1,0.4}; unit(dir);
    for (int spec=0;spec<2;spec++) {
        start(); at=P; entry(spec?0x066:0x039); for(int k=0;k<3;k++) quad(L[0][k],L[1][k],L[2][k],L[3][k]); for(int j=0;j<4;j++) quad(C[j][0],C[j][1],C[j][2],0);
        compare(spec?"066 directional shine":"039 directional",[&](int i,double*e){ for(int j=0;j<4;j++){double s=dot(n[i],L[j]); s=spec?shine(s):std::max(0.0,s); for(int k=0;k<3;k++)e[k]+=C[j][k]*s;} });
    }
    auto to=[&](int i,double*l){ for(int k=0;k<3;k++) l[k]=pos[k]-p[i][k]; double q=sqrt(dot(l,l)); unit(l); return q; };
    auto half=[&](const double*l,double*h){ for(int k=0;k<3;k++) h[k]=l[k]+eye[k]; unit(h); };
    for (int spec=0;spec<2;spec++) {
        start(); at=P; entry(spec?0x108:0x0C8); quad(pos[0],pos[1],pos[2],1); quad(C[0][0],C[0][1],C[0][2],0);
        compare(spec?"108 point shine":"0C8 point",[&](int i,double*e){ V l,h; double q=to(i,l); half(l,h); double s=spec?shine(dot(n[i],h)):std::max(0.0,dot(n[i],l)); for(int k=0;k<3;k++)e[k]=C[0][k]*s/q; });
    }
    const double lim=0.6, slope=3;
    for (int spec=0;spec<2;spec++) {
        start(); at=P; entry(spec?0x212:0x19A); quad(pos[0],pos[1],pos[2],1); quad(C[0][0],C[0][1],C[0][2],0); quad(dir[0],dir[1],dir[2],0); quad(lim,slope,lim*lim,1/sqrt(1-lim*lim));
        compare(spec?"212 spot shine":"19A spot",[&](int i,double*e){ V l,h; double q=to(i,l); half(l,h); double k1=std::min(1.0,std::max(0.0,(-dot(l,dir)-lim)*slope)); double s=spec?shine(dot(n[i],h)*k1):std::max(0.0,dot(n[i],l)); if(spec)k1=1; for(int k=0;k<3;k++)e[k]=C[0][k]*s*k1/q; });
    }
    start(); at=P; entry(0x2BC); quad(L[0][0],L[0][1],L[0][2],0); quad(C[0][0],C[0][1],C[0][2],0); quad(C[1][0],C[1][1],C[1][2],0);
    compare("2BC hemisphere",[&](int i,double*e){ double t=.5+.5*dot(n[i],L[0]); for(int k=0;k<3;k++)e[k]=C[0][k]*t+C[1][k]*(1-t); });
    start(); at=P; entry(0x2E4); quad(pos[0],pos[1],pos[2],1); quad(C[0][0],C[0][1],C[0][2],0); quad(-0.002,-0.01,1.0,0.7);
    compare("2E4 by distance",[&](int i,double*e){ V l; double q=to(i,l); double s=std::min(.7,std::max(0.0,-0.002*q*q-0.01*q+1)); for(int k=0;k<3;k++)e[k]=C[0][k]*s; });
    start(); at=P; entry(0x3CA); quad(0,.1,.2,.3);
    compare("3CA along the normal",[&](int i,double*e){ const double m[3]={.1,.2,.3}; for(int k=0;k<3;k++)e[k]=p[i][k]+n[i][k]*m[k]; },476);
    start(); at=P; entry(0x34D); quad(pos[0],pos[1],pos[2],1); quad(L[0][0],L[0][1],L[0][2],0);
    compare("34D texture places",[&](int i,double*e){ V l; to(i,l); e[0]=.5+.5*dot(n[i],L[0]); e[1]=.5+.5*dot(n[i],l); },796,2);
    return g_bad!=0;
}
