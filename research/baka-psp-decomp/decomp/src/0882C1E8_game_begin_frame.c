typedef struct {s32 a,b,c;char pad[20];s32 index;} State;
extern State display_state;
extern s32 display_swap_thread_id,display_power_tick_enabled;
extern char D_0893B770[],gu_command_buffers[];
extern void (*pad_api[])(void);
extern s32 sceKernelCheckCallback(void);
extern void sceKernelStartThread(s32,s32,void*),sceKernelWaitThreadEnd(s32,void*),sceKernelPowerTick(s32);
extern void libc_printf(char*,s32),adx_exec_server_group_5(void),cri_fs_service(void);
extern void gu_start_list(s32,void*,s32),sceGuDrawBuffer(s32,s32,s32);
extern void gu_set_viewport(s32,s32,s32,s32),gu_set_depth_range(s32,s32),gu_scissor(s32,s32,s32,s32),gu_set_blend_func(s32,s32,s32,s32,s32);
extern void gu_enable_state(s32),gu_set_clear_color(s32),gu_set_clear_stencil(s32),gu_set_clear_depth(s32),gu_clear(s32),gu_set_all_material_colors(s32),gu_set_front_face(s32),gu_set_shade_model(s32),gu_set_depth_func(s32);
void game_begin_frame(void){
State *p=&display_state;s32 r;
sceKernelStartThread(display_swap_thread_id,48,&p);
sceKernelWaitThreadEnd(display_swap_thread_id,0);
r=sceKernelCheckCallback();if(r)libc_printf(D_0893B770,r);
if(display_power_tick_enabled)sceKernelPowerTick(0);
pad_api[11]();
p->index=p->index==0;
gu_start_list(4,gu_command_buffers+p->index*65536,65536);
sceGuDrawBuffer(3,p->c,512);
gu_set_viewport(2048,2048,480,272);gu_set_depth_range(10000,50000);
gu_enable_state(1);gu_set_depth_func(7);gu_enable_state(9);gu_enable_state(2);gu_enable_state(4);
gu_set_shade_model(1);gu_set_all_material_colors(-1);gu_scissor(0,0,480,272);gu_set_front_face(1);
gu_set_blend_func(0,2,3,0,0);gu_set_clear_color(0);gu_set_clear_depth(0);gu_set_clear_stencil(0);gu_clear(23);cri_fs_service();adx_exec_server_group_5();
}