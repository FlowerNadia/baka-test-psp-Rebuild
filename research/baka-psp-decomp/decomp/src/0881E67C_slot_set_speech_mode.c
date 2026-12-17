typedef struct {u8 pad[0x50];u8 c,b;u8 gap[4];u8 flag;u8 gap2;u16 d;u8 gap3[0x16];u64 reset;u8 tail[8];} State2;
extern State2 D_0896AC30[];extern u64 D_08935160;
void slot_set_speech_mode(u8 a,u8 b){if(a!=1&&a<7){D_0896AC30[a].flag=b;D_0896AC30[a].reset=D_08935160;}}
void slot_set_anim_draw_context(u8 a,u8 b,u8 c,s32 d){if(a!=1&&a<7){D_0896AC30[a].c=c;D_0896AC30[a].b=b;D_0896AC30[a].d=d;}}