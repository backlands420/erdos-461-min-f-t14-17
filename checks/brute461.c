/* Independent brute force for #461: true (uncapped) t-smooth parts, distinct count by sorting,
   min over n in [0, R). Used (a) for t<=11 with R = 3*Q_t to confirm the period reduction,
   (b) for t=14..17 over n in [0, Q_t) to recheck the minimum and first minimizer. */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
typedef unsigned long long ull;
static ull smooth(ull m,int t){ ull s=1; for(ull p=2;p<(ull)t;p++){ int pr=1; for(ull q=2;q*q<=p;q++) if(p%q==0){pr=0;break;} if(!pr) continue; while(m%p==0){m/=p;s*=p;} } return s; }
static int cmp(const void*a,const void*b){ull x=*(ull*)a,y=*(ull*)b; return x<y?-1:x>y;}
int main(int c,char**v){ int t=atoi(v[1]); ull R=strtoull(v[2],0,10);
  int best=1000; ull bn=0;
  #pragma omp parallel
  { int lb=1000; ull ln=0; ull w[64];
    #pragma omp for schedule(static)
    for(ull n=0;n<R;n++){ for(int i=1;i<=t;i++) w[i-1]=smooth(n+i,t); qsort(w,t,8,cmp); int f=1; for(int i=1;i<t;i++) if(w[i]!=w[i-1]) f++;
      if(f<lb){lb=f;ln=n;} }
    #pragma omp critical
    { if(lb<best||(lb==best&&ln<bn)){best=lb;bn=ln;} } }
  printf("brute t=%d R=%llu min_f=%d first_n=%llu\n",t,R,best,bn); return 0; }
