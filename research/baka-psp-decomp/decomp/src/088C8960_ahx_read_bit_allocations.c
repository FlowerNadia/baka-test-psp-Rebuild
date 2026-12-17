typedef struct {s32 pad0; s32 nbits; u8 pad8[0x178];} AllocTable;
typedef struct {s32 pad0,nch,pad8,padC,sblimit,jsbound;AllocTable *table;} FrameInfo;
extern s32 ahx_bitreader_read(void *,s32);
void ahx_read_bit_allocations(void *br,FrameInfo *info,s32 out[2][32]){
s32 i,ch;
s32 sblimit=info->sblimit,jsbound=info->jsbound,nch=info->nch;
AllocTable *table=info->table;
for(i=0;i<jsbound;i++)for(ch=0;ch<nch;ch++)out[ch][i]=ahx_bitreader_read(br,table[i].nbits);
for(i=jsbound;i<sblimit;i++)out[0][i]=out[1][i]=ahx_bitreader_read(br,table[i].nbits);
for(i=sblimit;i<32;i++)for(ch=0;ch<nch;ch++)out[ch][i]=0;
}