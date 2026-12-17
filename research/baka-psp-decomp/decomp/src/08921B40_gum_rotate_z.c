typedef struct {f32 f0;f32 f1;f32 f2;f32 f3;f32 f4;f32 f5;f32 f6;f32 f7;f32 f8;f32 f9;f32 f10;f32 f11;f32 f12;f32 f13;f32 f14;f32 f15;} Matrix;
const f32 D_08956F88=1.0f;
extern Matrix *gum_current_matrix;
extern s32 gum_current_mode,gum_matrix_dirty_flags[4];
f32 math_sin_f32(f32);
f32 math_cos_f32(f32);
void gum_rotate_z(f32 angle){
Matrix r,t;f32 s=math_sin_f32(angle),c=math_cos_f32(angle);
r.f0=c;r.f1=s;r.f2=0.0f;
r.f4=-s;r.f5=c;r.f6=0.0f;
r.f8=0.0f;r.f9=0.0f;r.f10=D_08956F88;
r.f3=r.f2;r.f7=r.f2;r.f11=r.f2;
r.f12=r.f2;r.f13=r.f2;r.f14=r.f2;r.f15=D_08956F88;
{Matrix *a=gum_current_matrix;

t.f0=((a->f0*r.f0+a->f4*r.f1)+a->f8*r.f2)+a->f12*r.f3;
t.f1=((a->f1*r.f0+a->f5*r.f1)+a->f9*r.f2)+a->f13*r.f3;
t.f2=((a->f2*r.f0+a->f6*r.f1)+a->f10*r.f2)+a->f14*r.f3;
t.f3=((a->f3*r.f0+a->f7*r.f1)+a->f11*r.f2)+a->f15*r.f3;
t.f4=((a->f0*r.f4+a->f4*r.f5)+a->f8*r.f6)+a->f12*r.f7;
t.f5=((a->f1*r.f4+a->f5*r.f5)+a->f9*r.f6)+a->f13*r.f7;
t.f6=((a->f2*r.f4+a->f6*r.f5)+a->f10*r.f6)+a->f14*r.f7;
t.f7=((a->f3*r.f4+a->f7*r.f5)+a->f11*r.f6)+a->f15*r.f7;
t.f8=((a->f0*r.f8+a->f4*r.f9)+a->f8*r.f10)+a->f12*r.f11;
t.f9=((a->f1*r.f8+a->f5*r.f9)+a->f9*r.f10)+a->f13*r.f11;
t.f10=((a->f2*r.f8+a->f6*r.f9)+a->f10*r.f10)+a->f14*r.f11;
t.f11=((a->f3*r.f8+a->f7*r.f9)+a->f11*r.f10)+a->f15*r.f11;
t.f12=((a->f0*r.f12+a->f4*r.f13)+a->f8*r.f14)+a->f12*r.f15;
t.f13=((a->f1*r.f12+a->f5*r.f13)+a->f9*r.f14)+a->f13*r.f15;
t.f14=((a->f2*r.f12+a->f6*r.f13)+a->f10*r.f14)+a->f14*r.f15;
t.f15=((a->f3*r.f12+a->f7*r.f13)+a->f11*r.f14)+a->f15*r.f15;

}*gum_current_matrix=t;
gum_matrix_dirty_flags[gum_current_mode]=1;
}
