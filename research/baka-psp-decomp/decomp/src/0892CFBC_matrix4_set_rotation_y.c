/* identical to matrix4_set_rotation_x (matched), with its names changed by decompdecomp */
extern void vfpu_matrix4_identity(s32),vfpu_matrix4_rotate_y(s32,s32,f32),vfpu_matrix4_rotate_zyx(s32,s32,void*);
extern s32 vfpu_matrix4_inverse(s32,void*,s32);
void matrix4_set_rotation_y(s32 p,f32 f){vfpu_matrix4_identity(p);vfpu_matrix4_rotate_y(p,0,f);}
s32 matrix4_invert_or_identity(s32 a,s32 p){s32 tmp;if(vfpu_matrix4_inverse(p,&tmp,a)==0){vfpu_matrix4_identity(p);return 0;}return 1;}
extern u32 gu_light_vtable;extern void game_heap_free_dispatch(void*);
void gu_light_object_destroy(void *p,s32 f){if(p){*(void**)((char*)p+0x34)=&gu_light_vtable;if(f&1)game_heap_free_dispatch(p);}}
void matrix4_set_euler_rotation(s32 p,f32 x,f32 y,f32 z){f32 v[4];vfpu_matrix4_identity(p);v[0]=x;v[1]=y;v[2]=z;v[3]=0.0f;vfpu_matrix4_rotate_zyx(p,0,v);}
