typedef struct Chunk {s16 type;u16 header;u32 size;u32 child;} Chunk;
typedef struct Resource {u8 pad[0x14];u32 flags;void **lists[5];s32 counts[5];u8 pad2[0x24];u8 blob[0x4c];f32 vector1[4];f32 vector2[4];f32 matrix[16];f32 params[4];} Resource;
void resource_clear_contents(Resource*);s32 gmo_count_children(Chunk*,s32);s32 gmo_replace_array(void*,s32);
void *gmo_bone_create(Chunk*);void *gmo_part_create(Chunk*);void *gmo_material_create(Chunk*);void *gmo_texture_create(Chunk*);void *gmo_motion_create(Chunk*);
void gmo_vec3_copy(void*,void*);void gmo_mat4_set_translation_scale(void*,f32,f32,f32,f32,f32,f32);void gmo_uv_transform_set(void*,f32,f32,f32,f32);s32 gmo_copy_pool0_array(void*,void*,s32);void sceKernelDcacheWritebackAll(void);
static inline Chunk* first_child(Chunk*p){return p->type<0?(Chunk*)((u8*)p+p->size):(Chunk*)((u8*)p+p->child);}
static inline u8* chunk_data(Chunk*p){return p->type<0?(u8*)p+8:(u8*)p+p->header;}
static inline s32 chunk_length(Chunk*p){return p->type<0?p->size-8:*(s32*)((u8*)p+12)-p->header;}
s32 resource_load_chunks(Resource*r,Chunk*root){
s32 n4,n5,n8,n10,n11;Chunk *end;void*v;u8*d;
if(!r)return 0;if(!root)return 0;
resource_clear_contents(r);
n4=gmo_count_children(root,4);n5=gmo_count_children(root,5);n8=gmo_count_children(root,8);n10=gmo_count_children(root,10);n11=gmo_count_children(root,11);
if(!gmo_replace_array(&r->lists[0],n4*4) || !gmo_replace_array(&r->lists[1],n5*4) || !gmo_replace_array(&r->lists[2],n8*4) || !gmo_replace_array(&r->lists[3],n10*4) || !gmo_replace_array(&r->lists[4],n11*4))return 0;
end=(Chunk*)((u8*)root+root->size);
for(root=first_child(root);root<end;root=(Chunk*)((u8*)root+root->size)){
switch(root->type&0x7fff){
case 4:v=gmo_bone_create(root);if(!v)return 0;r->lists[0][r->counts[0]++]=v;break;
case 5:v=gmo_part_create(root);if(!v)return 0;r->lists[1][r->counts[1]++]=v;break;
case 8:v=gmo_material_create(root);if(!v)return 0;r->lists[2][r->counts[2]++]=v;break;
case 10:v=gmo_texture_create(root);if(!v)return 0;r->lists[3][r->counts[3]++]=v;break;
case 11:v=gmo_motion_create(root);if(!v)return 0;r->lists[4][r->counts[4]++]=v;break;
case 20:d=chunk_data(root);r->flags|=1;gmo_vec3_copy(r->vector1,d);gmo_vec3_copy(r->vector2,d+12);break;
case 21:d=chunk_data(root);if(*(s32*)d==3){r->flags|=4;gmo_uv_transform_set(r->params,((f32*)d)[1],((f32*)d)[2],((f32*)d)[3],((f32*)d)[4]);}else if(*(s32*)d==0x180){r->flags|=2;gmo_mat4_set_translation_scale(r->matrix,((f32*)d)[1],((f32*)d)[2],((f32*)d)[3],((f32*)d)[4],((f32*)d)[5],((f32*)d)[6]);}break;
case 22:d=chunk_data(root);if((*(u32*)d&7)==0){if(!gmo_copy_pool0_array(r->blob,d,chunk_length(root)))return 0;}break;
}}
sceKernelDcacheWritebackAll();return 1;
}
