typedef struct {u8 pad0[5];u8 count;u8 pad6[0x201da];u8 out[256][8];} Tree;
extern s32 board_find_tile_by_id(s32);
extern s32 board_cpu_route_factorial(Tree*,s32);
extern void *libc_copy_bytes(void*,const void*,s32);
void board_cpu_permute_checkpoints(Tree*p,u8 id,u8 depth,u8 level,u8 *input){
u8 list[4];s32 i;
libc_copy_bytes(list,input,4);
for(i=0;i<4;i++){if(list[i]==id){list[i]=255;break;}}
if(depth<2){s32 v=board_find_tile_by_id(id);p->out[p->count][level]=v;p->count++;}
else{
s32 remaining=depth-1;
u8 n=board_cpu_route_factorial(p,remaining);
for(i=0;i<n;i++){s32 v=board_find_tile_by_id(id);p->out[p->count+i][level]=v;}
for(i=0;i<4;i++){if(list[i]!=255)board_cpu_permute_checkpoints(p,list[i],remaining,level+1,list);}
}
}