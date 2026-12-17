typedef void(*Callback)(void*,s32);
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef struct {u16 id,pad;} Index;
typedef struct {u8 a,b,state,pad;u32 offset;char *data;Index *indices;u32 step;u32 x;char *records;u32 y;} Res;
extern Res D_089722A0[];typedef struct {char pad[0x380];s32 value;char *data;s32 position;char*previous;u8 index,flag;char pad392[0x32];s32 step;} ResourceState;
extern ResourceState D_0896AC30;typedef struct {Callback c[27];} Callbacks;extern Callbacks D_0893C00C;extern s32 D_089314C8[];
extern s32 slot_load_resource(u8,u16);extern s32 render_get_vertex_depth(void);
void slot_init_resident_decode(u8 n,u16 id,s32 v,u8 mode){Res*r;if(n<7){r=&D_089722A0[n];if(r->state==1){D_0896AC30.data=0;return;} {char *data=r->data+((u32)r->indices[id+r->offset].id<<11);u32 step=r->step;D_0896AC30.data=data;D_0896AC30.index=0;D_0896AC30.flag=0;D_0896AC30.step=step;D_0896AC30.value=v;D_0896AC30.position=v;if(mode==1){D_0896AC30.previous=D_0896AC30.data;D_0896AC30.data+=0x1800;}}}}
s32 slot_decode_step(void){char*p=D_0896AC30.data;u8 n;if(p){D_0893C00C.c[7](p+((u32*)(p+4))[D_0896AC30.index],D_0896AC30.value);D_0896AC30.position+=D_0896AC30.step;n=D_0896AC30.index+1;D_0896AC30.index=n;if((u32)(n&0xff)>=*F(&D_0896AC30,u32*,0x384))return 1;return 0;}return 1;}
s32 slot_load_by_record(u8 n,u16 id){char *p=D_089722A0[n].records;if(p){if(id!=65535)id=F(p,u16,id*56);else return 1;}if(slot_load_resource(n,id)){char*q=(char*)&D_0896AC30+n*128;q[8]=0;q[10]=0;q[11]=0;return 1;}return 0;}
s32 slot_resolve_vertex_depth(u8 n){s32 v=0,t=F(((s32)n<<7)+(char*)&D_0896AC30,s32,32);if(t)v=t;else if(n==1&&F(&D_0896AC30,u16,0x3aa))v=render_get_vertex_depth();else if(n<7)v=D_089314C8[n];if(v==0)return 0;return v;}