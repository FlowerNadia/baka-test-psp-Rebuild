s32 gmo_bone_get_base_pose(s32 *p) { s32 r=0; if(p) r=p[4]; return r; }
s32 gmo_bone_get_morph_weights(s32 *p) { s32 r=0; if(p) r=p[8]; return r; }
extern float D_08956944;
extern void gmo_bone_apply_channel(void *,s32,s32,float *,s32,float);
void gmo_bone_set_morph_position(void *p,float x) { if(p) gmo_bone_apply_channel(p,0x4f,0,&x,1,D_08956944); }
float gmo_bone_get_morph_position(float *p) { float r=0.0f; if(p) r=p[17]; return r; }