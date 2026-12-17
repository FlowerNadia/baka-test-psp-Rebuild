extern u8*board_tile_group(s32);extern s32 board_tile_count(void);
typedef struct{u8 id,pad[6],flag;u8 tail[12];} Rec20;
typedef struct{u8 pad[9],count,tail[6];Rec20 items[64];} List;
extern List board_map_data;
u8*board_link_sprite_id(s32 a,s32 b){s32 aa=a&255,bb=b&255;u8*x;u8*y;x=board_tile_group(aa);y=board_tile_group(bb);if(x!=y){if(y==0||x==0)return (u8*)332;return y+332;}return x+332;}
Rec20*board_tile_at(s32 a){s32 i=a&255; s32 ok=i<board_tile_count();Rec20*p=board_map_data.items;if(ok){s32 displacement=i*sizeof(*p);Rec20*r=(Rec20*)(displacement+(s32)p);return r;}return p;}
void board_set_tile_owner(s32 a,s32 b){s32 i=a&255;u8 x=b;board_tile_at(i)->flag=x;}
s32 board_find_tile_by_id(s32 a){s32 key=a&255;u8*p=(u8*)&board_map_data;s32 i;a=board_map_data.count;for(i=0;i<a;i++,p+=20){if(p[16]==key)return i&255;}return 255;}