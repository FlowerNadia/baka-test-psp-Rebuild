s32 palette_step_channel(s16,s16,s32);
s32 palette_approach_rgb_256(u32 *a,u32 *b,s32 c){
s32 rate=c&255, equal=0,i=0; u32 out,x,alpha; s32 g,gb;
do{
out=0;
if(b){
g=palette_step_channel((s16)((*a>>8)&255),(s16)((*b>>8)&255),rate)<<8;
gb=g|(palette_step_channel((s16)((*a>>16)&255),(s16)((*b>>16)&255),rate)<<16);
x=*a; alpha=x>>24<<24;
out=(alpha|palette_step_channel((s16)(x&255),(s16)(*b&255),rate)); out=gb|out;
}
*a=out;
{u32 aa=*(volatile u32*)a,bb=*b; a++;b++; if(aa==bb)equal++;}
i++;
}while(i<256);
if(equal==256){equal=1;return equal;}return 0;
}