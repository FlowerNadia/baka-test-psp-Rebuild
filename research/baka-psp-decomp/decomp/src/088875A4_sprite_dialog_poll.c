typedef struct {u8 pad[0x5c];u8 state;u8 p[2];u8 mode;u8 p60;u8 result;u8 p62[2];s16 timer;} S875;
extern S875 sprite_dialog_state;
s32 sprite_dialog_fade_in(void); s32 sprite_dialog_fade_out(void); u8 sprite_dialog_dispatch_input(void);
u8 sprite_dialog_poll(void){
s32 state=sprite_dialog_state.state;
switch(state){
case 0: if(sprite_dialog_fade_in())sprite_dialog_state.state++; break;
case 1:
if(sprite_dialog_state.mode==3){
if(--sprite_dialog_state.timer<=0){sprite_dialog_state.timer=0;sprite_dialog_state.result=1;sprite_dialog_state.state++;}
}else{
sprite_dialog_state.result=sprite_dialog_dispatch_input();
if(sprite_dialog_state.result){if(sprite_dialog_state.mode==0&&sprite_dialog_state.result==1)return 1;sprite_dialog_state.state++;}
}break;
case 2:if(sprite_dialog_fade_out()){sprite_dialog_state.state=0;return sprite_dialog_state.result;}break;
}return 0;
}