typedef struct Chunk {u32 count;u32 offsets[1];} Chunk;
typedef struct {u32 ptrs[2];u8 pad8;u8 selected;u8 padA[62];u8 active,bank;u8 pad4a[54];} Channel;
typedef struct {Channel channel[7];u32 p380;struct Chunk *data;u8 pad388[8];u8 index,state,buffer;} AudioState;
typedef struct {u32 p0,block;u8 pad8[16];u16 a,b;u8 pad1c[20];} Block;
typedef struct {void(*fn[22])(void);} Ops;
typedef struct {u32 pad[7];void(*copy)(void*,void*);} CopyOps;
extern AudioState D_0896AC30;extern Block D_08958228[3][7];extern Ops scene_api;extern CopyOps D_0893C00C;extern s32 D_08931490[];
void slot_begin_bank_decode(s32,s32);void sceKernelDcacheWritebackRange(void*,s32);
s32 slot_decode_bank_step(u8 id,u16 num,u8 select){Channel *c;Block *b;u32 dest;s32 off;
if(id>=7)return 1;scene_api.fn[7]();off=id<<7;c=(Channel*)(off+(u32)&D_0896AC30);b=&D_08958228[c->bank][id];
if(!D_0896AC30.state){slot_begin_bank_decode(id,num);D_0896AC30.state=1;}
dest=*(u32*)(off+(D_0896AC30.buffer<<2)+(u32)&D_0896AC30);
if(D_0896AC30.state!=2){D_0893C00C.copy((u8*)D_0896AC30.data+*(u32*)((u32)D_0896AC30.data->offsets+(D_0896AC30.index<<2)),(void*)(dest+b->block*D_0896AC30.index));
if((u8)++D_0896AC30.index<D_0896AC30.data->count)goto pending;}
b->b=0;b->a=0;D_0896AC30.index=0;D_0896AC30.state=0;if(select)c->selected=D_0896AC30.buffer;
{s32 *size=&D_08931490[id];c->active=0;sceKernelDcacheWritebackRange((void*)dest,*size);}D_0896AC30.index=0;scene_api.fn[6]();return 1;
pending:scene_api.fn[7]();return 0;}