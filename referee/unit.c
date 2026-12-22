#define main dec_main
#include "dec.c"
#undef main
#include <time.h>
static uint64_t rs=88172645463325252ULL; static uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
int main(void){
  long bad=0;
  /* 1) shr frente a desplazamiento bit a bit */
  for(int t=0;t<20000;t++){ bs a; for(int i=0;i<NW;i++) a.w[i]=rnd(); int s=rnd()%192; bs r=shr(&a,s);
    for(int i=0;i<192;i++){ int e = (i+s<192)? tst(&a,i+s):0; if(tst(&r,i)!=e) bad++; } }
  printf("shr errores=%ld\n",bad);
  /* 2) admisibilidad y diferencias nuevas frente a cálculo ingenuo, en reglas aleatorias */
  long bad2=0, tests=0;
  for(int t=0;t<3000;t++){
    W = 100 + rnd()%91; /* 100..190 */
    memset(&M,0,sizeof M); memset(&R,0,sizeof R); memset(&D,0,sizeof D); nmarks=0;
    int used[400]={0}; addmark(0); 
    /* añadir marcas aleatorias admisibles por método ingenuo */
    for(int k=0;k<40;k++){ int p=rnd()%(W+1); if(tst(&M,p)) continue; int ok=1; int tmp[400]={0};
      for(int i=0;i<nmarks;i++){int d=abs(p-marks[i]); if(used[d]||tmp[d]) {ok=0;break;} tmp[d]=1;}
      if(!ok) continue; for(int i=0;i<nmarks;i++) used[abs(p-marks[i])]=1; addmark(p); }
    /* comparar D con used */
    for(int d=1; d<=W; d++) if(tst(&D,d)!=(used[d]?1:0)) bad2++;
    for(int i=0;i<=W;i++) if(tst(&M,i)!=0){ if(!tst(&R,W-i)) bad2++; }
    /* admisibilidad */
    for(int p=0;p<=W;p++){ if(tst(&M,p)) continue; tests++;
      int ok=1,tmp[400]={0}; for(int i=0;i<nmarks;i++){int d=abs(p-marks[i]); if(used[d]||tmp[d]){ok=0;break;} tmp[d]=1;}
      bs a=shr(&M,p), b=shr(&R,W-p); int ok2=1; if(anyand(&a,&b)) ok2=0; else { orin(&a,&b); a.w[0]&=~1ULL; if(anyand(&a,&D)) ok2=0;
        else { for(int d=1; d<=W; d++) if(tst(&a,d)!=tmp[d]) bad2++; } }
      if(ok!=ok2) bad2++; }
  }
  printf("admisibilidad: %ld pruebas, errores=%ld\n",tests,bad2);
  return 0;
}
