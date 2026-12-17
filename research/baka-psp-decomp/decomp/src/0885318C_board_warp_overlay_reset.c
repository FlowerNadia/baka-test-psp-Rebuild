extern u8 board_warp_overlay_state[];extern void*memset(void*,s32,u32);
void board_warp_overlay_reset(u8 a){s32 n;memset(board_warp_overlay_state,0,12);n=0;if(a<2)n=a;board_warp_overlay_state[4]=n;}
typedef struct {u8 a[11],pad;s32 b,c;u8 rest[0x2A0];u8 buf[8];} State;
void board_round_event_reset_work(State*p){p->a[0]=0;p->a[1]=0;p->a[2]=0;p->a[3]=0;p->a[4]=0;p->a[5]=0;p->a[6]=0;p->a[7]=0;p->a[8]=0;p->a[9]=0;p->a[10]=0;p->b=0;p->c=0;memset(p->buf,0,8);}