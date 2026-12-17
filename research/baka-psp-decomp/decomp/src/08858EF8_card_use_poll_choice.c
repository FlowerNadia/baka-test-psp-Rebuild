s32 board_current_player_is_cpu(void);s32 card_use_confirm_allowed_stub(void*);void sound_play_rotating_effect(s32);extern s32 (*pad_api[])(s32);
s32 card_use_poll_choice(u8 *p){
s32 keys; s32 t;
if(board_current_player_is_cpu()){
t=p[16]+1;p[16]=t;
if((u8)t>=60){p[16]=0;return 1;}
}
keys=pad_api[4](0);
if(keys&0x2000){
if(p[12]==0){if(!card_use_confirm_allowed_stub(p)){sound_play_rotating_effect(3);goto done;}return 1;} if(p[12]==1)return 2;goto done;
}
if(keys&0x40){if(p[12]==0){p[12]=1;sound_play_rotating_effect(2);}goto done;}
if(keys&0x10){if(p[12]==1){p[12]=0;sound_play_rotating_effect(2);}goto done;}
if(keys&0x4000)return 2;goto done;
done:return 0;}