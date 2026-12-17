typedef struct{u32 z,offset;s32 width,rows,stride,z14,y,x;u8 pad[16];} Tile222;
typedef struct{u8 pad[12];Tile222*tiles;u8*data;u8 tail[4];} Bank222;
typedef struct{u16 bank;u8 a,result;void**items;u8 metadata[2];u8 base;u8 pad[5];} Slot222;
typedef struct{Bank222 banks[9];Slot222 slots[12];u8 pad[4];s32 buffer;} State222;
extern State222 blc_cache;extern s32(*D_0893C00C[])(void*,void*);
s32 blc_entry_busy(u16);void memset(void*,s32,s32);void libc_copy_bytes(void*,void*,s32);void sceKernelDcacheWritebackRange(void*,s32);
void blc_entry_build_frame(u16 id,u8 index,u8 variant,u8 flush){
s32 dst=blc_cache.buffer+id*0x4000;Slot222*p=&blc_cache.slots[id];
if(!blc_entry_busy(id)){Bank222*b;Tile222*t;u8*src;s32 out; s32 i;
p->result=D_0893C00C[13](p->items[variant],p->metadata);
b=&blc_cache.banks[p->bank];t=&b->tiles[index+p->base];src=b->data+t->offset;
memset((void*)dst,0,0x4000);i=0;out=t->y+t->x*t->stride;out=dst+out;
while(i<t->rows){libc_copy_bytes((void*)out,src,t->width);out+=t->stride;i++;src+=t->width;}
if(flush)sceKernelDcacheWritebackRange((void*)dst,0x4000);
}}