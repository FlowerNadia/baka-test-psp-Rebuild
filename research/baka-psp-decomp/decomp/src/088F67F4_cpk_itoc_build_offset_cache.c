static inline u64 accumulate(s32 n,s32 mask,s32 inv,u64 sum){n+=mask;n&=inv;return sum+(u32)n;}
typedef struct {s32 a,b,counta,countb;u16 align;u8 pad[6];s32 interval;u64*tablea,*tableb;} Tables;
extern void cpk_itoc_clear_offset_cache(Tables*);
extern s32 cri_utf_get_u16(s32,s32,s32),cri_utf_get_u32(s32,s32,s32);
s32 cpk_itoc_build_offset_cache(Tables*p,u64*out,s32 capacity,s32 interval){
u64 *cur=out;u64 sum=0;s32 mask=p->align-1,inv=~mask; s32 i,n;
cpk_itoc_clear_offset_cache(p);
if(interval<=0)return 0;
if(interval<p->counta){
p->tablea=out;
for(i=0;i<p->counta;i++){
if(i>0 && (i+1)%interval==0)*cur++=sum;
n=cri_utf_get_u16(p->a,i,1); sum=accumulate(n,mask,inv,sum);
}*cur++=sum;
}
if(interval<p->countb){
p->tableb=cur;sum=0;
for(i=0;i<p->countb;i++){
if(i>0 && (i+1)%interval==0)*cur++=sum;
n=cri_utf_get_u32(p->b,i,1); sum=accumulate(n,mask,inv,sum);
}*cur++=sum;
}
if(capacity<cur-out)return 0;
p->interval=interval;return 1;
}
