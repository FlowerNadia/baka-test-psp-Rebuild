extern float D_08956944;
extern void gmo_bone_apply_channel(void *,s32,s32,float *,s32,float);
extern void gmo_object_set_owner(void *);
void gmo_bone_set_morph_position(void *p,float x) { if(p) { float local=x; gmo_bone_apply_channel(p,0x4f,0,&local,1,D_08956944); } }
s32 gmo_bone_get_skin_bone_count(s32 *p) { s32 r=0; if(p) r=p[13]; return r; }
void gmo_bone_set_owner(void *a) { if(a) gmo_object_set_owner(a); }
s32 *gmo_bone_get_translation(s32 *p) { s32 *r=0; if(p) r=(p[6]&1)?p+32:0; return r; }