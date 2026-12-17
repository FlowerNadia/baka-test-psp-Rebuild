typedef void(*Callback)(void*,s32);
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef struct {u8 a,b,state,pad;u32 offset;char *data;u32 *indices;u32 step;u32 x;char *records;u32 y;} Res;
extern Res D_089722A0[];extern char D_0896AC30[];extern char D_0893C00C[];extern s32 D_089314C8[];
extern s32 slot_load_resource(u8,u16);extern s32 render_get_vertex_depth(s32);
void slot_init_resident_decode(u8 n,u16 id,s32 v,u8 mode){Res*r;if(n<7){r=&D_089722A0[n];if(r->state!=1){F(D_0896AC30,char*,0x384)=r->data+((u32)*(u16*)&r->indices[id+r->offset]<<11);F(D_0896AC30,u8,0x390)=0;F(D_0896AC30,u8,0x391)=0;F(D_0896AC30,u32,0x3c4)=r->step;F(D_0896AC30,s32,0x380)=v;F(D_0896AC30,s32,0x388)=v;if(mode!=1)return;F(D_0896AC30,char*,0x38c)=F(D_0896AC30,char*,0x384);F(D_0896AC30,char*,0x384)+=0x1800;}else F(D_0896AC30,u32,0x384)=0;}}
s32 slot_decode_step(void){char*p=F(D_0896AC30,char*,0x384);u8 n;if(p){(*(Callback*)(D_0893C00C+0x1c))(p+((u32*)p)[F(D_0896AC30,u8,0x390)+1],F(D_0896AC30,s32,0x380));F(D_0896AC30,s32,0x388)+=F(D_0896AC30,s32,0x3c4);n=F(D_0896AC30,u8,0x390)+1;F(D_0896AC30,u8,0x390)=n;if(n>=*F(D_0896AC30,u32*,0x384))return 1;return 0;}return 1;}
s32 slot_load_by_record(u8 n,u16 id){char *p=D_089722A0[n].records;if(p){if(id!=65535)id=F(p,u16,id*56);else return 1;}if(slot_load_resource(n,id)){char*q=D_0896AC30+n*128;q[8]=0;q[10]=0;q[11]=0;return 1;}return 0;}
s32 slot_resolve_vertex_depth(u8 n){s32 v=0,t=F(D_0896AC30,s32,n*128+32);if(t)v=t;else if(n==1&&F(D_0896AC30,u16,0x3aa))v=render_get_vertex_depth(0);else if(n<7)v=D_089314C8[n];if(v==0)return 0;return v;}