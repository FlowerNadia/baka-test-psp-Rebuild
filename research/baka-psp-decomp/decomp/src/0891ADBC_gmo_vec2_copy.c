extern void gmo_vec4_set(f32 *,f32,f32,f32,f32);
extern void gmo_vec3_set(f32 *,f32,f32,f32);
extern void gmo_vec2_set(f32 *,f32,f32);
void gmo_vec4_copy(f32*a,const f32*b){gmo_vec4_set(a,b[0],b[1],b[2],b[3]);}
void gmo_vec3_copy(f32*a,const f32*b){gmo_vec3_set(a,b[0],b[1],b[2]);}
f32 *gmo_mat4_copy(f32*a,const f32*b){gmo_vec4_copy(a,b);gmo_vec4_copy(a+4,b+4);gmo_vec4_copy(a+8,b+8);gmo_vec4_copy(a+12,b+12);return a;}
void gmo_vec2_copy(f32*a,const f32*b){gmo_vec2_set(a,b[0],b[1]);}