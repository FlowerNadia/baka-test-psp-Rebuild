typedef struct {s32 value,other,active;} Fade;extern Fade fade_state;
s32 fade_step_from_white(s32 a){fade_state.value-=a;if(fade_state.value<0){fade_state.value=0;fade_state.active=0;return 1;}return 0;}
s32 fade_step_to_white(s32 a){s32 n=fade_state.value+a,r;if(fade_state.value!=255){r=255;fade_state.value=n;if(n<=255)r=n;fade_state.value=r;return 0;}fade_state.active=0;return 1;}
extern void (*fade_vertex_builders[])(s32,s32);
void fade_build_vertices(s32 a,s32 i,s32 b){if(i<5)fade_vertex_builders[i](a,b);}
extern s32 display_state[12];extern void sceDisplayWaitVblankStartCB(void),cri_fs_service(void),adx_exec_server_group_5(void);extern s32 gu_swap_display_buffers(void);
void display_swap_and_service(void){sceDisplayWaitVblankStartCB();display_state[2]=gu_swap_display_buffers();cri_fs_service();adx_exec_server_group_5();display_state[7]++;}