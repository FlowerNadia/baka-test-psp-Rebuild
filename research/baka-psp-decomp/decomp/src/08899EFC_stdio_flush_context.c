/* identical to camera_copy_inverse_view_rotation (matched), with its names changed by decompdecomp */
typedef struct {f32 m[16];} Mat;
extern Mat stdio_fflush;
extern void stdio_walk_streams(void*,Mat*);
extern void gum_store_matrix(Mat*);
extern void vfpu_matrix4_inverse_rigid(Mat*,Mat*);
void stdio_flush_context(void *p){stdio_walk_streams(p,&stdio_fflush);}
void camera_update_inverse_view_rotation(void){Mat m;gum_store_matrix(&m);vfpu_matrix4_inverse_rigid(&stdio_fflush,&m);stdio_fflush.m[12]=0.0f;stdio_fflush.m[13]=0.0f;stdio_fflush.m[14]=0.0f;}
void quad_set_normalized_uv(f32*p,u16 a,u16 b,u16 c,u16 d,u16 e,u16 f){
 f32 w=(f32)a; s32 x=e,y=f; f32 l=(f32)x/w;f32 r=(f32)(x+c)/w;
 p[9]=l;p[0]=l;f32 h=(f32)b;f32 v=(f32)(y+d)/h;
 p[27]=r;p[18]=r;f32 t=(f32)y/h;p[19]=v;p[1]=v;p[28]=t;p[10]=t;
}
void quad_set_centered_x_and_y(f32*p,u16 a,f32 z){s32 n=a;f32 l=(f32)(-n>>1)*0.152f;f32 r=(f32)(n>>1)*0.152f;
p[16]=z;p[7]=z;p[15]=l;p[6]=l;p[34]=z;p[33]=r;p[24]=r;p[25]=z;
}