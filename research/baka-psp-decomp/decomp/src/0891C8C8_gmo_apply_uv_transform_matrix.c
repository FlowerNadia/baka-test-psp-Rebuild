extern s32 gmo_alloc_pool0(s32);extern void gmo_free_pool0(s32);
s32 gmo_replace_array(s32*a,s32 b){s32 p=*a;s32 r;if(p)gmo_free_pool0(p);r=1;if(b>0){p=gmo_alloc_pool0(b);*a=p;r=p!=0;}else *a=0;return r;}
extern f32 D_08956EE8[];
extern void gmo_mat4_set_translation_scale(void*,f32,f32,f32,f32,f32,f32),gmo_mat4_multiply(void*,void*,void*);
void*gmo_apply_uv_transform_matrix(void*a,void*b,f32*c){f32 m[16];gmo_mat4_set_translation_scale(m,c[0],c[1],0.0f,c[2],c[3],1.0f);gmo_mat4_multiply(a,b,m);return a;}
extern u32 gmo_command_cursor; typedef struct{u32 unused[2],cursor,end;}CmdBuf;
void gmo_emit_ge_return(void){CmdBuf*p=(CmdBuf*)((char*)&gmo_command_cursor-8);if(p->end<p->cursor+4){p->end=0;return;}*(u32*)gmo_command_cursor=0x0b000000;gmo_command_cursor+=4;}