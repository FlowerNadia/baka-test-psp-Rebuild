extern s32 (*pad_api[])(s32);
extern u8 card_draw_tick(s32,u8);
u8 card_draw_tick_with_fast_forward(s32 a,u8 b){s32 i;u8 r;if(pad_api[5](0)&0x200){for(i=0;i<2;i++){r=card_draw_tick(a,b);if(r!=255)return r;}return 255;}return card_draw_tick(a,b);}