typedef struct AssetNode{ s16 tag;u16 offset;s32 size;s32 child;}AssetNode;
typedef struct ModelNode {u8 p0[16];void *resource;u32 f14;u32 flags;s32 *items;u32 f20,f24;u8 *matrices;s32 itemCount,f30,matrixCount,f38,f3C,f40;f32 f44;u32 f48,f4C;u8 p50[32];f32 v70[4],v80[4],v90[4],vA0[4],mB0[16];}ModelNode;
extern void gmo_bone_clear_contents(ModelNode*);
extern s32 gmo_count_children(AssetNode*,s32);extern s32 gmo_replace_array(void*,s32);
extern void *gmo_bone_retain_or_clone(ModelNode*,s32);
extern s32 gmo_bone_set_skin_matrices(ModelNode*,void*,s32),gmo_bone_store_morph_weights(ModelNode*,void*,s32),gmo_bone_set_skin_bone_ids(ModelNode*,void*,s32);
extern void *gmo_vec3_copy(void*,void*),*gmo_mat4_copy(void*,void*),*gmo_quat_copy(void*,void*),*gmo_quat_from_euler_zyx(void*,void*),*gmo_quat_from_euler_yxz(void*,void*);
extern void *gmo_mat4_set_translation_scale(void*,f32,f32,f32,f32,f32,f32);
s32 gmo_bone_load_chunks(ModelNode*p,AssetNode*root){
 AssetNode *end;u8 *matData; s32 seen;f32 temp[4],temp2[4];s32 i,offset;u8 *src;u32 fl;
 if(p){if(root){
 gmo_bone_clear_contents(p);
 if(!gmo_replace_array(&p->items,gmo_count_children(root,0x4e)*4))return 0;
 matData=0;seen=0;end=(AssetNode*)((u8*)root+root->size);
 root=root->tag<0?end:(AssetNode*)((u8*)root+root->child);
 while(root<end){
 void *data=root->tag<0?(void*)((u8*)root+8):(void*)((u8*)root+root->offset);
 switch(root->tag&0x7fff){
 case 0x41:p->f3C=*(s32*)data;break;
 case 0x42:p->f40=*(s32*)data;fl=p->flags|0x800;goto setfl;
 case 0x43:if(!gmo_bone_store_morph_weights(p,(u8*)data+4,*(s32*)data))return 0;fl=__builtin_allegrex_ins(p->flags,0,8,2);fl|=0x100;goto setfl;
 case 0x44:if(!gmo_bone_set_skin_bone_ids(p,(u8*)data+4,*(s32*)data))return 0;fl=p->flags|0x400;goto setfl;
 case 0x45:matData=data;break;
 case 0x46:gmo_vec3_copy(p->v70,data);p->flags|=0x80;break;
 case 0x47:gmo_mat4_copy(p->mB0,data);p->flags|=0x40;break;
 case 0x48:gmo_vec3_copy(p->v80,data);p->flags|=1;break;
 case 0x49:gmo_vec3_copy(temp,data);gmo_quat_from_euler_zyx(p->v90,temp);p->flags|=2;break;
 case 0x4a:gmo_vec3_copy(temp2,data);gmo_quat_from_euler_yxz(p->v90,temp2);p->flags|=2;break;
 case 0x4b:gmo_quat_copy(p->v90,data);p->flags|=2;break;
 case 0x4c:gmo_vec3_copy(p->vA0,data);{u32 flags=p->flags;flags=__builtin_allegrex_ins(flags,0,2,3);flags|=4;p->flags=flags;}break;
 case 0x4d:gmo_vec3_copy(p->vA0,data);{u32 flags=p->flags;flags=__builtin_allegrex_ins(flags,0,2,3);flags|=8;p->flags=flags;}break;
 case 0x4e:p->items[p->itemCount++]=*(s32*)data;seen=1;break;
 case 0x4f:fl=__builtin_allegrex_ins(p->flags,0,8,2);fl|=0x200;p->f44=*(f32*)data;goto setfl;
 case 0xe1:gmo_vec3_copy(p->vA0,data);{u32 flags=p->flags;flags=__builtin_allegrex_ins(flags,0,2,3);flags|=16;p->flags=flags;}break;
 case 0xe2:if(!*(s32*)data)p->f4C=((s32*)data)[1];break;
 setfl: p->flags=fl; break;
 }
 root=(AssetNode*)((u8*)root+root->size);
 }
 p->flags|=0x40000000;
 if(!(p->flags&0x800))p->f40=seen?-1:0;
 if(p->flags&0x400){
 if(!gmo_bone_set_skin_matrices(p,0,p->matrixCount))return 0;
 i=0;if(p->matrixCount>0){src=matData+4;offset=0;
 do{
 if(matData && i<*(s32*)matData)gmo_mat4_copy(p->matrices+offset,src);
 else gmo_mat4_set_translation_scale(p->matrices+offset,0,0,0,1.0f,1.0f,1.0f);
 i++;offset+=64;src+=64;}while(i<p->matrixCount);
 }
 }
 p->resource=gmo_bone_retain_or_clone(p,16);return p->resource!=0;}return 0;}return 0;
}