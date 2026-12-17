typedef struct {u8 pad[9];u8 a,b;u8 padB[5];u8 members[4];} Entry;
extern Entry *board_tile_at(s32);
extern s32 board_neighbor_slot_for_direction(u8,s32);
s32 board_is_forward_neighbor(s32 a,s32 b){u8 x=a,y=b;if(x>=64)return 0;if(x==y)return 0;return 1;}
s32 board_neighbor_in_direction(s32 a,s32 b){u8 x=a; s32 i=board_neighbor_slot_for_direction(x,(u8)b);s32 p=(s32)board_tile_at(x);if(i<4)return *(u8*)(p+i+16);return x;}
typedef struct {u16 x,y;} Pair;
Pair board_tile_grid_pair(s32 a){u8 x=a;Pair p;p.x=board_tile_at(x)->a&255;p.y=board_tile_at(x)->b&255;return p;}
s32 board_collect_neighbors(s32 a,s32 b,u8*out){u8 x=a,y=b,n=0;s32 i=0;do{u8 v=board_tile_at(x)->members[i];if(v!=255){if(v!=y){out[n++]=v;}}i++;}while(i<4);return n;}
