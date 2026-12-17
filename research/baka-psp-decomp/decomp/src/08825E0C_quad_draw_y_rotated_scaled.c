/* identical to quad_draw_z_rotated_scaled (matched), with its names changed by decompdecomp */
struct Raw {int a,b,c,d;};
typedef struct { float x,y,z,w; } V;
typedef struct { char pad[8]; short x,y; int extra; } Vertex;
extern void vfpu_matrix4_identity(float*);
extern void vfpu_matrix4_rotate_y(float*,float*,float);
extern void vfpu_matrix4_add_translation_xyz(float*,float*,V*);
extern void vfpu_vec4_scale(V*,V*,float);
extern void vfpu_matrix4_transform_vec4(V*,float*,V*);
extern void render_draw_2d_triangle_strip(Vertex*,int);
void quad_draw_y_rotated_scaled(Vertex* dst,V* src,struct Raw c,float* out,float angle,float scale) {

 float m[16];
 V t; { struct Init {float a,b,c,d;}; ((struct Init*)&t)->a=0.0f; ((struct Init*)&t)->b=0.0f; ((struct Init*)&t)->c=0.0f; ((struct Init*)&t)->d=0.0f; }
 V v,r;
 int i;
 t.x=*(float*)&c.a/scale; t.y=*(float*)&c.b/scale;
 vfpu_matrix4_identity(m);
 vfpu_matrix4_rotate_y(m,m,angle);
 vfpu_matrix4_add_translation_xyz(m,m,&t);
 for(i=0;i<4;i++){
 vfpu_vec4_scale(&v,src+i,scale);
 vfpu_matrix4_transform_vec4(&r,m,&v);
 dst[i].x=(int)r.x; dst[i].y=(int)r.y;
 if(out){out[i*2]=r.x;out[i*2+1]=r.y;}
 }
 render_draw_2d_triangle_strip(dst,4);
}
