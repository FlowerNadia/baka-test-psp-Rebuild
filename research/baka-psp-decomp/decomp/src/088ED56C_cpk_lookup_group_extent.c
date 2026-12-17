typedef struct { u32 a,b,c; } Triple;
typedef struct {u8 pad[0x130];volatile Triple info;u32 x13c,x140,x144;u64 base;} __attribute__((may_alias)) Obj;
typedef struct {u8 pad[16];u32 size;} Desc;
typedef struct {void*p;u32 b,c;Desc*desc;} Arg;
typedef struct {s32 a,b;u64 offset;} __attribute__((may_alias)) Out;
typedef struct {u32 header[2];s32 a,b;u64 offset;u32 rest[6];} Scratch;
extern void cpk_gtoc_set_layout_base(Triple*,s32);
extern s32 cpk_gtoc_build_layout(void*,Triple*,Arg*,s32);
extern s32 cpk_toc_read_entry(void*,Scratch*,u32);
s32 cpk_lookup_group_extent(Obj*p,Arg*a,Out*out){Scratch tmp;Triple t;s32 r;t=p->info;cpk_gtoc_set_layout_base(&t,0);if(cpk_gtoc_build_layout((u8*)p+0xC4,&t,a,1)>0){u32 size=a->desc->size;s32 st;size=__builtin_allegrex_ins(size,0,30,2);st=cpk_toc_read_entry((u8*)p+0xB8,&tmp,size);r=0;if(st==1){out->a=tmp.a;out->b=tmp.b;out->offset=tmp.offset+p->base;r=1;}}else{r=0;}return r;}