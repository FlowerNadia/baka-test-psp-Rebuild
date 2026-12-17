typedef struct {u8 pad[0x58];s16 x,y;u8 p5c[5];u8 flags;u8 p62[6];} EntryD664;
typedef struct {u8 pad[0x95c];EntryD664 entry[7];} TableD664;
extern TableD664 dialogue_script_state;
extern void vfpu_matrix4_identity(f32*);
extern void vfpu_matrix4_rotate_x(f32*,f32*,f32),vfpu_matrix4_rotate_y(f32*,f32*,f32),vfpu_matrix4_rotate_z(f32*,f32*,f32);
extern void vfpu_matrix4_add_translation_xyz(f32*,f32*,f32*),vfpu_matrix4_transform_vec4(f32*,f32*,f32*);
extern void vfpu_vec4_scale(f32*,f32*,f32);
void scenario_apply_slot_rotation_offset(u16 idArg,s16 angleArg,s16 *x,s16 *y){
f32 matrix[16]; f32 origin[4]={0.0f,0.0f,0.0f,0.0f},out[4]={0.0f,0.0f,0.0f,0.0f},in[4]={0.0f,0.0f,0.0f,0.0f};
EntryD664 *e;u16 id=idArg;
e=&dialogue_script_state.entry[id];
s16 angle=angleArg;
if(id<7 && (e->flags&7)){
angle%=360;vfpu_matrix4_identity(matrix);
if(angle<0)angle+=360;
if(e->flags&1){f32 f=angle,r;if(f<180.0f)r=f/180.0f;else {f-=360.0f;r=f/180.0f;}vfpu_matrix4_rotate_x(matrix,matrix,r*3.1415927f);}
if(e->flags&2){f32 f=angle,r;if(f<180.0f)r=f/180.0f;else {f-=360.0f;r=f/180.0f;}vfpu_matrix4_rotate_y(matrix,matrix,r*3.1415927f);}
if(e->flags&4){f32 f=angle,r;if(f<180.0f)r=(f/180.0f)*3.1415927f;else r=((f-360.0f)/180.0f)*3.1415927f;vfpu_matrix4_rotate_z(matrix,matrix,r);}
origin[0]=0;origin[1]=0;origin[2]=0;origin[3]=1;
vfpu_matrix4_add_translation_xyz(matrix,matrix,origin);
origin[0]=e->x;origin[1]=e->y;origin[2]=0;origin[3]=1;
vfpu_vec4_scale(in,origin,1.0f);
vfpu_matrix4_transform_vec4(out,matrix,in);
*x+=(s32)(out[0]-origin[0]);*y+=(s32)(out[1]-origin[1]);
}
}
