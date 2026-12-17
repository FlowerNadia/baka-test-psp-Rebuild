typedef struct DialogObj {u8 a,state;u16 pad; s16 x;u16 timer;}DialogObj;
typedef struct DialogInfo {s32 a,b;u8 mode;u8 pad[3];s32 d,e;f32 f,g;s32 h,i,j;}DialogInfo;
extern u8 board_player_table[];
extern struct {s32 (*fn[14])(s32);} pad_api;
u8 *board_get_turn_info(void);DialogInfo *items_get_or_default(void*,u8);
void sound_play_rotating_effect(s32);s32 audio_channel_is_idle(s32);
u8 text_block_poll_response(DialogObj *o){
DialogInfo info; s32 keys,limit,flags,mode; u8 ready;
u8 *state=board_get_turn_info();
info=*items_get_or_default(board_player_table,state[2]);
keys=pad_api.fn[4](0);
flags=pad_api.fn[5](0);ready=0;limit=60;if(flags&0x200)limit=30;
mode=o->state;switch(mode){
case 1:
o->timer++;
if(info.mode==1){
if(o->timer>=limit){o->timer=(u8)limit;ready=1;}
if(audio_channel_is_idle(2))ready++;
if(ready>=2){sound_play_rotating_effect(0);return 1;}
}else if(info.mode==0 && ((keys&0x2000)||o->timer>=limit)){
sound_play_rotating_effect(0);return 1;
}
break;
case 2:
if(info.mode==1 || (keys&0x2000)){sound_play_rotating_effect(0);return 1;}
if(keys&0x4000){sound_play_rotating_effect(1);return 2;}
break;
default:return 1;
}return 0;
}