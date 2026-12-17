extern void character_frame_states_reset_all(void),sound_play_rotating_effect(s32),save_menu_page_refresh_noop(s32),save_menu_reset_motion(void*,void*,s32);
typedef struct{u8 pad[0x842];s16 previous;u16 x,y;s8 a,b,c,d;u8 pad2[0x25];s8 selected,page;u8 rest[5];} Menu;
extern Menu savedata_work;
#define B(o) (*(s8*)((char*)&savedata_work+(o)))
#define H(o) (*(s16*)((char*)&savedata_work+(o)))
s32 save_menu_move_up(void){s8 old=B(0x871);H(0x842)=(s8)old;B(0x871)=old+(old<5?5:-5);character_frame_states_reset_all();sound_play_rotating_effect(2);return 0;}
s32 save_menu_move_left(void){s8 n=B(0x871)-1;H(0x842)=(s8)B(0x871);B(0x871)=n;if(n<0)B(0x871)=9;character_frame_states_reset_all();sound_play_rotating_effect(2);return 0;}
s32 save_menu_move_right(void){s8 n=B(0x871)+1;H(0x842)=(s8)B(0x871);B(0x871)=n;if(n>=10)B(0x871)=0;character_frame_states_reset_all();sound_play_rotating_effect(2);return 0;}
s32 save_menu_previous_page(void){s32 v=B(0x872)-10;s32 next;if(v<0)next=(s8)(B(0x872)+90);else next=(s8)v;B(0x872)=next;B(0x848)=1;B(0x84A)=1;B(0x84B)=0;B(0x849)=0;save_menu_reset_motion(&H(0x844),&H(0x846),-1);save_menu_page_refresh_noop(255);sound_play_rotating_effect(2);return 0;}