extern f32 D_08956E90;
f32 math_cos_f32(f32);
f32 math_sin_f32(f32);
f32 *gmo_quat_from_euler_yxz(f32 *out, const f32 *in) {
 f32 a=in[0]*D_08956E90,b=in[1]*D_08956E90,c=in[2]*D_08956E90;
 f32 sa=math_cos_f32(a),ca=math_sin_f32(a);
 f32 sb=math_cos_f32(b),cb=math_sin_f32(b);
 f32 sc=math_cos_f32(c),cc=math_sin_f32(c);
 out[0]=sb*sc*ca+cb*sa*cc;
 out[1]=cb*sa*sc-sb*ca*cc;
 out[2]=sb*sa*cc-cb*sc*ca;
 out[3]=sb*sa*sc+cb*ca*cc;
 return out;
}