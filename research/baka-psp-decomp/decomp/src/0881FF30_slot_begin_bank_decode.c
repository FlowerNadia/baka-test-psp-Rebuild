typedef struct {u8 flag,param,pad[6];} Meta;
typedef struct {u32 ptr[2];u8 p8,selected;u8 pA[26];u16 num,p26,nums[2];u8 p2c[16];Meta meta[2];u8 p4c[3],flag4f;u8 p50[48];} Channel;
typedef struct {Channel channel[7];u32 p380,data,p388,result;u8 index,state,buffer;u8 p393[6];u8 force;u8 p39a[23];u8 special;} Audio;
typedef struct {u8 pad[2],direct,p3;u32 first,base;u32 *offsets;u8 p10[16];} Source;
typedef struct {u32 p0,p4,p8,buffer;u8 p10[16];u32 size;u8 p24[12];} Bank;
typedef struct {u8 pad[0x3C];void(*a)(u32,u32,u8);void(*b)(u32,u32,u8);} Calls;
typedef struct {void(*fn[22])(void);} Ops;
extern Audio D_0896AC30;extern Source D_089722A0[7];extern Bank D_08958228[3][7];extern u16 D_089314AC[7][2];extern Calls D_0893C00C;extern Ops scene_api;extern u32 D_08AEF000;extern u8 scenario_session[];extern u8 D_0896B000[7][2][0x830];
extern u32 slot_cache_lookup_address(s32,s16);extern void event_hook_dispatch(s32,u16);extern void texture_upload_palette(Bank*,u32);extern void libc_copy_bytes(void*,void*,s32);
void slot_begin_bank_decode(u8 id,u16 num){
Source*src=&D_089722A0[id];s32 direct=src->direct;Audio*g=&D_0896AC30;s32 one=1;s32 off=id<<7;Channel*c=(Channel*)(off+(u32)g);Bank*b;u32 bankoff;s32 twice;u32 data,value;s32 sel;u16 current;Channel*cm;
if(direct){if(g->special==one)value=slot_cache_lookup_address(id,(s16)num);else value=src->base;sel=c->selected^1;current=c->num;g->data=value;}
else {value=src->base+((*(u16*)((u32)src->offsets+((num+src->first)<<2)))<<11);sel=c->selected^1;g->data=value;current=c->num;}
g->buffer=sel;sel=g->buffer;twice=sel*2;g->index=0;
((Channel*)(off+twice+(u32)g))->nums[0]=current;c->flag4f=0;
if(id==one){event_hook_dispatch(1,num);sel=g->buffer;data=g->data;twice=sel*2;bankoff=(*((u8*)c+0x49))*336+id*48;b=(Bank*)(bankoff+(u32)D_08958228);}
else {s32 two=2;bankoff=(*((u8*)c+0x49))*336+id*48;data=g->data;b=(Bank*)(bankoff+(u32)D_08958228);if(id==two&&!g->force){g->buffer=0;sel=g->buffer;twice=sel*2;}}
{u32 buf=*(u32*)(off+(sel<<2)+(u32)g);u32 sizeoff=(id<<2)+twice;u16*size=(u16*)D_089314AC;b->buffer=buf;{u32 metaoff=sel<<3;b->size=*(u16*)(sizeoff+(u32)size);cm=(Channel*)(off+metaoff+(u32)g);}}
if(cm->meta[0].flag&&id>0&&id<7){
D_0893C00C.b(data,D_08AEF000,cm->meta[0].param);bankoff=(*((u8*)c+0x49))*336+id*48;data=D_08AEF000;g->result=data;b=(Bank*)(bankoff+(u32)D_08958228);
}else if((id==2&&c->num<84)||(id!=5&&id>=3&&id<7&&c->num<84)){
D_0893C00C.a(data,D_08AEF000,scenario_session[0xFC]);bankoff=(*((u8*)c+0x49))*336+id*48;data=D_08AEF000;g->result=data;b=(Bank*)(bankoff+(u32)D_08958228);
}else g->result=data;
texture_upload_palette(b,data);
libc_copy_bytes(D_0896B000[id][g->buffer],(void*)(g->data+0x400),0x830);
{Ops*ops=&scene_api;g->data+=0x1800;ops->fn[7]();}
}
