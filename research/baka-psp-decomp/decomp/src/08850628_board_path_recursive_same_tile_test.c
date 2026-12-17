extern s32 board_collect_neighbors(u8,u8,void*);
s32 board_path_recursive_same_tile_test(s32 a,u8 from,u8 to,u8 depth){u8 out[4];s32 n,i;
if(!depth){if(from==to)return 1;}else{n=board_collect_neighbors(from,255,out);i=0;for(;i<n;i++){if(board_path_recursive_same_tile_test(a,from,to,depth-1))return 1;}}
return 0;}