typedef struct {s32 state,unk4,flag8,flagC,flag10,error,flag18,unk1c;} ShotState;
typedef struct {u8 pad[0x18];void(*end)(void);void(*update)(void);} ShotOps;
typedef struct {u8 pad[0x10];s32(*input)(s32);} InputOps;
typedef struct {u8 pad[0x1c];s32 result;u8 rest[0x384];} ShotParams;
extern ShotState screenshot_state;
extern ShotOps scene_api;
extern InputOps pad_api;
extern ShotParams screenshot_params;
extern void sound_play_rotating_effect(s32),screenshot_init_params(s32),screenshot_reset(void),install_suspend_bindings(s32),install_resume_bindings(s32);
extern s32 sceUtilityScreenshotInitStart(void*),sceUtilityScreenshotGetStatus(void);
s32 screenshot_tick(void){
 s32 keys=pad_api.input(0),r;
 scene_api.update();
 switch(screenshot_state.state){
 case 0:screenshot_state.flag8=1;screenshot_state.flagC=1;screenshot_state.state=1;install_suspend_bindings(1);break;
 case 1:if(keys&0x2000){sound_play_rotating_effect(0);screenshot_state.flag8=0;screenshot_state.state=2;}else if(keys&0x4000){sound_play_rotating_effect(1);screenshot_state.state=8;}break;
 case 2:screenshot_init_params(0);r=sceUtilityScreenshotInitStart(&screenshot_params);screenshot_state.error=r;
 if(r==0){screenshot_state.state=3;screenshot_state.flag10=1;screenshot_state.flag18=1;}else screenshot_state.state=4;break;
 case 3:if(sceUtilityScreenshotGetStatus()==0){
 if(screenshot_params.result==0){screenshot_state.state=8;screenshot_state.flag10=0;}
 else if(screenshot_params.result==1){screenshot_state.state=1;screenshot_state.flag8=1;}
 else screenshot_state.state=4;
 }break;
 case 4:case 5:case 6:case 7:screenshot_state.state=8;break;
 case 8:if(screenshot_state.flag18!=1 || sceUtilityScreenshotGetStatus()==0){
 install_resume_bindings(1);screenshot_reset();scene_api.end();return 1;
 }break;
 default:install_resume_bindings(1);screenshot_reset();scene_api.end();return -1;
 }
 scene_api.update();return 0;
}