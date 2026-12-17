typedef struct {u8 state,pad[2],flag;u8 rest[4];} State;extern State board_event_overlay_state;
typedef struct {u8 pad[20];s32 (*get)(s32);} Input;extern Input pad_api;
extern s32 (*board_event_overlay_tick_table[])(void);
s32 board_event_overlay_tick(void){s32 i;
if(board_event_overlay_state.state<13){board_event_overlay_state.flag=0;if(pad_api.get(0)&0x200){i=0;goto repeat;}return board_event_overlay_tick_table[board_event_overlay_state.state]();}return 1;
repeat:do {if(board_event_overlay_tick_table[board_event_overlay_state.state]()!=0)return 1;i++;}while(i<2);return 0;}