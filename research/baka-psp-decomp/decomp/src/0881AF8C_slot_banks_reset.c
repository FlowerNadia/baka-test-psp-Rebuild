typedef struct {s16 count;u16 size;s32 base;s16 (*entries)[2];s32 active;} Bank;
typedef struct {s32 a,offset,b;u16 (*items)[2];s32 pad[4];} Group;
extern Bank D_089587E0[4];extern s8 D_0896AC30[];extern Group D_089722A0[];
void slot_banks_reset(void){s32 i=0,j=0;Bank*p=D_089587E0;for(;i<4;i++,p++){for(j=0;j<p->count;j++)p->entries[j][0]=-2;p->active=0;}D_0896AC30[0x395]=-2;D_0896AC30[0x394]=0;}
s32 party_count_valid(u8*p){u8 n=0;s32 i;if(!p)return 0;{for(i=0;i<4;i++){u8 c=p[i];if((s8)c>=0&&c<9)n++;}return n;}return 0;}
s32 slot_cache_choose_size_class(u8 a,s16 b){Bank*p; s32 i;Group*g;u16 size;if(D_0896AC30[0x3B1]){s32 index=b;g=&D_089722A0[a];size=g->items[index+g->offset][1];i=0;p=D_089587E0;do{if(p->size<size){i++;p++;if(i>=4)return 255;}else return (u8)i;}while(1);}return 0;}
s32 slot_bank_block_address(u8 a,u8 b){Bank*p;if(!D_0896AC30[0x3B1])return *(s32*)((char*)D_089722A0+0x28);p=&D_089587E0[a];return p->base+b*(p->size<<11);}
