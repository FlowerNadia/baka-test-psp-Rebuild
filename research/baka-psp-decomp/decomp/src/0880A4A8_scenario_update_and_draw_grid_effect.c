typedef struct{u32 r,g;} Channels;
static inline Channels make_ch(s32 x, u32 curr, u32 left){
    Channels q;
    if(x==0) q.r = curr & 255; else q.r = left & 255;
    if(x==0) q.g = (curr & 0xFF00) >> 8; else q.g = (left & 0xFF00) >> 8;
    return q;
}
typedef struct {u8 pad[0x1D8];s16 count,intensity;} EffectSettings;
extern EffectSettings dialogue_script_state;
typedef struct {s32 a;u32 color;s32 c,d;} Pixel;
extern Pixel D_08963E30[],D_089668D0[];
typedef struct {u8 p[24];s32 (*rand)(s32);} RandomOps;
extern RandomOps D_0893C00C;
void scenario_draw_grid_mesh(void*,s32,s32);void libc_copy_bytes(void*,void*,s32);
extern u8 D_FF00FFFF[];
void scenario_update_and_draw_grid_effect(s32 arg0,s32 arg1,s32 arg2){
s32 mode=arg0&255; s32 val=arg1&65535; s32 x,y,i;u32 left,right,above,r,g,a; f32 intensity;
if(dialogue_script_state.count && dialogue_script_state.intensity){
 if(!mode){libc_copy_bytes(D_089668D0,D_08963E30,0x2AA0);scenario_draw_grid_mesh(D_089668D0,val,arg2);return;}
{
 for(i=0;i<31;i++)D_08963E30[i+589].color=0xFF000000;
 for(i=0;i<dialogue_script_state.count;i++){
  u16 idx = D_0893C00C.rand(31);
  D_08963E30[idx+589].color=0xFFFFFFF0;
  idx = D_0893C00C.rand(31);
  D_08963E30[idx+620].color=(u32)D_FF00FFFF;
 }
 intensity=(f32)dialogue_script_state.intensity;
 for(x=0;x<31;x++){
 for(y=20;y>0;y--){
 left=D_08963E30[y*31+x-1].color;right=D_08963E30[y*31+x+1].color;
 above=D_08963E30[(y-1)*31+x].color;
 {Channels q = make_ch(x, D_08963E30[y*31+x].color, left); r=q.r; g=q.g;}
 r=(r+(right&255)+(above&255)+(D_08963E30[y*31+x].color&255))>>2;
 g=(g+((right&0xF900)>>8)+((above&0xF200)>>8)+((D_08963E30[y*31+x].color&0xFF00)>>8))>>2;
 if(x<15)a=(u32)(intensity*(((f32)(y+1)/21.0f)+((f32)(16-x)/31.0f))*0.8f);
 else a=(u32)(intensity*(((f32)(y+1)/21.0f)+((f32)(x-14)/31.0f))*0.8f);
 if(a>=256)a=255;
 D_08963E30[(y-1)*31+x].color=(a<<24)|(g<<8)|r;
 }}
 scenario_draw_grid_mesh(D_08963E30,val,arg2);
 }
}}