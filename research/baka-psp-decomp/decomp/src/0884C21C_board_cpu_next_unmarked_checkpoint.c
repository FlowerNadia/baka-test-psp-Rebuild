extern u8 D_000202A0[];
extern s32 board_player_table;
extern void board_player_reset(void*);
extern void *items_get_or_default(void*,u8);
extern s32 board_player_get_checkpoint(void*,u8);
void board_cpu_route_plan_reset(u8*p) { p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0; board_player_reset(p+(u32)D_000202A0); }
s32 board_cpu_route_factorial(void*p,u32 n) { if(n<2) return 1; return n*board_cpu_route_factorial(p,n-1); }
u8 board_cpu_find_landing_node(u8*p,u8 key) { s32 i=0; s32 count=p[0]; u8*q=p+44; for(;i<count;i++,q+=8) if(*q==key)return i;return 255; }
u8 board_cpu_next_unmarked_checkpoint(void*p,u8 id,u8 n) { s32 i=0; do { if(!board_player_get_checkpoint(items_get_or_default(&board_player_table,id),n)) return n; n++; i++; } while(i<4); return 255; }