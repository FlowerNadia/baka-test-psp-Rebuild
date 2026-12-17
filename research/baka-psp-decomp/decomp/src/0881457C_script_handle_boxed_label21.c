typedef struct {s32 a,p;u8 pad[4];s8 c;u8 d;s8 e;u8 pad2[0x2BC-15];s8 active;u8 q,count,height;s16 x;} State;
extern State dialogue_script_state;
extern void (*window_api[])(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern s32 msg_get_glyph_delay(void);
extern void dialogue_reset_boxed_label(s32);
extern s32 dialogue_render_label21(s32,s32);
extern u8 glyph_string_capped_length(s32,s32);
void script_handle_boxed_label21(void){s32 n,step,ptr;u8 result,count;u16 width;
dialogue_script_state.c=0;dialogue_script_state.e=0;dialogue_reset_boxed_label(1);
n=dialogue_render_label21(dialogue_script_state.p+2,3);
result=glyph_string_capped_length(dialogue_script_state.p+2,21);
ptr=dialogue_script_state.p;step=n*2+4;ptr+=step;dialogue_script_state.p=ptr;dialogue_script_state.count=result;
dialogue_script_state.active=1;count=dialogue_script_state.count;
dialogue_script_state.height=count*msg_get_glyph_delay()+60;
width=count*18+20;
dialogue_script_state.x=(480-width)/2;
window_api[1](4,dialogue_script_state.x,117,width,38,65535,4,0,0,7);
}