extern void gmo_bone_apply_channel(void*,s32,s32,void*,s32,f32);
extern f32 D_0895694C,D_08956950;
void gmo_bone_set_rotation_quaternion(void*p,void*v){if(p)gmo_bone_apply_channel(p,0x4b,0,v,4,D_0895694C);}
s32 *gmo_bone_get_rotation_quaternion(s32*p){s32*r=0;if(p)r=(p[6]&2)?p+36:0;return r;}
void gmo_bone_set_scale(void*p,void*v){if(p)gmo_bone_apply_channel(p,0x4c,0,v,3,D_08956950);}
extern f32 D_0895695C;
void gmo_bone_set_scale_4d(void*p,void*v){if(p)gmo_bone_apply_channel(p,0x4d,0,v,3,D_0895695C);}