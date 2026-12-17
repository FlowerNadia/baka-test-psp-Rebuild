typedef struct {u8 pad[0x44];u8 data[0xfc];} AState;
extern AState board_scene_state;
typedef struct {s32 pad[5];s32 handles[9];} TState;
extern TState board_thread_manager;
extern char D_0893CFC0[];
extern s32 board_mutex_slot_index(u8),sceKernelCreateMutex(void*,s32,s32,s32);
extern void sceKernelUnlockMutex(s32,s32),sceKernelLockMutex(s32,s32,s32);
void*board_get_turn_info(void){return board_scene_state.data;}
s32 board_mutex_unlock(u8 a,s32 b){s32 n=board_mutex_slot_index(a);s32 h=((TState*)((u32)&board_thread_manager+(n*4)))->handles[0];if(h){sceKernelUnlockMutex(h,b);return 1;}return 0;}
s32 board_mutex_lock(u8 a,s32 b){s32 n=board_mutex_slot_index(a);s32 h=((TState*)((u32)&board_thread_manager+(n*4)))->handles[0];if(h){sceKernelLockMutex(h,b,0);return 1;}return 0;}
s32 board_mutex_create(u8 a){s32 n,h;TState *p;n=board_mutex_slot_index(a);p=(TState*)((u32)&board_thread_manager+n*4);if(p->handles[0]<=0){h=sceKernelCreateMutex(D_0893CFC0+(n<<8),0,0,0);if(h>=0){p->handles[0]=h;return 1;}}return 0;}
