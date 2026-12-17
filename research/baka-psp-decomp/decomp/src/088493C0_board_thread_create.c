extern s32 board_thread_slot_index(s32);
extern s32 board_thread_manager[];extern s32 D_0893CBA0[],D_0893CBB0[];extern char D_0893CBC0[][256];extern char D_800201A4[];
extern s32 sceKernelCreateThread(const char*,s32,s32,s32,s32,s32),sceKernelStartThread(s32,s32,s32),sceKernelGetThreadExitStatus(s32);
s32 board_thread_create(u8 id,s32 entry){s32 i=board_thread_slot_index(id);s32 off=i*4;s32 *p=(s32*)((char*)board_thread_manager+off);s32 h;if(p[1]<=0){h=sceKernelCreateThread(D_0893CBC0[i],entry,*(s32*)(off+(u32)D_0893CBA0),*(s32*)(off+(u32)D_0893CBB0),0,0);if(h>=0){p[1]=h;return 1;}}return 0;}
s32 board_thread_start(u8 id,s32 data,s32 size){if(sceKernelStartThread(board_thread_manager[board_thread_slot_index(id)+1],size,data)==0)return 1;return 0;}
s32 board_thread_is_finished(u8 id){if(sceKernelGetThreadExitStatus(board_thread_manager[board_thread_slot_index(id)+1])!=(s32)D_800201A4)return 1;return 0;}