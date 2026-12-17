typedef struct {u32 pad; s32 handle;u8 gap[0x83c-8];u8 state;u8 gap2[0x864-0x83d];u8 mode;} UIState;
extern UIState savedata_work;
extern void save_reset_image(void);
extern s32 savedata_load_backdrop_tick(void),asset_load_group6_step(s32,s32);
s32 savedata_prepare_buffers_tick(u8 a){u8 next;switch(savedata_work.state){case 0:if(savedata_work.mode==1||asset_load_group6_step(7,savedata_work.handle)){save_reset_image();next=99;if(a)next=savedata_work.state+1;savedata_work.state=next;}break;case 1:if(savedata_load_backdrop_tick())savedata_work.state++;break;default:savedata_work.state=0;return 1;}return 0;}
