typedef struct{f32 x,y,z,w;} Vec4;
typedef struct{f32 m[16];} Mat4;
typedef struct{u8 pad[8];s16 x,y;u8 tail[4];} Vertex16;
typedef struct{f32 x,y;} Vec2;
extern void vfpu_matrix4_identity(Mat4*),vfpu_matrix4_rotate_z(Mat4*,Mat4*,f32),vfpu_matrix4_add_translation_xyz(Mat4*,Mat4*,Vec4*),vfpu_vec4_scale(Vec4*,Vec4*,f32),vfpu_matrix4_transform_vec4(Vec4*,Mat4*,Vec4*),render_draw_2d_triangle_strip(Vertex16*,s32);
typedef struct{s32 a,b,c,d;}Raw16;
static inline void zero_vec(Vec4*v){v->x=0.f;v->y=0.f;v->z=0.f;v->w=0.f;}
void quad_draw_z_rotated_axis_scale(Vertex16*out,Vec4*in,Raw16 pos,Vec2*optional,Vec4*scale,f32 angle){Mat4 m;union{Vec4 v;f32 a[4];}trans;Vec4 src,dst;s32 i;trans.a[0]=0.f;trans.a[1]=0.f;trans.a[2]=0.f;trans.a[3]=0.f;trans.v.x=*(f32*)&pos.a;trans.v.y=*(f32*)&pos.b;vfpu_matrix4_identity(&m);m.m[0]=scale->x;m.m[5]=scale->y;m.m[10]=scale->z;vfpu_matrix4_rotate_z(&m,&m,angle);vfpu_matrix4_add_translation_xyz(&m,&m,&trans.v);for(i=0;i<4;i++){vfpu_vec4_scale(&src,&in[i],1.f);vfpu_matrix4_transform_vec4(&dst,&m,&src);{f32 x=dst.x,y=dst.y;out[i].x=(s32)x;out[i].y=(s32)y;if(optional){optional[i].x=x;optional[i].y=y;}}}render_draw_2d_triangle_strip(out,4);}