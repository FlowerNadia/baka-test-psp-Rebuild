extern s32 sceKernelStdin(void),sceKernelStdout(void),sceKernelStderr(void);extern s32 sceIoRead(s32,void*,s32);
static inline s32 cv(s32 fd){s32 r;switch(fd){case 0:r=sceKernelStdin();break;case 1:r=sceKernelStdout();break;case 2:r=sceKernelStderr();break;default:r=fd;break;}return r;}
s32 psp_read_mapped_fd(s32 fd,void*buf,s32 n){s32 x=cv(fd);s32 r=-9;if(x>=0)r=sceIoRead(x,buf,n);return r;}
typedef struct {void* slots[18];s32(*read)(void*,s32,s32);s32(*write)(void*,s32,s32);} Services;
extern Services D_0893C00C;
typedef struct {u8 pad[0x37];u8 count;u8 pad38[0x614];u8 state,blink,timer,flag;u8 pad650[6];s16 result;u8 pad658[2];s16 val65A;u8 pad65C[0x18];s16 values[8];} UIState;
extern UIState setup_scene_state;
void setup_fade_order_banner_out(void){if(D_0893C00C.write((char*)&setup_scene_state+0x654,8,0))setup_scene_state.state=4;}
void setup_fade_order_overlays_in(void){s32 i;D_0893C00C.read(setup_scene_state.values,8,255);for(i=1;i<setup_scene_state.count;i++)setup_scene_state.values[i]=setup_scene_state.values[0];setup_scene_state.result=setup_scene_state.values[0];if(setup_scene_state.values[0]>=255){setup_scene_state.result=255;setup_scene_state.blink=1;setup_scene_state.val65A=0;setup_scene_state.state=5;}}
void setup_blink_order_prompt(void){s8 b;setup_scene_state.timer++;b=0;if((setup_scene_state.timer/8)&1)b=1;setup_scene_state.blink=b;if(setup_scene_state.timer>=32){setup_scene_state.result=0;setup_scene_state.blink=1;setup_scene_state.timer=0;setup_scene_state.flag=1;setup_scene_state.state=3;}}