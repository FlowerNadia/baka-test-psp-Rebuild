typedef struct {s32 f0,f4,f8,fc,f10,f14[11];s32 f40,f44,f48;s32 rec[5][63];} InitState;
extern InitState D_08AE9C40;extern s32 D_08AE9C10[];
void gu_reset_contexts(void){s32 i;s32 *q;s32 *p;s32 one,four,hundred;
D_08AE9C40.f4=0; D_08AE9C40.f14[4]=1; D_08AE9C40.f40=272;
D_08AE9C40.f14[5]=480; D_08AE9C40.f14[6]=0; D_08AE9C40.f14[7]=0; D_08AE9C40.f14[8]=0; D_08AE9C40.f14[9]=0; D_08AE9C40.f14[10]=480; D_08AE9C40.fc=-1; D_08AE9C40.f8=0;D_08AE9C40.f10=0;D_08AE9C40.f48=0;D_08AE9C40.f44=0;
four=4;hundred=100;one=1;q=&D_08AE9C40.rec[0][62];
p=D_08AE9C40.rec[0];
for(i=0;i<5;i++){
p[0]=four;p[4]=0;p[37]=hundred;p[38]=0;p[39]=one;p[40]=480;p[41]=272;p[42]=0;p[43]=0;p[44]=0;p[45]=0;p[46]=0;p[54]=0;p[55]=one;p[56]=0;p[47]=0;p[48]=0;p[49]=0;p[50]=0;p[51]=0;p[52]=0;p[53]=65535;p[57]=0;p[59]=0;p[58]=0;p[60]=0;p[61]=0;*q=-1;q+=63;p+=63;
} D_08AE9C10[0]=0;D_08AE9C10[1]=0;}
