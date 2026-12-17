typedef struct {s32 a,b,c; void *data; s32 count;u16 flags,type;} EDReq;
typedef struct {s32 a,b,c;} EDVec;
extern void cpk_gtoc_set_layout_base(EDVec*,s32);
extern s32 cpk_gtoc_build_layout(void*,EDVec*,EDReq*,s32);
extern s64 cpk_gtoc_get_layout_size(EDVec*);
void cpk_mount_measure_group(void*p,s32 a,s32 b,s32*out,s64*result){EDReq r;EDVec v;s32 n;s64 val;r.a=a;r.b=b;r.c=0;r.flags=0;r.count=0x7fffffff;r.type=0x4650;r.data=0;v=*(EDVec*)((u8*)p+0x130);cpk_gtoc_set_layout_base(&v,0);n=cpk_gtoc_build_layout((u8*)p+0xc4,&v,&r,0);val=cpk_gtoc_get_layout_size(&v);if(out)*out=n;if(result)*result=val;}