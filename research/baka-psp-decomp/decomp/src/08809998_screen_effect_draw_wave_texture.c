extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32),render_draw_2d_triangle_strip(void*,s32);
typedef struct { u8 pad[0x140]; u16 alpha; s16 phase; } State;
extern State scenario_session;
extern struct {u8 pad[128]; u8 *p;} sprite_resource_table;
extern union {u8 bytes[64];s16 h[32];s32 w[16];} D_089576C0;
extern f32 D_08AEEBE8[];
#define H(o) scenario_session.phase
#define U(o) scenario_session.alpha
#define V(o) D_089576C0.h[(o)/2]
#define W(o) D_089576C0.w[(o)/4]
static inline s32 upper(s32 v) { if(v>=511)v=510; return v; }
void screen_effect_draw_wave_texture(void) {
 s32 a,b,i,t,n,yy,z; f32 scale; s16 y,x; s32 next; u16 alpha;
 if(U(0x140)!=0 && U(0x140)<256) {
 render_set_vertex_depth(5); sprite_set_active_resource(8);
 texture_bind_direct(sprite_resource_table.p+12,1,1);
 scale=32.0f; a=0;x=0;b=0;
 alpha=U(0x140);
 D_089576C0.bytes[7]=alpha; D_089576C0.bytes[23]=alpha; D_089576C0.bytes[39]=alpha; D_089576C0.bytes[55]=alpha;
 i=0; goto render;
 }U(0x140)=0;return;
 render:
 do {
 y=(s32)(D_08AEEBE8[(a+H(0x142))&255]*scale); y-=32;
 z=0;if(b>=0) z=upper(b);
 t=z<<16; n=t+0x20000; W(0)=t; W(16)=n; t+=256; W(32)=t; W(48)=t+0x20000;
 V(24)=y;V(8)=y;V(42)=x;yy=y+544;V(10)=x;V(56)=yy;
 next=x+2;V(40)=yy;V(58)=next;V(26)=next;
 render_draw_2d_triangle_strip(&D_089576C0,4);
 x=next;i++;b+=2;a+=2;
 }while(i<256);
 H(0x142)=H(0x142)+1;
 return;
}