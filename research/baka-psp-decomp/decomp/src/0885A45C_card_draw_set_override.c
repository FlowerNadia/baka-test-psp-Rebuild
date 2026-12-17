/* identical to board_tile_info_set_filter (matched), with its names changed by decompdecomp */
void card_draw_set_override(u8 *a,u8 b){a[6]=b;}
void board_tile_info_set_index(u8 *a,u8 b){a[2]=b;}
s32 board_tile_column(s32); s32 board_tile_row(s32); s32 libc_abs_s32(s32);
s32 board_tile_manhattan_distance(u8 a,u8 b){s32 x,y,z,w,r; x=board_tile_column(a); y=board_tile_row(a); z=board_tile_column(b); w=board_tile_row(b); r=libc_abs_s32(x-z); return r+libc_abs_s32(y-w);}
void *board_tile_at(s32);
void board_adjust_tile_price(u8 a,s32 b){u16 *p=board_tile_at(a); s32 n=p[1]+b; u16 r; if(b>0){r=0xFDE8;if(n<=0xFDE8)r=n;}else{r=0;if(n>0)r=n;}p[1]=r;}