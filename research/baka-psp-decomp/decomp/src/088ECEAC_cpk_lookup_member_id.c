typedef union {u64 value;struct {u32 lo;s32 hi;} w;} Pair2;
typedef struct {u8 pad[0x148];Pair2 pos;} Obj2;
typedef struct {s32 zero0,zero4,a,b;Pair2 pos;s32 id,zero1c,size,zero24;} Out2;
typedef struct {s32 a,b;Pair2 pos;} Small2;
typedef struct {s32 zero,a,b,pad;Pair2 pos;s32 size;} Info2;
extern s32 cpk_get_eid_flag(void*),cpk_has_ready_itoc(void*),cpk_itoc_find_entry(void*,Info2*,s32),cpk_lookup_mapped_id(void*,s32,Out2*,Small2*);
s32 cpk_lookup_member_id(Obj2 *p,Out2 *out,Small2 *small,s32 arg3){
 Info2 info;s32 result; s32 id=arg3&65535; s32 ret;
 ret=cpk_get_eid_flag((u8*)p+0x28);
 if(ret!=1){
  ret=cpk_has_ready_itoc(p);
  if(ret==1){
   if(cpk_itoc_find_entry((u8*)p+0x10c,&info,id)!=0){
    if(small){small->b=info.b;small->a=info.a;small->pos.value=info.pos.value+p->pos.value;}
    if(out){out->id=id;out->b=info.b;out->a=info.a;out->zero0=0;out->zero4=0;out->zero1c=0;out->pos.value=info.pos.value+p->pos.value;out->size=info.size;}
    result=1;
   }else goto fail;
  }else goto fail;
 }else{
  ret=cpk_lookup_mapped_id(p,id,out,small);
  if(ret==1){
   result=1;
  }else{
fail:
   if(small){small->a=0;small->b=0;small->pos.w.lo=0;small->pos.w.hi=0;}
   result=0;
   if(out){out->zero0=0;out->zero4=0;out->a=0;out->b=0;out->pos.w.lo=0;out->pos.w.hi=0;out->id=0;out->zero1c=0;out->size=0;out->zero24=0;}
  }
 }
 return result;
}
