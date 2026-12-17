typedef struct {
 u8 b0,b1,b2,b3,id,b5,state,b7,timer,b9;
 u8 bA,bB,bC,bD,bE,bF,b10,b11,b12,b13,b14,b15,b16,b17;
 f32 f18,f1C,f20,f24;
 u32 value,value2,value3;
 u8 b34,b35,b36,b37,b38,b39,b3A,tick,b3C,b3D,b3E,b3F,b40,pad[3],b44;
} Screen;
typedef struct { char pad[304]; s32 h130,h134; } Handles;
typedef struct { char pad[9]; u8 id; u16 value; } Record;
extern s32 (*D_0893C00C[])();
extern Handles board_scene_state;
extern char board_player_table[];
extern Record *items_get_or_default(void*,s32);
extern void board_play_voice_unless_skipping(s32,s32);
extern void sound_play_rotating_effect(s32);
extern s32 wave_items_step(void*,s32);
extern void text_block_init(s32,s32,s32,s32,s32,s32);
extern void text_block_append_string(s32,s32,s32,s32,s32);
extern void text_block_build_texture(s32);
extern u32 exam_roll_score(s32,s32);
extern void exam_build_score_comparison(void*);
extern void board_player_set_visual_state(void*,s32);
extern u8 exam_pick_next_subject(void);
extern s32 board_current_player_is_cpu(void);
extern s32 board_reaction_try_begin(s32,s32,s32);
extern s32 board_dialogue_tick(void);
extern void board_dialogue_teardown(void);
extern void exam_build_subject_notice(void*);
extern s32 text_block_dialog_tick(s32);
extern void text_block_reset(s32);
s32 board_exam_tick(Screen *p) {
 u8 n=0;
 switch(p->state) {
 case 1:
 n=D_0893C00C[18](&p->bA,16,255);
 n+=D_0893C00C[18](&p->b16,6,128);
 if((u8)(n+wave_items_step(&p->b44,0))>=3) {
 board_play_voice_unless_skipping(41,items_get_or_default(board_player_table,p->id)->id);
 sound_play_rotating_effect(23); p->state=2;
 } break;
 case 2: if(++p->timer>=70) { p->timer=0; p->state=3; } break;
 case 3:
 if(D_0893C00C[19](&p->bA,16,0)) {
 text_block_init(board_scene_state.h134,0,14,176,184,61);
 text_block_append_string(board_scene_state.h134,0,99,42,17); text_block_build_texture(board_scene_state.h134);
 p->b1=1; p->state=4;
 } break;
 case 4:
 if(++p->b3>=6) { p->b3=0; if(++p->b2>=12) {
 p->b2=0; p->state=5; p->b1=0;
 p->value=exam_roll_score(p->b7,p->b5); p->value3=p->value;
 D_0893C00C[5](D_0893C00C[20]());
 { u16 add=D_0893C00C[6](10000-p->value); p->value2=p->value+add; }
 }} break;
 case 5:
 if(D_0893C00C[19](&p->b14,16,0)) { p->b3D=0; p->state=6; } break;
 case 6: p->b3C=1; p->state=7; break;
 case 7: if(++p->tick>=20) { p->tick=0; sound_play_rotating_effect(2); p->b38=1; p->state=8; } break;
 case 8: if(++p->tick>=20) { p->tick=0; sound_play_rotating_effect(2); p->b39=1; p->state=9; } break;
 case 9: if(++p->tick>=20) { p->tick=0; sound_play_rotating_effect(2); p->b3A=1; p->state=10; p->b35=1; } break;
 case 10: if(++p->timer>=60) { p->timer=0; p->state=11; } break;
 case 11:
 p->f20-=0.02f;
 if(p->f20<=1.0f) { p->f20=1.0f; n=1; }
 if((u8)(n+D_0893C00C[18](&p->b36,16,255))>=2) {
 u32 v=p->value; u8 id=p->id;
 if(v>=8000) {
 board_play_voice_unless_skipping(42,items_get_or_default(board_player_table,id)->id); p->b9=1;
 n=12; sound_play_rotating_effect(12); p->state=n;
 } else if(v>=6000) {
 board_play_voice_unless_skipping(43,items_get_or_default(board_player_table,id)->id);
 n=13; sound_play_rotating_effect(13); p->state=n;
 } else {
 board_play_voice_unless_skipping(44,items_get_or_default(board_player_table,id)->id);
 sound_play_rotating_effect(30); p->state=14;
 }
 } break;
 case 12:
 n=D_0893C00C[19](&p->bC,16,0);
 p->f1C+=0.04f;
 if(!(p->f1C<2.0f)) { p->f1C=2.0f; n++; }
 if(n>=2) { p->b9=0; p->state=16; } break;
 case 13: if(++p->timer>=20) { p->timer=0; p->state=16; } break;
 case 14: if(++p->timer>=40) { p->timer=0; p->f24=15.0f; p->state=15; } break;
 case 15: p->f18+=0.05f; if(!(p->f18<1.0f)) { p->f18=1.0f; p->state=16; } break;
 case 16:
 if(++p->timer>=90) {
 p->timer=0; p->state=17; p->b3C=0; p->b3E=1; exam_build_score_comparison(p);
 if(items_get_or_default(board_player_table,p->id)->value<p->value) board_player_set_visual_state(items_get_or_default(board_player_table,p->id),3);
 else if(p->value<items_get_or_default(board_player_table,p->id)->value) board_player_set_visual_state(items_get_or_default(board_player_table,p->id),4);
 } break;
 case 17:
 if(++p->timer>=90) {
 p->timer=0; p->b3E=0; p->b10=exam_pick_next_subject();
 if(p->b12) {
 u8 id=p->b10+62;
 if(board_reaction_try_begin(9,id,board_current_player_is_cpu())) { p->b3F=1; p->state=18; } else p->state=21;
 } else p->state=21;
 } break;
 case 18: if(board_dialogue_tick()) { board_dialogue_teardown(); p->b3F=0; exam_build_subject_notice(p); p->b40=1; p->state=19; } break;
 case 19: if(text_block_dialog_tick(board_scene_state.h130)==1) { text_block_reset(board_scene_state.h130); p->b40=0; p->state=21; } break;
 default: return 1;
 }
 return 0;
}
