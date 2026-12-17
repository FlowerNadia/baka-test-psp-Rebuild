typedef struct {u8 pad[0x58];u8 input[0x84];u8 active,state;u8 fade[0x1e];} MenuState;
typedef struct {s32 pad[4];s32 (*query)(s32);} Query;
typedef struct {s32 pad[18];s32 (*in)(void*,s32,s32);s32 (*out)(void*,s32,s32);} FadeOps;
extern MenuState options_scene_state;extern Query pad_api;extern FadeOps D_0893C00C;
extern void voice_play_group_for_character(s32,s32),input_map_clear(void*),input_map_bind(void*,s32,s32,void*);
extern s32 audio_channel_is_idle(s32),input_map_poll(void*,s32);
extern void options_voice_cancel(void),options_voice_cursor_down(void),options_voice_toggle_input(void);extern void options_voice_cursor_up(void);
s32 options_open_sublist(void){
MenuState*p=&options_scene_state;s32 state;
if(!p->active)return 1;
state=p->state;
switch(state){
case 0:{void*input;voice_play_group_for_character(92,255);input=p->input;input_map_clear(input);
input_map_bind(input,0x4000,0,options_voice_cancel);
input_map_bind(input,0x10,1,options_voice_cursor_up);
input_map_bind(input,0x40,1,options_voice_cursor_down);
input_map_bind(input,0x80,0,options_voice_toggle_input);
input_map_bind(input,0x20,0,options_voice_toggle_input);
p->state++;break;}
case 1:if(audio_channel_is_idle(2)||(pad_api.query(0)&0x2000)){voice_play_group_for_character(255,255);p->state++;}break;
case 2:if(D_0893C00C.in(p->fade,16,255))p->state++;break;
case 3:if(input_map_poll(p->input,0)==-2)p->state++;break;
case 4:if(D_0893C00C.out(p->fade,16,0)){voice_play_group_for_character(93,255);p->state++;}break;
case 5:if(audio_channel_is_idle(2)){voice_play_group_for_character(255,255);p->state++;}break;
case 6:p->state=state+1;break;
default:p->state=0;p->active=0;break;
}
return 0;}