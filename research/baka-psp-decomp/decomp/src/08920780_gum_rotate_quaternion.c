typedef struct {f32 x,y,z,w;} Vec;
typedef struct {Vec x,y,z,w;} Mat;
extern Mat *gum_current_matrix;extern s32 gum_current_mode,gum_matrix_dirty_flags[];
static inline void mul(Mat *result,const Mat*a,const Mat*b){Mat t;
#define ROW(i,j) t.i.j=a->x.j*b->i.x+a->y.j*b->i.y+a->z.j*b->i.z+a->w.j*b->i.w
ROW(x,x);ROW(x,y);ROW(x,z);ROW(x,w);
ROW(y,x);ROW(y,y);ROW(y,z);ROW(y,w);
ROW(z,x);ROW(z,y);ROW(z,z);ROW(z,w);
ROW(w,x);ROW(w,y);ROW(w,z);ROW(w,w);
#undef ROW
*result=t;
}
void gum_rotate_quaternion(const Vec *q){
Mat r;
f32 x=q->x,y=q->y,z=q->z,w=q->w;
f32 x2=x+x,y2=y+y,z2=z+z,w2=w+w;
r.x.x=1.0f-y2*y-z2*z;r.x.y=x2*y+w2*z;r.x.z=z2*x-w2*y;r.x.w=0.0f;
r.y.x=x2*y-w2*z;r.y.y=1.0f-x2*x-z2*z;r.y.z=y2*z+w2*x;r.y.w=0.0f;
r.z.x=z2*x+w2*y;r.z.y=y2*z-w2*x;r.z.z=1.0f-x2*x-y2*y;r.z.w=0.0f;
r.w.x=0.0f;r.w.y=0.0f;r.w.z=0.0f;r.w.w=1.0f;
mul(gum_current_matrix,gum_current_matrix,&r);gum_matrix_dirty_flags[gum_current_mode]=1;
}