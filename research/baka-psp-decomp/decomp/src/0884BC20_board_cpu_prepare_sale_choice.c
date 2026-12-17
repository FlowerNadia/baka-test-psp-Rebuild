void board_cpu_landing_tree_reset(u8*a){s32 i=0;u8*p=a;do{*(s32*)(p+0x30)=0;p[0x2c]=255;p[0x2d]=255;i++;p+=8;}while(i<64);a[0]=0;a[1]=0;}
extern u8 board_cpu_state[],board_cpu_route_request[];
extern void board_player_reset(void*),board_cpu_prediction_reset(void*),board_tile_price(s32),libc_abs_s32(s32);
extern s32 board_cpu_pick_sale_tile(s32);
void board_cpu_init_prediction_buffers(void){board_player_reset(board_cpu_state+16);board_cpu_prediction_reset(board_cpu_state+12);board_player_reset(board_cpu_route_request+4);}
void board_cpu_prepare_sale_choice(u8 a,s32 b){s32 r;board_cpu_state[3]=255;r=board_cpu_pick_sale_tile(a);if(r!=255){board_tile_price(r&255);libc_abs_s32(b);board_cpu_state[3]=r;}}
s32 board_cpu_best_landing_leaf(u8*a){s32 count=a[0],i=0,best=(s32)0xfa0a1f01,r=255;u8*p;for(p=a+44;i<count;i++,p+=8){if(p[2]){s32 n=*(s32*)(p+4);if(best<n){r=i&255;best=n;}}}if(r==255)r=0;return r;}