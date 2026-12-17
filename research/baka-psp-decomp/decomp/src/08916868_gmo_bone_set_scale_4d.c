extern void gmo_bone_apply_channel(void*,s32,s32,f32*,s32,f32);
extern f32 D_0895695C;
void gmo_bone_set_scale_4d(void*p,f32*v){if(p)gmo_bone_apply_channel(p,0x4d,0,v,3,D_0895695C);}
s32 gmo_bone_get_rotation_quaternion(s32*p){s32 r=0;if(p)r=(p[6]&2)?(s32)p+0x90:0;return r;}