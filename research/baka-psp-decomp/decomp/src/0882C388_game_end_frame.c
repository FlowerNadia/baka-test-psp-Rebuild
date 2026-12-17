typedef struct{void(*cb[16])(void);}Table;
typedef struct{u8 pad[28];s32 frame,index;}State;
extern Table fade_api;extern State display_state;extern u8 gu_command_buffers[2][65536];extern void(*display_end_frame_hooks)(void);
extern void install_check_active_binding(s32);extern s32 gu_finish_list(void);extern void sceKernelDcacheWritebackRange(void*,s32);
extern void gu_send_list(s32,void*,s32,s32,s32);extern void gu_sync(s32,s32);extern void render_swap_vertex_bank(void);extern void screenshot_update_callback(void);
void game_end_frame(void){fade_api.cb[15]();install_check_active_binding(0);{s32 size=gu_finish_list();sceKernelDcacheWritebackRange(gu_command_buffers[display_state.index],size);}if(display_state.index>=0)gu_send_list(0,gu_command_buffers[display_state.index],0,0,0);gu_sync(0,0);render_swap_vertex_bank();screenshot_update_callback();if(display_end_frame_hooks)display_end_frame_hooks();display_state.frame++;}