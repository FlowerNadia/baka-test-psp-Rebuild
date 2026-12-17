typedef struct {u8 id,parent,leaf,pad; s32 value;} Entry;
typedef struct {u8 count;u8 pad[0x2b];Entry entries[1];} Obj;
s32 board_tile_kind(u8);u8 board_warp_destination(u8);s32 board_collect_neighbors(u8,u8,u8*);s32 board_cpu_score_landing(void*,u8);
void board_cpu_expand_landing_tree(Obj*p,u8 id,u8 parent,u8 depth){
u8 children[4];s32 n,i;
p->entries[p->count].id=id;
p->entries[p->count].value=board_cpu_score_landing((u8*)p+4,id);
p->entries[p->count].parent=parent;
p->entries[p->count].leaf=0;
if(depth<2){p->entries[p->count].leaf=1;p->count++;return;}
p->count++;
n=board_collect_neighbors(id,parent,children);
if(n>0){for(i=0;i<n;i++)board_cpu_expand_landing_tree(p,children[i],id,depth-1);}
else if(board_tile_kind(id)==2)board_cpu_expand_landing_tree(p,board_warp_destination(id),id,depth-1);
}