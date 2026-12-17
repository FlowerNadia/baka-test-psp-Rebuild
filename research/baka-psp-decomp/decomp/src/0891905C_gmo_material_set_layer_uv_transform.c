extern s32 D_08AE9C10[];
s32 gu_swap_callback(s32 a,s32 b){s32 r=0;if(a!=1){if(a==4){r=D_08AE9C10[1];D_08AE9C10[1]=b;}}else{r=D_08AE9C10[0];D_08AE9C10[0]=b;}return r;}
extern void gmo_material_apply_channel(void*,s32,s32,void*,s32,f32);
extern f32 D_08956D24,D_08956D28;
void gmo_material_set_scalar_88(void*p,f32 v){f32 x;if(p){x=v;gmo_material_apply_channel(p,0x88,0,&x,1,D_08956D24);}}
void gmo_material_set_layer_uv_transform(void*p,s32 a,void*b){if(p)gmo_material_apply_channel(p,0x98,a,b,4,D_08956D28);}
void gmo_layer_set_blend_function(s32*p,s32 a,s32 b,s32 c){if(p){p[7]=c;p[5]=a;p[6]=b;}}