typedef struct{u8 pad[0x24];u8 active;u8 pad25[9];u16 index;u8 pad30[0x123];s8 enabled;} Sub39;
typedef struct{u8 pad[0x154];Sub39 state;} Root39;
extern Root39 extras_menu_state;extern u16 track_slot_values[];
extern void extras_begin_scroll(s32,s32,s32,void*);extern void extras_step_selection(void*,s32,s32);
extern void extras_track_update_selection(s32,s32),render_track_title_rows(void),sound_play_rotating_effect(s32);
s32 extras_track_previous(void){Sub39*p=&extras_menu_state.state;extras_begin_scroll(-1,1,12,&extras_menu_state);extras_step_selection((u8*)p+0x27,10,-1);p->active=1;extras_track_update_selection(0,0);render_track_title_rows();p->enabled=1;if(track_slot_values[p->index]<10){sound_play_rotating_effect(0);return -1;}return 0;}