typedef struct GameMenu {s8 pad0[0x2b2];s16 selection;s8 pad1[0x4b0-0x2b4];u16 id;s8 pad2[0x905-0x4b2];s8 index;s8 status;s8 pad3[4];u8 current;s8 pad4[8];s16 result;} GameMenu;
extern GameMenu dialogue_script_state;extern s32 (*D_0893C00C[])(void*,s32,s32);
extern void slots_set_backlog_id_3ca(u16);extern void dialogue_save_or_restore_tile_runs(s32);extern void backlog_sync_window_alpha(s32);extern void backlog_restore_label_byte(void);
void backlog_apply_selected_voice_id(void){s32 i=dialogue_script_state.index&255;slots_set_backlog_id_3ca(((GameMenu*)((s8*)&dialogue_script_state+i*28))->id);}
s32 backlog_selected_slot(void){s32 n=dialogue_script_state.current;s32 i=0;if(dialogue_script_state.index==0){n=(n-1)&255;if(n>=4)return 3;}else{do{n=(n-1)&255;if(n>=4)n=3;i++;}while(i<2);}return n;}
s32 backlog_fade_out_step(void){GameMenu *p=&dialogue_script_state;s32 i;s16 n;if(D_0893C00C[19](&p->selection,32,0)){dialogue_save_or_restore_tile_runs(1);backlog_restore_label_byte();p->status=5;}n=p->selection;for(i=0;i<4;i++,p=(GameMenu*)((s8*)p+8))p->result=n;backlog_sync_window_alpha(1);return 0;}
s32 backlog_fade_in_step(void){GameMenu *p=&dialogue_script_state;s32 i;s16 n;if(D_0893C00C[18](&p->selection,32,255)){i=3;p->status=i;}n=p->selection;for(i=0;i<4;i++,p=(GameMenu*)((s8*)p+8))p->result=n;backlog_sync_window_alpha(1);return 0;}
