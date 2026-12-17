extern u8 exam_grade_thresholds[];
u8 exam_grade_from_score(s32 unused,u8 a){s32 i;for(i=0;i<3;i++){if(a>=exam_grade_thresholds[i])return i;}return 2;}
typedef struct{u8 bytes[72];} Record72;
extern Record72 board_map_animation_defs[];
void*exam_subject_record(s32 a){void*r=board_map_animation_defs;a&=255;if(a<8)r=(u8*)r+a*72;return r;}
s32 board_map_anim_flag_is_set(u8*p){s32 r;switch(p[3]){case 1:r=1;break;default:return 0;}return r;}
typedef struct{u8 pad[0x130];s32 handle;} UIState;
extern UIState board_scene_state;
extern void text_block_init(s32,s32,s32,s32,s32,s32);
extern void text_block_append_group(s32,s32,void*,s32,s32);
extern void text_block_build_texture(s32);
extern void text_block_set_centered(s32,s32);
extern void text_block_set_dialog_mode(s32,s32);
void exam_build_subject_notice(u8*p){u16 v[4];v[0]=0x68;v[2]=0x80;v[3]=0xffff;v[1]=p[16]+0x69;text_block_init(board_scene_state.handle,1,18,0,0,61);text_block_append_group(board_scene_state.handle,0,v,0,0);text_block_build_texture(board_scene_state.handle);text_block_set_centered(board_scene_state.handle,1);text_block_set_dialog_mode(board_scene_state.handle,1);}