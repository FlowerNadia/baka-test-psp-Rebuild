void *board_tile_at(s32);
void board_adjust_tile_price(u8 a,s32 b){u16 *p; s32 n; u16 r; p=board_tile_at(a); n=p[1]+b; if(b>0) r=n>65000?65000:n; else r=n>0?n:0; p[1]=r;}