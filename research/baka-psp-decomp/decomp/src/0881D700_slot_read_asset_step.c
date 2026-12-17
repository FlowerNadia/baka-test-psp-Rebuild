typedef struct { void (*f[22])(); } FnTbl;
typedef struct { u16 pad; u16 v; } Ent;
typedef struct { u16 id; u16 pad; s32 base; s32 pad2; Ent *ents; u8 pad3[0x10]; } SndEnt;
typedef struct { u8 pad[0x394]; u8 state; s8 cur; u16 sub; } SndState;
extern FnTbl scene_api;
typedef struct { void *pad[8]; void (*play)(u16, void *, u16, s32); void *pad2; s32 (*poll)(void); } FnTbl2;
extern FnTbl2 asset_file_callbacks;
extern SndState D_0896AC30;
extern SndEnt D_089722A0[];
u8 slot_read_asset_step(u8 a, void *buf, u16 b) {
s32 r;
if(a>=7)return 1;
if(D_0896AC30.cur!=-2) { if(D_0896AC30.cur!=a || D_0896AC30.sub!=b)return 0; }
((void (*)(void))scene_api.f[7])();
D_0896AC30.cur=a; D_0896AC30.sub=b;
if(D_0896AC30.state==0) {
asset_file_callbacks.play(D_089722A0[a].id,buf,D_089722A0[a].ents[b+D_089722A0[a].base].v,b+D_089722A0[a].base);
D_0896AC30.state=1; ((void (*)(void))scene_api.f[7])();return 0;
} else if(D_0896AC30.state==1) {
if(asset_file_callbacks.poll()==1){D_0896AC30.state=2;((void (*)(void))scene_api.f[10])();}
((void (*)(void))scene_api.f[7])();return 0;
} else if(D_0896AC30.state==2) {
r=((s32 (*)(void *,s32))scene_api.f[11])(buf,D_089722A0[a].ents[b+D_089722A0[a].base].v<<11);
if(r==2){((void (*)(void))scene_api.f[7])();return 0;}
else if(r==1){D_0896AC30.state=0;D_0896AC30.cur=-2;D_0896AC30.sub=0xFFFF;((void (*)(void))scene_api.f[6])();return 1;}
else {D_0896AC30.state=0;((void (*)(void))scene_api.f[7])();return 0;}
}
D_0896AC30.state=0;D_0896AC30.cur=-2;D_0896AC30.sub=0xFFFF;((void (*)(void))scene_api.f[6])();return 1;
}