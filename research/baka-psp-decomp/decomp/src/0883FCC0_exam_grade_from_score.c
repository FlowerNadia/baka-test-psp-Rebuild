extern u8 exam_grade_thresholds[];
u8 exam_grade_from_score(s32 unused,u8 a){s32 i;for(i=0;i<3;i++){if(a>=exam_grade_thresholds[i])return i;}return 2;}
typedef struct{u8 bytes[72];} Record72;
extern Record72 board_map_animation_defs[];
Record72*exam_subject_record(u8 a){if(a<8)return &board_map_animation_defs[a];return board_map_animation_defs;}
u8 board_map_anim_flag_is_set(u8*p){if(p[3]==1)return 1;return 0;}
extern u8 board_scene_state[];
extern void text_block_init(s32,s32,s32,s32,s32,s32);
extern void text_block_append_group(s32,s32,void*,s32,s32);
extern void text_block_build_texture(s32);
extern void text_block_set_centered(s32,s32);
extern void text_block_set_dialog_mode(s32,s32);
void exam_build_subject_notice(u8*p){u16 v[4];v[0]=0x68;v[1]=p[16]+0x69;v[2]=0x80;v[3]=0xffff;text_block_init(*(s32*)(board_scene_state+0x130),1,18,0,0,61);text_block_append_group(*(s32*)(board_scene_state+0x130),0,v,0,0);text_block_build_texture(*(s32*)(board_scene_state+0x130));text_block_set_centered(*(s32*)(board_scene_state+0x130),1);text_block_set_dialog_mode(*(s32*)(board_scene_state+0x130),1);}