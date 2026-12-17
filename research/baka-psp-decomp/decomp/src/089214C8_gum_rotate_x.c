typedef struct {f32 x,y,z,w;} Vec;
typedef struct {Vec x,y,z,w;} Mat;
extern Mat *gum_current_matrix;extern s32 gum_current_mode,gum_matrix_dirty_flags[];extern f32 D_08956F80;
f32 math_sin_f32(f32);f32 math_cos_f32(f32);
static inline void mul(Mat *result,const Mat*a,const Mat*b){Mat t;
#define ROW(i,j) t.i.j=a->x.j*b->i.x+a->y.j*b->i.y+a->z.j*b->i.z+a->w.j*b->i.w
ROW(x,x);ROW(x,y);ROW(x,z);ROW(x,w);
ROW(y,x);ROW(y,y);ROW(y,z);ROW(y,w);
ROW(z,x);ROW(z,y);ROW(z,z);ROW(z,w);
ROW(w,x);ROW(w,y);ROW(w,z);ROW(w,w);
#undef ROW
*result=t;
}
void gum_rotate_x(f32 angle){
Mat r;f32 sn=math_sin_f32(angle),cs=math_cos_f32(angle);
r.x.x=1.0f;r.x.y=0.0f;r.x.z=0.0f;r.x.w=0.0f;
r.y.x=0.0f;r.y.y=cs;r.y.z=sn;r.y.w=0.0f;
r.z.x=0.0f;r.z.y=-sn;r.z.z=cs;r.z.w=0.0f;
r.w.x=0.0f;r.w.y=0.0f;r.w.z=0.0f;r.w.w=1.0f;
mul(gum_current_matrix,gum_current_matrix,&r);gum_matrix_dirty_flags[gum_current_mode]=1;
}
