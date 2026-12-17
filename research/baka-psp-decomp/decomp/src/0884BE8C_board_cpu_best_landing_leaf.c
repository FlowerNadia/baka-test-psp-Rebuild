typedef struct {u8 a,b,valid,pad;s32 value;} EntryBD;
typedef struct {u8 count,other;u8 pad[42];EntryBD entries[64];} TableBD;
extern u8 D_FA0A1F01[];
s32 board_cpu_best_landing_leaf(TableBD*a){s32 best;u8 count;s32 i,r;EntryBD*p;best=(s32)D_FA0A1F01;i=0;count=a->count;r=255;if(i<count){p=a->entries;do{if(p->valid){s32 n=p->value;if(best<n){r=i&255;best=n;}}i++;p++;}while(i<count);}if(r==255)r=0;return r;}