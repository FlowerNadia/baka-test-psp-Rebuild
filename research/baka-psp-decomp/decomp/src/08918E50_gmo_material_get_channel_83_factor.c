/* identical to gmo_get_patch_division_scale (matched), with its names changed by decompdecomp */
typedef struct {s32 v[16];} Block64;
typedef struct {char pad[20];u32 flags;char pad2[68];s32 value;f32 scale;} ObjScale;
extern u8 D_08AEA5B0;extern s32 D_08AEA5B4;extern Block64 *D_08AEA5B8;extern Block64 D_08AEA5C0;extern f32 D_089568D0;
void gmo_set_texture_mapping_override(s32 a,Block64 *b){if(b){D_08AEA5C0=*b;b=&D_08AEA5C0;}D_08AEA5B0=(a!=0)|(b!=0);D_08AEA5B4=a;D_08AEA5B8=b;}
f32 gmo_material_get_channel_83_factor(ObjScale *p){f32 v=0.0f;if(p)v=p->scale;return v;}
void gmo_set_patch_division_scale(ObjScale *p,f32 f){if(p){p->scale=f;if(f!=D_089568D0)p->flags|=16;else p->flags&=~16;}}
s32 gmo_get_model_color_multiplier(ObjScale *p){s32 v=0;if(p)v=p->value;return v;}