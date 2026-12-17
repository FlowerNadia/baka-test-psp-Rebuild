typedef struct{u32 header[2];s32 a,b;u64 offset;u32 rest[6];}Info;
typedef struct{s32 a,b;u64 offset;} __attribute__((may_alias)) Out;
typedef struct{s32 kind;u8 pad[0x144];u64 base;} __attribute__((may_alias)) Obj;
extern u64 cpk_get_toc_size(void*);extern s32 cpk_get_sorted_flag(void*),cpk_toc_find_path_linear(void*,Info*,void*),cpk_toc_find_path_binary(void*,Info*,void*);
s32 cpk_lookup_path_extent(Obj*p,Out*out,void*a){Info v;s32 r,t;if(p->kind!=18)goto fail;if(!cpk_get_toc_size((u8*)p+40))goto fail;if(cpk_get_sorted_flag((u8*)p+40))t=cpk_toc_find_path_binary((u8*)p+184,&v,a);else t=cpk_toc_find_path_linear((u8*)p+184,&v,a);if(t){out->b=v.b;out->a=v.a;out->offset=v.offset+p->base;r=1;}else{fail:out->a=0;out->offset=0;out->b=0;r=0;}return r;}