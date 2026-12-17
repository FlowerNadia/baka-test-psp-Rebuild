typedef struct {u8 pad[12];u8 flags,index,high;u8 padf[3];u16 id;u16 a,b;u8 pad18[44];u16 *script;s32 data;} Script4;
extern Script4 board_reaction_state;
typedef struct {u8 pad[72];s32 (*poll)(void*,s32,s32);} Poll4;extern Poll4 D_0893C00C;
typedef struct {void *a,*b;void (*copy)(u16,s32,void*,s32,s32,s32,s32);} Copy4;extern Copy4 font_dispatch;
typedef struct{void *p;u32 pad[3];} Entry4;extern Entry4 sprite_resource_table[];
extern s32 resource_get_slice_ptr(s32);extern void texture_upload_region(void*,s32);
static inline u8 second4(s32 a){s32 b;a&=255;b=1;if(board_reaction_state.flags&2)b=(D_0893C00C.poll(&board_reaction_state.b,32,255)!=0)&255;return (u8)((u8)(a+b)>=2);}
void text_reveal_glyph14(void) {
s32 a=1,b;u16 v; s32 n;
if(board_reaction_state.flags&1)a=(D_0893C00C.poll(&board_reaction_state.a,32,255)!=0)&255;
if(second4(a)){
v=*board_reaction_state.script++;
n=resource_get_slice_ptr(9);
font_dispatch.copy(v,n,(void*)(board_reaction_state.data+(((board_reaction_state.high<<8)+board_reaction_state.index)*14>>1)),2,256,14,0);
{s32 data; u16 id=board_reaction_state.id;
board_reaction_state.index++;data=board_reaction_state.data;
texture_upload_region(sprite_resource_table[id].p,data);}
}
}