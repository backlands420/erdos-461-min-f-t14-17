/* Erdos #461: exact min over n of f(n,t) = #distinct t-smooth parts s_t(m), m in [n+1,n+t].
   Reduction (Erdos Problem a Day report #461, Lemmas 1-2): only labels d<t can repeat, and the pattern of
   labels < t has period Q_t = prod_{p<t} p^{ceil(log_p t)}. So min_n f = min_{0<=n<Q_t} f.
   f(n,t) = t - sum_{d<t} (A_d(n)-1)_+, A_d = #{i: s_t(n+i)=d}. Compile with -DT=<t>. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>
typedef unsigned long long ull;
static const int PR[]={2,3,5,7,11,13,17,19,23,29,31};
static inline int label(ull m){ ull s=1;
  for(int k=0;k<11 && PR[k]<T;k++){ ull p=PR[k]; while(m%p==0){ m/=p; s*=p; if(s>=T) return T; } }
  return (int)s; }
int main(){
  ull Q=1; for(int k=0;k<11&&PR[k]<T;k++){ull q=1; while(q<T) q*=PR[k]; Q*=q;}
  int nt=omp_get_max_threads(); int bestf[64]; ull bestn[64], nbest[64];
  #pragma omp parallel
  { int th=omp_get_thread_num(); ull n0=Q*th/nt, n1=Q*(th+1)/nt; int cnt[T+1]={0}; int ex=0;
    // window for n=n0 is m in [n0+1, n0+T]
    for(ull m=n0+1;m<=n0+T;m++){int d=label(m); if(d<T){ if(cnt[d]>=1) ex++; cnt[d]++; }}
    int bf=T+1; ull bn=0, nb=0;
    for(ull n=n0;n<n1;n++){
      int f=T-ex; if(f<bf){bf=f;bn=n;nb=1;} else if(f==bf) nb++;
      int d=label(n+1); if(d<T){ cnt[d]--; if(cnt[d]>=1) ex--; }
      d=label(n+T+1); if(d<T){ if(cnt[d]>=1) ex++; cnt[d]++; }
    }
    bestf[th]=bf; bestn[th]=bn; nbest[th]=nb; }
  int bf=T+1; ull bn=0, nb=0; for(int i=0;i<nt;i++){ if(bestf[i]<bf){bf=bestf[i];bn=bestn[i];nb=nbest[i];} else if(bestf[i]==bf) nb+=nbest[i]; }
  // first minimizing n: threads are in increasing n order, so the first thread achieving bf gives it
  for(int i=0;i<nt;i++) if(bestf[i]==bf){bn=bestn[i];break;}
  printf("t=%d Q=%llu min_f=%d first_n=%llu count_n_mod_Q=%llu floor(t/2)+1=%d\n",T,Q,bf,bn,nb,T/2+1);
  return 0; }
