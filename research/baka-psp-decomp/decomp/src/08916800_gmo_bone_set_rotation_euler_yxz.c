extern f32 D_08956944,D_08956954,D_08956958;
extern void gmo_bone_apply_channel(void *,s32,s32,void *,s32,f32);
void gmo_bone_set_morph_position(void *p,f32 x){if(p){volatile f32 v=x;gmo_bone_apply_channel(p,0x4f,0,(void*)&v,1,D_08956944);}}
s32 *gmo_bone_get_scale(s32 *p){s32 *r=0;if(p)r=(p[6]&0x1c)?p+40:0;return r;}
void gmo_bone_set_rotation_euler_yxz(void *p,void *v){if(p)gmo_bone_apply_channel(p,0x4a,0,v,3,D_08956954);}
void gmo_bone_set_rotation_euler_zyx(void *p,void *v){if(p)gmo_bone_apply_channel(p,0x49,0,v,3,D_08956958);}