typedef struct { u8 pad[0x10]; u16 field10; u8 pad12[0x7f2]; s16 values[9]; } LocalState;
typedef struct { s32 unk0; u16 a,c; u8 b,d; } LocalParams;
extern LocalState scenario_session; extern LocalParams game_runtime_flags;
void scenario_clamp_stats(void) { s32 i=0; LocalState *p=&scenario_session; do { if(p->values[0]<0) p->values[0]=0; if(p->values[0]>=256) p->values[0]=255; i++; p=(LocalState *)((u8 *)p+2); } while(i<9); }
void scenario_set_launch_parameters(s32 arg0,s32 arg1,s32 arg2,s32 arg3) { u16 a=arg0; u8 b=arg1; u16 c=arg2; u8 d=arg3; u8 v; game_runtime_flags.a=a; v=0; if(b<9) v=b; game_runtime_flags.b=v; game_runtime_flags.c=c; game_runtime_flags.d=d; scenario_session.field10=a; }