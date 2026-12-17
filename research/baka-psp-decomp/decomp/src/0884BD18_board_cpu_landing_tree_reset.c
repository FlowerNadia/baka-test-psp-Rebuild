typedef struct {u8 a,b,valid,pad;s32 value;} EntryBD;
typedef struct {u8 count,other;u8 pad[42];EntryBD entries[64];} TableBD;
void board_cpu_landing_tree_reset(TableBD*a){s32 i;for(i=0;i<64;i++){a->entries[i].value=0;a->entries[i].a=255;a->entries[i].b=255;}a->count=0;a->other=0;}
s32 board_cpu_best_landing_leaf(TableBD*a){s32 i=0,r=255,best=(s32)0xfa0a1f01;u8 count=a->count;if(count>0){EntryBD*p=a->entries;do{if(p->valid){s32 n=p->value;if(best<n){r=i&255;best=n;}}i++;p++;}while(i<count);}if(r==255)r=0;return r;}