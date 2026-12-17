extern void *gmo_alloc_pool0(u32);
extern void gmo_init_owner_links(void *);
extern void gmo_resource_release(void *);
extern s32 resource_load_chunks(void *,void *);
extern void gmo_mat4_set_translation_scale(void *,f32,f32,f32,f32,f32,f32);
extern void gmo_vec3_set(void *,f32,f32,f32);
extern void gmo_uv_transform_set(void *,f32,f32,f32,f32);
extern const f32 D_089568C8,D_089568CC;
extern const u32 D_08956E80;
void *gmo_resource_create(void *arg) {
 u32 *p=gmo_alloc_pool0(0x120); if (!p) return 0;
 gmo_init_owner_links(p);
 p[4]=1;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;p[10]=0;p[11]=0;p[12]=0;p[13]=0;p[14]=0;p[15]=0;
 p[16]=-1;*(f32*)(p+17)=D_089568C8;p[18]=0xfcff;p[19]=0;p[20]=-1;p[21]=255;p[22]=0x10001;p[23]=D_08956E80;*(f32*)(p+24)=D_089568CC;p[25]=0;
 gmo_mat4_set_translation_scale(p+28,0.0f,0.0f,0.0f,D_089568CC,D_089568CC,D_089568CC);
 gmo_vec3_set(p+44,0.0f,0.0f,0.0f);
 gmo_vec3_set(p+48,0.0f,0.0f,0.0f);
 gmo_mat4_set_translation_scale(p+52,0.0f,0.0f,0.0f,D_089568CC,D_089568CC,D_089568CC);
 gmo_uv_transform_set(p+68,0.0f,0.0f,D_089568CC,D_089568CC);
 if(arg && !resource_load_chunks(p,arg)){gmo_resource_release(p);return 0;}
 return p;
}