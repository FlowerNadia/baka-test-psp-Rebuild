extern float D_08956944;
extern void gmo_bone_apply_channel(void *,s32,s32,float *,s32,float);
void gmo_bone_set_morph_position(void *p,float x) { if(p){float tmp=x;gmo_bone_apply_channel(p,0x4f,0,&tmp,1,1.0f);} }