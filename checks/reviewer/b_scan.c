// Exhaustive periodic scan for Erdos 461 claim, t=14,15,16 simultaneously.
// Capped valuation code per m; period P = 16*27*25*49*121*169 (primes 2..13).
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
int main(int argc,char**argv){
  const int pr[6]={2,3,5,7,11,13}; const int cap[6]={4,3,2,2,2,2};
  int mod[6]; int mult[6]; int m6=1;
  for(int i=0;i<6;i++){int q=1;for(int k=0;k<cap[i];k++)q*=pr[i];mod[i]=q;mult[i]=m6;m6*=cap[i]+1;}
  // tables val[i][r] = min(v_p(r),cap) for r mod p^cap (r=0 -> cap)
  static int tab[6][200];
  for(int i=0;i<6;i++)for(int r=0;r<mod[i];r++){int v=0,x=r; if(r==0)v=cap[i]; else while(x%pr[i]==0){x/=pr[i];v++;} tab[i][r]=v*mult[i];}
  long long P=1; for(int i=0;i<6;i++)P*=mod[i];
  long long N = (argc>1)? atoll(argv[1]) : P; // number of n values to scan
  printf("P=%lld codes=%d scanning n in [0,%lld)\n",P,m6,N); fflush(stdout);
  // ring buffer of codes for last 16 m's
  int ring[32]; int cnt[3][1700]; memset(cnt,0,sizeof cnt); int dist[3]={0,0,0};
  int T[3]={14,15,16}; int best[3]={99,99,99}; long long bestn[3]={-1,-1,-1}; long long nbest[3]={0,0,0};
  int r[6]; for(int i=0;i<6;i++)r[i]=1%mod[i]; // residues of m, m starts at 1
  // m runs 1.. ; after adding m, window [m-t+1,m] corresponds to n=m-t.
  long long histo[3][20]; memset(histo,0,sizeof histo);
  for(long long m=1; m<=N+16; m++){
    int c=0; for(int i=0;i<6;i++){c+=tab[i][r[i]]; if(++r[i]==mod[i])r[i]=0;}
    ring[m&31]=c;
    for(int j=0;j<3;j++){
      int t=T[j];
      if(cnt[j][c]++==0)dist[j]++;
      if(m>t){int o=ring[(m-t)&31]; if(--cnt[j][o]==0)dist[j]--;}
      if(m>=t){long long n=m-t; if(n<N){ histo[j][dist[j]]++; if(dist[j]<best[j]){best[j]=dist[j];bestn[j]=n;nbest[j]=0;} if(dist[j]==best[j])nbest[j]++; }}
    }
  }
  // note: ring overwrite: ring[(m-t)&31] for t=16 equals ring[m&15] already overwritten! handle below
  for(int j=0;j<3;j++){printf("t=%d min=%d least_n=%lld count_min_in_range=%lld hist:",T[j],best[j],bestn[j],nbest[j]); for(int k=0;k<20;k++)if(histo[j][k])printf(" %d:%lld",k,histo[j][k]); printf("\n");}
  return 0;
}
