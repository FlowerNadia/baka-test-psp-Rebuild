extern u8 board_event_overlay_state[],board_warp_overlay_state[];extern void(*board_event_overlay_draw_table[])(void);extern void*memset(void*,s32,u32);
void board_event_overlay_draw(void){if(board_event_overlay_state[1]){s32 n=board_event_overlay_state[0];if(n<13)board_event_overlay_draw_table[n]();}}
void board_warp_overlay_reset(u8 a){s32 n=0;memset(board_warp_overlay_state,0,12);if(a<2)n=a;board_warp_overlay_state[4]=n;}
void board_round_event_reset_work(u8*p){p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;p[10]=0;*(s32*)(p+12)=0;*(s32*)(p+16)=0;memset(p+0x2B4,0,8);}
void board_round_event_init(u8*p){board_round_event_reset_work(p);p[0x2BC]=0;p[0x2BD]=0;p[0x2BE]=100;p[0x2BF]=255;p[0x2B3]=255;p[0x2B0]=255;p[0x2B1]=255;p[0x2B2]=255;memset(p+0x2B4,0,8);}