s32 board_tile_count(void); s32 board_collect_neighbors(u8,s32,u8*); s32 board_cpu_best_landing_leaf(void *); s32 board_cpu_find_landing_node(void *,u8);
u8 board_cpu_landing_first_direction(void *arg0) {
 u8 buf[4]; u8 *base; u8 *p; u8 next, key; s32 prev,n,i;
 prev=board_cpu_best_landing_leaf(arg0);
 base=(u8*)arg0+0x2C; p=base+prev*8;
 next=p[1]; key=((u8*)arg0)[9]; prev=p[0];
 while(next!=key) {
 prev=board_cpu_find_landing_node(arg0,next);
 if(board_tile_count()<prev) return 0;
 p=base+prev*8; prev=next; next=p[1];
 }
 n=board_collect_neighbors(key,255,buf);
 for(i=0;i<n;i++) if(buf[i]==prev) return i;
 return 0;
}