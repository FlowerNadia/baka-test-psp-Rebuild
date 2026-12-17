extern volatile s32 cri_power_callback_id,cri_ms_callback_id;
extern char D_089533BC[],D_089533D8[],D_089533F0[],D_089533F8[],D_0895342C[],D_08953460[];
void cri_power_callback(void);void cri_ms_callback(void);
s32 sceKernelCreateCallback(char*,void(*)(void),void*);
s32 sceIoDevctl(char*,s32,void*,s32,void*,s32);
void cri_report_error(s32,char*,...);
void cri_register_device_callbacks(void){s32 id;
if(cri_power_callback_id<=0){cri_power_callback_id=sceKernelCreateCallback(D_089533BC,cri_power_callback,0);if(cri_power_callback_id<=0)cri_report_error(0,D_08953460);}
if(cri_ms_callback_id<=0){cri_ms_callback_id=sceKernelCreateCallback(D_089533D8,cri_ms_callback,0);if(cri_ms_callback_id<=0)cri_report_error(0,D_0895342C);}
if(cri_ms_callback_id>0){id=cri_ms_callback_id;if(sceIoDevctl(D_089533F0,0x2415821,&id,4,0,0))cri_report_error(0,D_089533F8);}
}