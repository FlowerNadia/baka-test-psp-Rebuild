extern s32 board_tile_count(void),board_tile_id(s32),board_tile_price(s32);
f32 board_tile_price_rank(s32 unused,u8 id){f32 one=1.0f;u32 total=0,better=0;s32 i=0;
for(;i<board_tile_count();i++){u8 index=i;if(board_tile_id(index)>=10){s32 v;total++;v=board_tile_price(id);if(v<board_tile_price(index))better++;}}
f32 result;switch(better){case 0:return one;default:result=one-(f32)better/(f32)total;break;}return result;
}