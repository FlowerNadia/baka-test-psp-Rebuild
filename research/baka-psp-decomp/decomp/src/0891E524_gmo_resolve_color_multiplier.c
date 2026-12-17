extern void gmo_owner_list_init(void*),gmo_link_init(void*);
void gmo_init_owner_links(void*p){if(p){gmo_owner_list_init(p);gmo_link_init((char*)p+4);}}
void gmo_emit_bezier_commands(u32 **ctx,u32 type,u32 count,u32 primitive,u32 a,u32 b){
u32 *p=*ctx;u32 baseA,addrA,baseB,addrB;
*p++=type|0x12000000;*ctx=p;
baseA=((a>>24)&15)<<16|0x10000000;addrA=(a&0xFFFFFF)|0x02000000;
baseB=((b>>24)&15)<<16|0x10000000;addrB=(b&0xFFFFFF)|0x01000000;
p[2]=baseB;p[3]=addrB;p[0]=baseA;p[1]=addrA;*ctx=p+4;
if(type&0x1800){p[4]=0x04030001;p[5]=baseA;p[6]=addrA;*ctx=p+7;}
else {*ctx=p+7;p[4]=0;p[5]=0;p[6]=0;}
p=*ctx;*p++=(primitive<<8)|count|0x05000000;*ctx=p;
}
extern f32 *gum_current_matrix;extern s32 gum_current_mode,gum_matrix_dirty_flags[];extern f32 D_08956F50[];
void gum_load_identity(void){s32 i=15;f32 *p=gum_current_matrix;f32 *q=p;do{i--;*q++=0;}while(i>=0);p[0]=p[5]=p[10]=p[15]=1.0f;gum_matrix_dirty_flags[gum_current_mode]=1;}
typedef struct {u8 pad[0xA8];void *a,*b;u8 padB0[8];void *result;} Obj5;
extern Obj5 gmo_command_context;extern char gmo_modulated_color_scratch[];
extern void *gmo_modulate_rgba8(void*,void*,void*);
static inline void *combine5(void *a,void *b){if(a)return gmo_modulate_rgba8(gmo_modulated_color_scratch,a,b);return b;}
void gmo_resolve_color_multiplier(void){void *v=gmo_command_context.a;if(gmo_command_context.b){void *b=gmo_command_context.b;b=combine5(v,b);v=b;}gmo_command_context.result=v;}