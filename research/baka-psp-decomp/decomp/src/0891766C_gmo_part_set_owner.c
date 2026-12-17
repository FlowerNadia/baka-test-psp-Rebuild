extern void gmo_object_set_owner(void*);
void gmo_part_set_owner(void*a){if(a)gmo_object_set_owner(a);}
extern void gmo_layer_release(s32),gmo_material_release(s32);
void gmo_material_clear_contents(void*a){s32 i,*p;if(a){i=0;if(*(s32*)((char*)a+0x3c)>0){p=(s32*)((char*)a+0x1c);do{ s32 v=*p; i++;p++;gmo_layer_release(v);}while(i<*(s32*)((char*)a+0x3c));}*(s32*)((char*)a+0x3c)=0;gmo_material_release(*(s32*)((char*)a+0x10));*(s32*)((char*)a+0x10)=0;}}
extern void gmo_material_finish_blend(void*,s32);
void gmo_material_update(void*a,s32 b,s32 flags){if(a && (flags&1))gmo_material_finish_blend(a,b);}
typedef struct Obj {s32 pad[2];void* override;s32 gap[3];u32 flags;s32 children[8];s32 count;}Obj;
extern s32 gmo_material_apply_implicit_pass(Obj*,void*,s32,s32),gmo_layer_apply(s32,void*,Obj*);
s32 gmo_material_apply_pass(Obj*p,void*g,s32 index){s32 result=index?0:0x82;if(p){if(p->override)g=p->override;if(p->flags&0xff0000){index-=__builtin_allegrex_ext(p->flags,16,1);result=gmo_material_apply_implicit_pass(p,g,index,result);if(result)return result;}result=0;if(index>=0 && index<p->count)result=gmo_layer_apply(p->children[index],g,p);}return result;}