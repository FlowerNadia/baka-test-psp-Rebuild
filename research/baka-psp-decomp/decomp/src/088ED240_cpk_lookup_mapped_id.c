typedef struct{u32 header[2];s32 a,b;u64 offset;u32 rest[6];}Info;
typedef struct{s32 a,b;u64 offset;} __attribute__((may_alias)) Out;
typedef struct{s32 kind;u8 pad[0x144];u64 base;} __attribute__((may_alias)) Obj;
extern s32 cpk_get_eid_flag(void*),cpk_has_ready_toc(Obj*),cpk_has_ready_itoc(Obj*);
extern s32 cpk_itoc_find_toc_entry(void*,Info*,u32,void*);
extern void cpk_rebase_entry_info(Obj*,Info*,void*);
s32 cpk_lookup_mapped_id(Obj*p,u16 index,void*arg,Out*out){Info v;s32 r;
r=0;
if(cpk_get_eid_flag((u8*)p+40)==1){
 if(cpk_has_ready_toc(p)==1){
  if(cpk_has_ready_itoc(p)!=1)goto fail;
  if(cpk_itoc_find_toc_entry((u8*)p+268,&v,index,(u8*)p+184)!=1)goto fail;
  if(arg)cpk_rebase_entry_info(p,&v,arg);
  if(out){out->b=v.b;out->a=v.a;out->offset=v.offset+p->base;}
  r=1;
 }else{
 fail:
  r=0;
 }
}
return r;}