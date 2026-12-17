typedef struct{s8 a,b,c,d;} Four;typedef struct{u8 pad[10];u8 flag;u8 p2[0x2bc-11];Four status;} Ui;
extern void text_block_draw_all(void*,s32,s32,s32);extern u16 board_select_music_id(void);extern void audio_channel0_transition_step(s32,s32,s32,s32);
void board_round_event_draw_dialog(Ui*a){if(a->flag)text_block_draw_all((u8*)a+0x14,240,162,-1);}
void board_round_event_set_enabled(Ui*a,u8 b){a->status.a=b;if(b==1)a->status.c=100;audio_channel0_transition_step(board_select_music_id()&65535,2,8,255);}
void board_round_event_export_status(Ui*a,Four*b){*b=a->status;}
void board_round_event_import_status(Ui*a,Four*b){a->status=*b;}