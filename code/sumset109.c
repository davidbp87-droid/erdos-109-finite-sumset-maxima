// Exact F_k(N): max |A|, A subset [1,N], containing no B+C with |B|=|C|=k,
// B,C sets of positive integers. Branch and bound over elements N..1,
// forbidden configurations as bitmasks; counts maximisers, one witness.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int N,K,ncfg;
static uint32_t cfg[200000];
static int best; static long long cnt; static uint32_t bestmask;
static int combos[10000][3]; static int ncomb;
static void gencomb(int start,int depth,int *cur){
  if(depth==K){ for(int i=0;i<K;i++) combos[ncomb][i]=cur[i]; ncomb++; return; }
  for(int v=start;v<=N-1;v++){ cur[depth]=v; gencomb(v+1,depth+1,cur); }
}
static void gen(){
  ncfg=0; ncomb=0; int cur[3]; gencomb(1,0,cur);
  for(int i=0;i<ncomb;i++) for(int j=0;j<ncomb;j++){
    uint32_t s=0; int ok=1;
    for(int a=0;a<K;a++) for(int b=0;b<K;b++){
      int v=combos[i][a]+combos[j][b];
      if(v>N){ok=0;break;}
      s|=1u<<(v-1);
    }
    if(!ok) continue;
    int dup=0; for(int t=0;t<ncfg;t++) if(cfg[t]==s){dup=1;break;}
    if(!dup) cfg[ncfg++]=s;
  }
}
static void dfs(int pos, uint32_t chosen, int sz){
  // pos = next element index to decide, descending from N to 1; decided >pos
  if(sz+pos<best) return;
  if(pos==0){
    if(sz>best){best=sz;cnt=1;bestmask=chosen;}
    else if(sz==best) cnt++;
    return;
  }
  // include pos if no config completed
  uint32_t nc=chosen|(1u<<(pos-1));
  int bad=0;
  for(int i=0;i<ncfg;i++) if((cfg[i]&nc)==cfg[i] && (cfg[i]>>(pos-1)&1)){bad=1;break;}
  if(!bad) dfs(pos-1,nc,sz+1);
  dfs(pos-1,chosen,sz);
}
int main(int argc,char**argv){
  for(K=2;K<=3;K++){
    int Nmax=(K==2?26:22);
    for(N=4;N<=Nmax;N++){
      gen(); best=-1;cnt=0;bestmask=0;
      dfs(N,0,0);
      printf("k=%d N=%d F=%d maximisers=%lld configs=%d witness=",K,N,best,cnt,ncfg);
      int first=1;
      for(int i=1;i<=N;i++) if(bestmask>>(i-1)&1){printf(first?"%d":",%d",i);first=0;}
      printf("\n"); fflush(stdout);
    }
  }
  return 0;
}
