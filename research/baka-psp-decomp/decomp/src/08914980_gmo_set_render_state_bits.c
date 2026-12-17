typedef struct {s32 v[16];} Block64;
typedef struct {char pad[20];u32 flags;char pad2[68];s32 value;f32 scale;} ObjScale;
extern f32 D_089568D0;extern s32 D_08AEA5B4,D_08AEA5B8;extern Block64 D_08956E20;
void gmo_set_patch_division_scale(ObjScale *p,f32 f){if(p){p->scale=f;if(f!=D_089568D0)p->flags|=16;else p->flags&=~16;}}
void gmo_get_texture_mapping_override(s32 *a,s32 *b){if(a)*a=D_08AEA5B4;if(b)*b=D_08AEA5B8;}
void gmo_set_render_state_bits(void *p,s32 mask,s32 value){if(p){s32 *f=(s32 *)((char *)p+0x48);*f=(*f&~mask)|(mask&value);}}
void gmo_set_model_matrix(void *p,Block64 *b){if(p){if(!b)b=&D_08956E20;*(Block64 *)((char *)p+0x70)=*b;}}