typedef struct{u8 pad[0x24];s8 dirty;u8 pad2;u8 x,y;u8 pad3[6];u16 value;u8 pad4[0x122];s8 changed,pad5;} Record;
extern Record extras_menu_state[];extern u16 track_slot_values[];
extern void extras_begin_scroll(s32,s32,s32,void*),extras_track_update_selection(s32,s32),render_track_title_rows(void),sound_play_rotating_effect(s32);
extern s32 extras_step_selection(u8*,s32,s8);
s32 extras_track_next(void){Record*p=&extras_menu_state[1];s8 dirty=1;static const s32 changed=1;extras_begin_scroll(1,1,12,extras_menu_state);extras_step_selection(&p->y,10,1);p->dirty=dirty;extras_track_update_selection(0,0);render_track_title_rows();p->changed=changed;if(track_slot_values[p->value]<10){sound_play_rotating_effect(0);return -1;}return 0;}
