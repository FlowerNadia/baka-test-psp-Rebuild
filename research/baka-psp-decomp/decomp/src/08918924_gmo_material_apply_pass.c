/* Target executes flagged-object call before bounds checks; mark that branch likely. */
typedef struct Obj {s32 pad[2];void* override;s32 gap[3];u32 flags;s32 children[8];s32 count;}Obj;
extern s32 gmo_material_apply_implicit_pass(Obj*,void*,s32,s32),gmo_layer_apply(s32,void*,Obj*);
s32 gmo_material_apply_pass(Obj*p,void*g,s32 index){s32 result=index?0:0x82;
if(p && ((p->override?(g=p->override):g), !__builtin_expect(p->flags&0xff0000,1) || (index-=__builtin_allegrex_ext(p->flags,16,1),result=gmo_material_apply_implicit_pass(p,g,index,result),result==0))){
result=0;if(index>=0 && index<p->count)result=gmo_layer_apply(p->children[index],g,p);
}return result;}