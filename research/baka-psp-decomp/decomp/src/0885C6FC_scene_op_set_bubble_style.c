typedef struct {u8 p0[6];u8 mode;u8 p7[8];u8 selection;u8 p10[18];u8 enabled;u8 p23[33];u16*cursor;u8 tail[16];} ScriptState;
extern ScriptState board_reaction_state;
extern void voice_play_channel3_cue(u16,u8);
extern s32 slot_find_character(s32),slot_get_speaker(void);
extern void slot_set_speaker(s32),slot_set_speaker_for_character(s32),scene_play_relative_voice(s32,u16);
void scene_op_set_bubble_style(void){s32 r=0;u16*p=board_reaction_state.cursor;u16 v=p[1];if(v<3)r=v&255;board_reaction_state.selection=r;board_reaction_state.cursor=p+2;}
void scene_op_set_speaker_side(void){u16*p=board_reaction_state.cursor;u16 v=p[1];if(v==1){board_reaction_state.mode=1;board_reaction_state.enabled=1;}else if(v==2){board_reaction_state.mode=2;board_reaction_state.enabled=2;}else if(v==0)board_reaction_state.enabled=0;board_reaction_state.cursor=p+2;}
void scene_op_channel3_cue(void){u16*p=board_reaction_state.cursor;u16 v=p[1];if(v<22){u16 n=p[2];if(n<1){voice_play_channel3_cue(v,n&255);p=board_reaction_state.cursor;}}board_reaction_state.cursor=p+3;}
void scene_op_speaker_voice(void){s32 v=board_reaction_state.cursor[2]&255;if(!slot_find_character(v))slot_set_speaker(255);else if(slot_get_speaker()<7)slot_set_speaker_for_character(v);if(v>=13)v=13;if(!board_reaction_state.enabled)slot_set_speaker(255);scene_play_relative_voice(v,board_reaction_state.cursor[1]);board_reaction_state.cursor+=3;}