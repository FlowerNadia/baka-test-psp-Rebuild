extern u8 dialogue_script_state[];
#define B(o) dialogue_script_state[o]
#define H(o) (*(s16*)(dialogue_script_state+(o)))
extern void backlog_reset_arrow_flash(void);
extern void backlog_noop_cmd(void);
extern s32 dialogue_render_indexed_page(s32,s32,s32,s32);
extern s32 dialogue_timer_countdown(s32,s32);
extern void dialogue_save_or_restore_tile_runs(s32);
extern s32 (*D_0893C00C[])(void*,s32,s32);
void backlog_sync_window_alpha(u8 a){if(!a){H(0x226)=H(0x2b0);H(0x224)=H(0x2b0);return;}H(0x226)=H(0x2b2);H(0x224)=H(0x2b2);}
void backlog_reset(void){H(0x2b2)=0;B(0x909)=0;B(0x906)=1;B(0x908)=0;B(0x904)=255;backlog_reset_arrow_flash();}
s32 backlog_load_initial_rows(void){if(B(0x90f)==0||dialogue_render_indexed_page((B(0x90e)+1)&255,(B(0x904)-B(0x90e))&255,0,1)!=0){H(0x914+B(0x90e)*8)=0;backlog_sync_window_alpha(0);B(0x90e)++;if(B(0x90e)>=B(0x90f)){B(0x905)=B(0x904);B(0x908)=1;backlog_noop_cmd();B(0x906)=2;}}return 0;}
s32 backlog_hide_window_step(void){s32 n=0;if(dialogue_timer_countdown(16,152))n=1;if(D_0893C00C[19](dialogue_script_state+0x2b0,32,0))n++;backlog_sync_window_alpha(0);if(n>=2){B(0x906)=1;dialogue_save_or_restore_tile_runs(0);}return 0;}