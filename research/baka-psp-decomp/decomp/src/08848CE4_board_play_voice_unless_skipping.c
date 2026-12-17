u8 board_mutex_slot_index(u8 n){if((s8)n<0)return n;return 0;}
extern s32 board_thread_slot_index(u8),sceKernelGetThreadExitStatus(s32),sceKernelWaitThreadEnd(s32,void*),sceKernelDeleteThread(s32);
extern s32 board_thread_manager[];
s32 board_thread_wait_delete(u8 n){s32 *p=board_thread_manager+board_thread_slot_index(n);if((sceKernelGetThreadExitStatus(p[1])!=(s32)0x800201a4||sceKernelWaitThreadEnd(p[1],0)>=0)&&sceKernelDeleteThread(p[1])>=0){p[1]=0;return 1;}return 0;}
typedef struct {void*p[5];s32(*check)(s32);} BC;
extern BC pad_api;
extern void voice_play_group_for_character(u8,u8);
void board_play_voice_unless_skipping(u8 a,u8 b){if(!(pad_api.check(0)&512))voice_play_group_for_character(a,b);}
typedef struct {void*p[5];void(*set)(s32);s32(*get)(s32);void*q[13];s32(*other)(void);} Services7;
extern Services7 D_0893C00C;
extern u8*board_get_turn_info(void);
void board_play_turn_start_voice(s32 unused,u8 n){u8 v;D_0893C00C.set(D_0893C00C.other());v=D_0893C00C.get(5);if(board_get_turn_info()[3]==0)board_play_voice_unless_skipping(0,n);else board_play_voice_unless_skipping(v,n);}