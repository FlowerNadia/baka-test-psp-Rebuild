typedef struct {u8 state,index,pad[7],id,visible,padB[9];u8 sub[0x2aa];u8 timer;} Obj564;
extern s32 board_round_event_intro_reactions[],board_round_event_outro_reactions[];extern u8 board_player_table[];
extern s32 board_round_event_roll_trigger(Obj564*),board_round_event_dispatch_effect(Obj564*),board_round_event_set_enabled(Obj564*,s32),board_round_event_choose_effect(Obj564*);
extern s32 board_current_player_is_cpu(void),board_reaction_try_begin(u8,u8,s32),board_dialogue_tick(void),board_group_change_tick(void);
extern void board_dialogue_teardown(void),board_snapshot_group_owners(void),board_round_event_reset_work(Obj564*);
extern void text_block_init(void*,s32,s32,s32,s32,s32),text_block_append_string(void*,s32,s32,s32,s32),text_block_build_texture(void*),text_block_set_centered(void*,s32),text_block_set_dialog_mode(void*,s32);
extern s32 text_block_dialog_tick(void*),select_first_byte_excluding(void*,s32);
extern u8 *items_get_or_default(void*,s32),*board_get_turn_info(void);
extern void board_set_focus_player(u8);
s32 board_round_event_tick(Obj564 *p){
s32 state=p->state;
switch(state){
case 0:
if(!board_round_event_roll_trigger(p)){p->timer=100;p->state=8;}
else{u8 t=p->timer;u8 n=0;if(t>=20)n=t-20;p->timer=n;p->index=board_round_event_choose_effect(p);p->state=1;}break;
case 1:{u8 snd=board_round_event_intro_reactions[p->index];u8 next=12;if(board_reaction_try_begin(9,snd,board_current_player_is_cpu()))next=2;p->state=next;}break;
case 2:if(board_dialogue_tick()){board_dialogue_teardown();board_snapshot_group_owners();p->state=3;}break;
case 3:if(board_round_event_dispatch_effect(p)==1)p->state=4;break;
case 4:p->state=5;break;
case 5:if(board_group_change_tick())p->state=6;break;
case 6:{u8 id=p->id;u8 snd=board_round_event_outro_reactions[p->index];u8 next=12;if(board_reaction_try_begin(id,snd,board_current_player_is_cpu()))next=7;p->state=next;}break;
case 7:if(board_dialogue_tick()){board_dialogue_teardown();p->state=12;}break;
case 8:if(board_round_event_set_enabled(p,0)){void *sub=p->sub;text_block_init(sub,0,18,0,0,61);text_block_append_string(sub,0,64,0,0);text_block_build_texture(sub);{u8 visible=1;text_block_set_centered(sub,1);text_block_set_dialog_mode(sub,1);p->visible=visible;p->state=9;}}break;
case 9:if(text_block_dialog_tick(p->sub)){p->visible=0;p->state=10;}break;
case 10:{void *ctx=board_player_table;u8 next=12;u8 id=items_get_or_default(ctx,select_first_byte_excluding(ctx,255))[9];if(board_reaction_try_begin(id,29,board_current_player_is_cpu()))next=11;p->state=next;}break;
case 11:if(board_dialogue_tick()){board_dialogue_teardown();p->state=12;}break;
case 12:board_set_focus_player(board_get_turn_info()[2]);board_round_event_reset_work(p);return 1;
default:break;
}return 0;
}