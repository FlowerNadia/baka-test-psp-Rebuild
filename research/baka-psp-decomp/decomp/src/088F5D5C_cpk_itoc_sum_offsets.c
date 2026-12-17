extern u32 cri_utf_get_u16(s32,s32,s32); extern u32 cri_utf_get_u32(s32,s32,s32);
typedef struct {s32 a,b;u32 pad[3];u32 base;} SizeObj;
u64 cpk_itoc_sum_offsets(SizeObj *p,s32 n,s32 m,s32 align) {u32 mask=(u16)(align-1),inv=~mask;u64 size=p->base;s32 i;for(i=0;i<n;i++)size+=(cri_utf_get_u16(p->a,i,1)+mask)&inv;for(i=0;i<m;i++)size+=(cri_utf_get_u32(p->b,i,1)+mask)&inv;return size;}