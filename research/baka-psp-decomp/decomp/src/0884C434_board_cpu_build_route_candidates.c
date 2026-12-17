extern char D_000202A0[];extern char D_00020001[];
typedef struct{s32 a,b,c,d,e;f32 f,g;s32 h,i,j;}Info40;
extern s32 board_route_checkpoint_count(u8,u8);extern s32 board_player_count_checkpoints(Info40*);extern s32 board_player_get_checkpoint(Info40*,u8);extern u8 board_find_tile_by_id(u8);
extern void board_cpu_permute_checkpoints(u8*,u8,u8,s32,u8*);extern void board_route_chain_begin(void*,u8,u8,Info40*,u8);extern void board_route_chain_append_goal(void*,u8);
void board_cpu_build_route_candidates(u8*p,u8 a,u8 b,Info40*info,u8 c){s32 n,i,j;u8 list[4];Info40*saved;u8*dest;u8*row;u8*entry;u32 offset;
p[0]=1;p[1]=a;p[2]=b;n=board_route_checkpoint_count(a,b);p[3]=n-board_player_count_checkpoints(info);saved=(Info40*)(p+(u32)D_000202A0);*saved=*info;p[4]=c;p[5]=0;p[6]=0;
{s32 first;for(first=0;first<4;first++){list[first]=first+1;if(board_player_get_checkpoint(saved,first)){list[first]=255;}else if(board_find_tile_by_id(first+1)==255){list[first]=255;}}}
for(i=0;i<4;i++){if(list[i]!=255){board_cpu_permute_checkpoints(p,i+1,p[3],0,list);}}
i=0;if(i<p[5]){dest=p+0x80;j=0;row=p;offset=0x20000;do{board_route_chain_begin(dest,p[1],p[2],saved,p[4]);entry=row;entry=entry+offset;for(j=0;j<p[3];j++){board_route_chain_append_goal(dest,entry[0x1e0]);entry++;}board_route_chain_append_goal(dest,board_find_tile_by_id(0));dest+=0x1564;row+=8;i++;}while(i<p[5]);}
if(p[5]==0){board_route_chain_begin(p+0x80,p[1],p[2],saved,p[4]);{u8*last;n=p[5]++;last=p+n*0x1564;board_route_chain_append_goal(last+0x80,board_find_tile_by_id(0));}}}