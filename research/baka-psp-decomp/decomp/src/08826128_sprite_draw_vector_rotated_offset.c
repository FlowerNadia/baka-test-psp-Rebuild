static inline void setv(f32 *p,f32 x,f32 y,f32 z,f32 w){p[0]=x;}
typedef struct {f32 f[4];} V;
typedef struct {f32 f[16];} M;
typedef struct {s32 a,b;s16 x,y;} P;
extern void vfpu_matrix4_identity(M*);
extern void vfpu_matrix4_rotate_zyx(M*,M*,V*);
extern void vfpu_matrix4_add_translation_xyz(M*,M*,void*);
extern void vfpu_vec4_scale(V*,void*,f32);
extern void vfpu_matrix4_transform_vec4(V*,M*,V*);
extern void sprite_draw_tile_at(u16,s32,s16,s16,s32,s32);
void sprite_draw_vector_rotated_offset(u16 a,P*b,void*c,V copy,V copy2){
 M mat; f32 v[4]={0.f,0.f,0.f,0.f}; V t,out;
setv(v,copy.f[0],0.f,0.f,0.f);v[1]=copy.f[1];
vfpu_matrix4_identity(&mat);vfpu_matrix4_rotate_zyx(&mat,&mat,&copy2);
vfpu_matrix4_add_translation_xyz(&mat,&mat,v);vfpu_vec4_scale(&t,c,1.f);vfpu_matrix4_transform_vec4(&out,&mat,&t);
b->x+=(s32)out.f[0];b->y+=(s32)out.f[1];
sprite_draw_tile_at(a,b->a,b->x,b->y,65535,b->b);}