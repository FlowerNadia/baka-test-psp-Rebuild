typedef struct { f32 m0,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,m13,m14,m15; } Mat;
typedef struct {f32 x,y,z,w;} Vec;
/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 math_cos_f32(f32);                             /* extern */
f32 math_sin_f32(f32);                             /* extern */
const f32 D_08956F58=1.0f;
extern s32 gum_current_mode;
extern f32 *gum_current_matrix;
extern s32 gum_matrix_dirty_flags[];

void gum_rotate_xyz(Vec *v) {
 Mat m; Vec ss,cc; Mat out;
 ss.x=math_sin_f32(v->x); cc.x=math_cos_f32(v->x);
 ss.y=math_sin_f32(v->y); cc.y=math_cos_f32(v->y);
 ss.z=math_sin_f32(v->z); cc.z=math_cos_f32(v->z);
 m.m0=cc.z*cc.y;
 m.m1=cc.z*ss.y*ss.x+ss.z*cc.x;
 m.m2=-cc.z*ss.y*cc.x+ss.z*ss.x;
 m.m4=-ss.z*cc.y;
 m.m5=-ss.z*ss.y*ss.x+cc.z*cc.x;
 m.m6=ss.z*ss.y*cc.x+cc.z*ss.x;
 m.m8=ss.y; m.m9=-cc.y*ss.x;
 m.m3=0; m.m12=0; m.m13=0; m.m15=1.0f;
 m.m7=m.m3; m.m10=cc.y*cc.x; m.m11=m.m3; m.m14=m.m3;
 out.m0= ((Mat*)gum_current_matrix)->m0*m.m0+((Mat*)gum_current_matrix)->m4*m.m1+((Mat*)gum_current_matrix)->m8*m.m2+((Mat*)gum_current_matrix)->m12*m.m3;
 out.m1= ((Mat*)gum_current_matrix)->m1*m.m0+((Mat*)gum_current_matrix)->m5*m.m1+((Mat*)gum_current_matrix)->m9*m.m2+((Mat*)gum_current_matrix)->m13*m.m3;
 out.m2= ((Mat*)gum_current_matrix)->m2*m.m0+((Mat*)gum_current_matrix)->m6*m.m1+((Mat*)gum_current_matrix)->m10*m.m2+((Mat*)gum_current_matrix)->m14*m.m3;
 out.m3= ((Mat*)gum_current_matrix)->m3*m.m0+((Mat*)gum_current_matrix)->m7*m.m1+((Mat*)gum_current_matrix)->m11*m.m2+((Mat*)gum_current_matrix)->m15*m.m3;
 out.m4= ((Mat*)gum_current_matrix)->m0*m.m4+((Mat*)gum_current_matrix)->m4*m.m5+((Mat*)gum_current_matrix)->m8*m.m6+((Mat*)gum_current_matrix)->m12*m.m7;
 out.m5= ((Mat*)gum_current_matrix)->m1*m.m4+((Mat*)gum_current_matrix)->m5*m.m5+((Mat*)gum_current_matrix)->m9*m.m6+((Mat*)gum_current_matrix)->m13*m.m7;
 out.m6= ((Mat*)gum_current_matrix)->m2*m.m4+((Mat*)gum_current_matrix)->m6*m.m5+((Mat*)gum_current_matrix)->m10*m.m6+((Mat*)gum_current_matrix)->m14*m.m7;
 out.m7= ((Mat*)gum_current_matrix)->m3*m.m4+((Mat*)gum_current_matrix)->m7*m.m5+((Mat*)gum_current_matrix)->m11*m.m6+((Mat*)gum_current_matrix)->m15*m.m7;
 out.m8= ((Mat*)gum_current_matrix)->m0*m.m8+((Mat*)gum_current_matrix)->m4*m.m9+((Mat*)gum_current_matrix)->m8*m.m10+((Mat*)gum_current_matrix)->m12*m.m11;
 out.m9= ((Mat*)gum_current_matrix)->m1*m.m8+((Mat*)gum_current_matrix)->m5*m.m9+((Mat*)gum_current_matrix)->m9*m.m10+((Mat*)gum_current_matrix)->m13*m.m11;
 out.m10= ((Mat*)gum_current_matrix)->m2*m.m8+((Mat*)gum_current_matrix)->m6*m.m9+((Mat*)gum_current_matrix)->m10*m.m10+((Mat*)gum_current_matrix)->m14*m.m11;
 out.m11= ((Mat*)gum_current_matrix)->m3*m.m8+((Mat*)gum_current_matrix)->m7*m.m9+((Mat*)gum_current_matrix)->m11*m.m10+((Mat*)gum_current_matrix)->m15*m.m11;
 out.m12= ((Mat*)gum_current_matrix)->m0*m.m12+((Mat*)gum_current_matrix)->m4*m.m13+((Mat*)gum_current_matrix)->m8*m.m14+((Mat*)gum_current_matrix)->m12*m.m15;
 out.m13= ((Mat*)gum_current_matrix)->m1*m.m12+((Mat*)gum_current_matrix)->m5*m.m13+((Mat*)gum_current_matrix)->m9*m.m14+((Mat*)gum_current_matrix)->m13*m.m15;
 out.m14= ((Mat*)gum_current_matrix)->m2*m.m12+((Mat*)gum_current_matrix)->m6*m.m13+((Mat*)gum_current_matrix)->m10*m.m14+((Mat*)gum_current_matrix)->m14*m.m15;
 out.m15= ((Mat*)gum_current_matrix)->m3*m.m12+((Mat*)gum_current_matrix)->m7*m.m13+((Mat*)gum_current_matrix)->m11*m.m14+((Mat*)gum_current_matrix)->m15*m.m15;
 *(Mat*)gum_current_matrix=out; gum_matrix_dirty_flags[gum_current_mode]=1; }