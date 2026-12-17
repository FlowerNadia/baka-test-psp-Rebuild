extern void gmo_bone_apply_channel(void *,s32,s32,void *,s32,f32);
extern f32 D_0895693C, D_08956940;
s32 gmo_bone_get_owner(s32 *p){s32 r=0;if(p)r=p[2];return r;}
void gmo_bone_set_parent_id(s32 *p,s32 v){if(p)p[15]=v;}
void gmo_bone_set_part_mask(void *p,s32 v){f32 x;if(p){x=(f32)v;gmo_bone_apply_channel(p,0x42,0,&x,1,D_0895693C);}}
void gmo_bone_set_morph_weights(void *p,void *v,s32 n){if(p)gmo_bone_apply_channel(p,0x43,0,v,n,D_08956940);}