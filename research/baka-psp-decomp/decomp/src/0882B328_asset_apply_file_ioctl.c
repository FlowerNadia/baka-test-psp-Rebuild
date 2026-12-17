extern s32 asset_power_callback_id;extern struct{u8 pad[0x64];s32 cb;}asset_io_manager;extern void scePowerUnregisterCallback(s32);
void asset_unregister_power_callback(void){if(asset_power_callback_id!=-1){scePowerUnregisterCallback(asset_io_manager.cb);asset_power_callback_id=-1;}}
extern void*asset_get_ioctl_input(s32);extern s32 sceIoIoctl(s32,u32,void*,s32,void*,s32);extern u8 D_04100001[];
s32 asset_apply_file_ioctl(s32 a,s32 b){void*p=asset_get_ioctl_input(b);s32 status=sceIoIoctl(a,(u32)D_04100001,p,16,0,0);s32 r=0;if(status)r=-1;return r;}
typedef struct{ s32 a,b,swap,sema,e,idx,count;u8 pad[16];s32 flag;}Disp;
extern s32 gu_swap_display_buffers(void),sceDisplayGetVcount(void);extern void sceDisplayWaitVblankStartCB(void),sceKernelWaitSema(s32,s32,void*),sceKernelSignalSema(s32,s32),sceKernelExitThread(s32);
s32 display_swap_thread(s32 arg,Disp**pp){Disp*p=*pp;s32 n;sceKernelWaitSema(p->sema,1,0);sceDisplayWaitVblankStartCB();p->swap=gu_swap_display_buffers();n=sceDisplayGetVcount();if(p->flag&&n-p->count<3)sceDisplayWaitVblankStartCB();p->count=n;p->idx^=1;sceKernelSignalSema(p->sema,1);sceKernelExitThread(0);return 0;}
extern struct{u16 a,b;} asset_group7_sector_table[];extern struct{u8 pad[16];s32 v;} group7_anim_state;extern s32 asset_read_and_check_step(s32,s32,u16,s32);
s32 asset_load_group7_step(u16 a){if(a>=6)return 1;return asset_read_and_check_step(7,group7_anim_state.v,asset_group7_sector_table[a].b,a);}