extern s32 cri_non_ms_error_flag;
void cri_set_non_ms_error_flag(s32 a){cri_non_ms_error_flag=a;}
typedef struct {s32 a,b,c; void *data; s32 count;u16 flags,type;} EDReq;
typedef struct {s32 a,b,c;} EDVec;
extern void cpk_lookup_group_extent(void*,EDReq*,s32);
extern void cpk_gtoc_set_layout_base(EDVec*,s32);
extern void cpk_gtoc_build_layout(void*,EDVec*,EDReq*,s32);
extern s32 cri_loader_get_io_handle(s32,s32*,s32);
void cpk_lookup_group_path_extent(void*p,s32 a,s32 b,s32 c,s32 d){EDReq r;u8 scratch[32];r.a=a;r.b=b;r.c=c;r.data=scratch;r.count=1;r.flags=0;r.type=0x4650;cpk_lookup_group_extent(p,&r,d);}
void cpk_mount_build_group_layout(void*p,s32 a,s32 b,s32 c,void*d,s32 e,s32 f){EDReq r;EDVec v;r.a=a;r.b=b;r.c=0;r.data=d;r.count=e;r.flags=0;r.type=0x4650;v=*(EDVec*)((u8*)p+0x130);cpk_gtoc_set_layout_base(&v,c);cpk_gtoc_build_layout((u8*)p+0xc4,&v,&r,f);}
s32 cpk_mount_get_io_handle(void*p){s32 x=*(s32*)((u8*)p+0x140);if(x)return x;x=*(s32*)((u8*)p+4);if(!x)return 0;if(cri_loader_get_io_handle(x,(s32*)((u8*)p+0x140),0)==-1)return 0;return *(s32*)((u8*)p+0x140);}