// Erdos #698: m(n)=min_{2<=i<j<=n/2} gcd(C(n,i),C(n,j)), exact via Kummer (carries of j+(n-j) in base p)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef uint32_t u32;
static u32 spf[2000010];
static inline int carries(u64 n,u64 j,u64 p){ int c=0,br=0; u64 a=n,b=j; while(a){ int x=a%p,y=b%p+br; br = x<y; c+=br; a/=p;b/=p; } return c; }
int main(int argc,char**argv){
  u32 lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(u32 i=2;i<=hi;i++) if(!spf[i]) for(u64 j=i;j<=hi;j+=i) if(!spf[j]) spf[j]=i;
  u64*M=calloc(hi+1,8); u32*I=calloc(hi+1,4),*J=calloc(hi+1,4);
  #pragma omp parallel for schedule(dynamic,16)
  for(u32 n=lo;n<=hi;n++){
    static __thread int ex[2000010]; static __thread u32 used[4096];
    u64 best=UINT64_MAX; u32 bi=0,bj=0;
    // i runs from 2; gcd >= 2^i (Erdos-Szekeres), so stop when 2^i>=best
    int nu=0;
    for(u32 i=1;i<=n/2 && (i<2 || (i<63 && (1ULL<<i)<best));i++){
      // C(n,i)=C(n,i-1)*(n-i+1)/i
      u32 t=n-i+1; while(t>1){u32 p=spf[t]; if(!ex[p]){int f=0; for(int q=0;q<nu;q++) if(used[q]==p){f=1;break;} if(!f) used[nu++]=p;} ex[p]++; t/=p;}
      t=i; while(t>1){u32 p=spf[t]; ex[p]--; t/=p;}
      if(i<2) continue;
      u32 pp[4096]; int pe[4096]; int k=0; for(int q=0;q<nu;q++) if(ex[used[q]]>0){pp[k]=used[q];pe[k]=ex[used[q]];k++;}
      // larger primes first: they reject sooner
      for(int a=1;a<k;a++){u32 p=pp[a];int e=pe[a];int b=a-1; while(b>=0&&pp[b]<p){pp[b+1]=pp[b];pe[b+1]=pe[b];b--;} pp[b+1]=p;pe[b+1]=e;}
      for(u32 j=i+1;j<=n/2;j++){
        u64 g=1; for(int a=0;a<k;a++){ int c=carries(n,j,pp[a]); if(c>pe[a])c=pe[a]; while(c--){ g*=pp[a]; if(g>=best) goto next; } }
        best=g;bi=i;bj=j;
        next:;
      }
    }
    for(int q=0;q<nu;q++) ex[used[q]]=0;
    M[n]=best;I[n]=bi;J[n]=bj;
  }
  for(u32 n=lo;n<=hi;n++) printf("%u %llu %u %u\n",n,(unsigned long long)M[n],I[n],J[n]);
}
