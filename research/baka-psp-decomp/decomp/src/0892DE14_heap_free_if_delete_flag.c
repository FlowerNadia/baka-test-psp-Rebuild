/* identical to board_free_if_delete_flag_set (matched), with its names changed by decompdecomp */
extern void game_heap_free_dispatch(void *);
extern s32 board_thread_wait_delete(u8);
extern void *memset(void *, s32, u32);
extern s32 board_thread_manager[];
void heap_free_if_delete_flag(void *p,s32 flags){if(p && (flags&1))game_heap_free_dispatch(p);}
s32 board_thread_manager_join_all(void){s32 i=0; s32 *p=board_thread_manager; do {if(p[1]>0 && !board_thread_wait_delete(i&255))return 0; ++i; ++p;}while(i<1);return 1;}
void *board_thread_manager_init(u8 *p){p[0]=0;p[1]=0;p[2]=0;memset(p+4,0,16);memset(p+20,0,16);memset(p+36,0,16);return p;}
s32 board_test_impossible_range(s32 a){if(a<=16 && a>=111)return 1;return 0;}