typedef struct {s32 handle;u8 pad[40];s32 x;u8 tail[20];} Slot68;
typedef struct {u8 pad[32];s32 flag;u8 tail[8];} Conf44;
typedef struct {Slot68 slot[12];u16 *config;u8 pad[268];u8 mode,mode2;u8 p[6];s32 a,b;} AudioState;
extern volatile AudioState audio_manager;
extern Conf44 audio_channel_configs[];
extern char D_0893B688[];
extern void audio_error_callback_noop(void);
extern void adx_configure_psp_output(void*);
extern void adxt_init(void),acs_init(void),ADXT_Finish(void),adx_finish_service_threads(void),acs_finish(void);
extern void adx_set_svm_error_callback(void(*)(void),s32),adxt_set_global_key_string(void*),memset(void*,s32,s32);
extern void acs_api_sound_detach_ahx(s32),acs_destroy_sound(s32),adx_load_psp_preopen_list(s32),audio_setup_channel(u8,s32),audio_register_stream_banks(void),adxt_set_output_pan(s32,s32,s32);
extern s32 acs_api_sound_get_adxt(s32,s32);
void audio_init_playback(void){s32 cfg[6];cfg[0]=0;cfg[1]=18;cfg[2]=1;cfg[3]=19;cfg[4]=0;cfg[5]=0;adx_configure_psp_output(cfg);adxt_init();acs_init();adx_set_svm_error_callback(audio_error_callback_noop,0);adxt_set_global_key_string(D_0893B688);memset(&audio_manager,0,0x450);}
void audio_shutdown_playback(void){s32 i=0;volatile Slot68*p=audio_manager.slot;Conf44*q=audio_channel_configs;do{if(p->handle){if(q->flag)acs_api_sound_detach_ahx(p->handle);acs_destroy_sound(p->handle);p->handle=0;p->x=0;}i++;p++;q++;}while(i<12);*(s32*)((u8*)&audio_manager+0xB8)=0;acs_finish();ADXT_Finish();adx_finish_service_threads();adx_load_psp_preopen_list(0);}
void audio_init_channels(u16*p){s32 i;audio_manager.config=p;for(i=0;i<12;i++)audio_setup_channel(i&255,0);audio_manager.mode=4;audio_manager.mode2=8;audio_manager.a=audio_manager.config[0];audio_manager.b=audio_manager.config[1];audio_register_stream_banks();}
void voice_set_pan_preset(s32 a,s32 b){s32 v; s32 j=b&255;if((a&255)==2&&j<4){s32 t=acs_api_sound_get_adxt(audio_manager.slot[2].handle,0);switch(j){case 0:v=-128;break;case 1:v=0;break;case 2:v=-10;break;case 3:v=10;break;default:v=-128;break;}adxt_set_output_pan(t,0,v);}}