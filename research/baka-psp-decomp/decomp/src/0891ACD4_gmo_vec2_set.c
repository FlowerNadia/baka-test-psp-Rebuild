extern f32 D_08956E84;
f32 *gmo_vec4_set(f32*p,f32 a,f32 b,f32 c,f32 d){p[0]=a;p[1]=b;p[2]=c;p[3]=d;return p;}
f32 *gmo_vec3_set(f32*p,f32 a,f32 b,f32 c){p[0]=a;p[1]=b;p[2]=c;return p;}
f32 *gmo_vec2_set(f32*p,f32 a,f32 b){p[0]=a;p[1]=b;return p;}
f32 *gmo_mat4_set_translation_scale(f32*p,f32 a,f32 b,f32 c,f32 d,f32 e,f32 f){f32 one=D_08956E84;p[0]=d;p[5]=e;p[10]=f;p[12]=a;p[13]=b;p[14]=c;p[15]=one;((s32*)p)[1]=0;((s32*)p)[2]=0;((s32*)p)[3]=0;((s32*)p)[4]=0;((s32*)p)[6]=0;((s32*)p)[7]=0;((s32*)p)[8]=0;((s32*)p)[9]=0;((s32*)p)[11]=0;return p;}