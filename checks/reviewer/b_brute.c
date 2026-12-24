// Direct brute force: uncapped t-smooth parts, distinct count.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static int primes[16],np;
static uint64_t sm(uint64_t m){uint64_t s=1;for(int i=0;i<np;i++){int p=primes[i];while(m%p==0){m/=p;s*=p;}}return s;}
static int f(uint64_t n,int t){uint64_t v[64];int d=0;for(int k=1;k<=t;k++){uint64_t s=sm(n+k);int dup=0;for(int j=0;j<d;j++)if(v[j]==s){dup=1;break;}if(!dup)v[d++]=s;}return d;}
int main(int argc,char**argv){
  int t=atoi(argv[1]); uint64_t N=strtoull(argv[2],0,10); uint64_t P=strtoull(argv[3],0,10); // P=0: no periodic check
  np=0;for(int p=2;p<t;p++){int ok=1;for(int q=2;q*q<=p;q++)if(p%q==0)ok=0;if(ok)primes[np++]=p;}
  unsigned char*first= P? malloc(P):0; long long hist[70]={0}; int best=99; uint64_t bn=0; long long bad=0;
  for(uint64_t n=0;n<N;n++){int x=f(n,t);hist[x]++; if(x<best){best=x;bn=n;}
    if(P){ if(n<P) first[n]=x; else if(first[n%P]!=x) bad++; }}
  printf("t=%d N=%llu min=%d least_n=%llu periodic_mismatches=%lld hist:",t,(unsigned long long)N,best,(unsigned long long)bn,bad);
  for(int k=0;k<70;k++)if(hist[k])printf(" %d:%lld",k,hist[k]); printf("\n"); return 0;}
