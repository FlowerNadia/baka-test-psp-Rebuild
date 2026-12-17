typedef struct GU{u32 pad[2];u32*commands;}GU;extern GU*D_08AE9C88;
void gu_set_alpha_test(s32 a,s32 b,s32 c){u32*p=D_08AE9C88->commands;*p=((c&255)<<16)|((b&255)<<8)|a|0xdb000000;D_08AE9C88->commands=p+1;}
extern void gmo_unpack_rgba8(void*,s32*);
extern void gmo_material_apply_channel(void*,s32,s32,void*,s32,f32);
extern f32 D_08956D0C,D_08956D10,D_08956D14;
void gmo_material_set_color_83(void*a,s32 b,f32 f){struct{s32 words[4];f32 f;}v;if(a){gmo_unpack_rgba8(&v,&b);v.f=f;gmo_material_apply_channel(a,0x83,0,&v,5,D_08956D0C);}}
void gmo_material_set_color_84(void*a,s32 b){s32 v[4];if(a){gmo_unpack_rgba8(v,&b);gmo_material_apply_channel(a,0x84,0,v,4,D_08956D10);}}
void gmo_material_set_color_85(void*a,s32 b){s32 v[4];if(a){gmo_unpack_rgba8(v,&b);gmo_material_apply_channel(a,0x85,0,v,4,D_08956D14);}}
