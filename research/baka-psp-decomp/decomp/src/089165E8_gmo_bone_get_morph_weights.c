s32 gmo_bone_get_morph_weights(s32 *p) { if(!p) return 0; return p[8]; }
extern float D_08956944; extern void gmo_bone_apply_channel(void *,s32,s32,float *,s32,float);
void gmo_bone_set_morph_position(void *p,float x) { if(p) gmo_bone_apply_channel(p,0x4f,0,&x,1,D_08956944); }