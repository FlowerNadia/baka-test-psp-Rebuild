/* Hypothesis: explicit outer-then goto retains missing b/nop after helper's merge. */
typedef struct Rec { u32 a,b,c,d,e; float x,y; u32 h,i,j; } Rec;
extern struct {u8 bytes[124];s32 field;} board_scene_state;
extern u8 board_player_table[];
extern struct {void *a[4]; s32 (*cb)(s32);} pad_api;
extern struct {void *a[18]; u32 (*up)(void*,s32,s32);u32 (*down)(void*,s32,s32);} D_0893C00C;
extern Rec *items_get_or_default(void*,s32);
extern u8 *board_get_card_record(s32);
extern void voice_play_group_for_character(s32,s32),sound_play_rotating_effect(s32),board_camera_pan_to_player(void*),board_event_overlay_begin(s32,s32,s32),card_use_begin(void*,s32,s32),card_build_target_tile_prompt(void*),board_dialogue_teardown(void),board_player_relocate(void*,s32),board_players_snap_to_tiles(void*);
extern s32 board_group_change_tick(void),board_motion_step(void*),board_current_player_is_cpu(void),board_event_overlay_tick(void),card_use_prompt_prepare_tick(void*),card_use_poll_choice(void*),card_use_apply_effect_tick(void*),board_reaction_try_begin(s32,s32,s32),board_dialogue_tick(void),board_info_panel_step_alpha(s32,s32);
static inline s32 select7(s32 type,typeof(board_scene_state)*state,u8 one){s32 r=one;if(type!=3){r=D_0893C00C.up(state->bytes+22,24,255);goto done7;}else r=one;done7:return r;}
static inline s32 eq7(s32 a,u8 b){return a==b;}
s32 card_use_tick(u8 *p) {
typeof(board_scene_state) *state; u8 *bank; Rec copy; Rec *saved; s32 r,n; u8 id,next;
pad_api.cb(0);state=&board_scene_state;bank=board_player_table;
saved=items_get_or_default(bank,state->bytes[0x46]);
copy=*items_get_or_default(bank,state->bytes[0x46]);
switch(p[0]) {
case 0:p[0]=1;if(p[5]==1)p[0]=5;else voice_play_group_for_character(0x30,((u8*)&copy)[9]);break;
case 1:if(card_use_prompt_prepare_tick(p)){p[4]=1;p[11]=1;p[0]=2;}break;
case 2:r=D_0893C00C.down(state->bytes+0x16,24,0);if((u32)(r+D_0893C00C.up(p+6,24,255))>=2)p[0]=3;break;
case 3:r=card_use_poll_choice(p);if(r==1){sound_play_rotating_effect(0);p[4]=0;p[11]=0;n=*board_get_card_record(p[1]);if(n==1||n==2){p[13]=1;state->bytes[0x22]=1;p[0]=4;card_build_target_tile_prompt(p);}else p[0]=5;}else if(r==2){sound_play_rotating_effect(1);p[9]=2;board_camera_pan_to_player(&copy);p[0]=8;}break;
case 4:if(D_0893C00C.up(p+14,24,255))p[0]=5;break;
case 5:r=card_use_apply_effect_tick(p);if(r==1){board_players_snap_to_tiles(bank);p[9]=1;p[0]=8;}else if(r==2){board_camera_pan_to_player(&copy);board_players_snap_to_tiles(bank);p[9]=2;p[0]=8;}else if(r==4){p[9]=1;p[0]=6;}break;
case 6:id=((u8*)items_get_or_default(bank,p[2]))[9];if(board_reaction_try_begin(id,28,board_current_player_is_cpu()))p[0]=7;break;
case 7:if(board_dialogue_tick()){board_dialogue_teardown();board_players_snap_to_tiles(bank);p[0]=8;}break;
case 8:if(D_0893C00C.down(p+6,24,0)>=1U){next=14;if(p[9]!=2)next=9;p[0]=next;}break;
case 9:if(board_get_card_record(p[1])[4]==3){if(*board_get_card_record(p[1])!=3){if(board_info_panel_step_alpha(state->field,0))p[0]=10;}else p[0]=14;board_camera_pan_to_player(&copy);}else{board_camera_pan_to_player(&copy);p[0]=13;}break;
case 10:if(board_motion_step(state->bytes+168)){board_event_overlay_begin(5,0,0);p[0]=11;}break;
case 11:if(board_event_overlay_tick()){board_player_relocate(saved,p[10]);board_players_snap_to_tiles(bank);board_camera_pan_to_player(saved);board_event_overlay_begin(6,0,0);p[0]=12;}break;
case 12:if(board_motion_step(state->bytes+168)&&board_event_overlay_tick()){board_camera_pan_to_player(&copy);p[0]=14;}break;
case 13:if(board_group_change_tick()){board_camera_pan_to_player(&copy);p[0]=14;}break;
case 14:{if(p[5]==0){r=select7(board_get_card_record(p[1])[4],state,1);goto outer7;}else r=1;outer7:r+=board_motion_step(state->bytes+168);if((u32)(r+board_info_panel_step_alpha(state->field,1))>=3){state->bytes[34]=0;next=16;if(eq7(p[9],1))next=15;p[0]=next;}break;}
case 15:n=p[16]+1;p[16]=n;if((n&255)>=20){p[16]=0;p[0]=16;}break;
default:id=p[9];card_use_begin(p,0,0);return id&255;
}return 0;
}
