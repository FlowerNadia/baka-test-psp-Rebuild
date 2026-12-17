extern f32 D_08956EB0;
extern f32 *gmo_mat4_from_quaternion(f32*,f32*);
extern f32 *gmo_mat4_set_translation_scale(f32*,f32,f32,f32,f32,f32,f32);
extern f32 *gmo_mat4_scale_basis(f32*,f32*,f32*);
void gmo_build_local_transform(f32*out,f32*pos,f32*rot,f32*scale,u32 flags){if(flags&2)gmo_mat4_from_quaternion(out,rot);else gmo_mat4_set_translation_scale(out,0.0f,0.0f,0.0f,D_08956EB0,D_08956EB0,D_08956EB0);if(flags&4)gmo_mat4_scale_basis(out,out,scale);if(flags&1){f32 x=pos[0],y=pos[1],z=pos[2];out[12]=x;out[13]=y;out[14]=z;}}