typedef struct {f32 x,y,z,w;} V4;extern f32 math_cos_f32(f32),math_sin_f32(f32);extern f32 D_08956E88[];
V4 *gmo_quat_from_euler_zyx(V4 *a,const V4 *b){f32 t0,t1,t20,t202,t21,t22,t23,t232,t24,t25;
t20=b->x*D_08956E88[1];t23=b->y*D_08956E88[1];t24=b->z*D_08956E88[1];
t22=math_cos_f32(t20);t25=math_sin_f32(t20);t21=math_cos_f32(t23);t232=math_sin_f32(t23);t202=math_cos_f32(t24);t0=math_sin_f32(t24);t1=t202*t21;
a->x=t1*t25-t22*t0*t232;a->y=t22*t202*t232+t21*t0*t25;a->z=t22*t21*t0-t202*t232*t25;a->w=t1*t22+t0*t232*t25;return a;}