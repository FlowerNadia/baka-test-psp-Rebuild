s32 gmo_bone_get_base_pose(s32 *p) { return p ? p[4] : 0; }
s32 gmo_bone_get_morph_weights(s32 *p) { return p ? p[8] : 0; }
extern float D_08956944;
extern void gmo_bone_apply_channel(void *,s32,s32,float *,s32,float);
void gmo_bone_set_morph_position(void *p,float x) { float a[4]; if(p) { a[0]=x; gmo_bone_apply_channel(p,0x4f,0,a,1,D_08956944); } }