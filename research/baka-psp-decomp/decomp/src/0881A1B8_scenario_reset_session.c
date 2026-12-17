typedef struct {s32 a,b;u8 p[4];u8 c,d,e,f;u8 p2[2];u8 g;u8 p3[25];u8 h,i,j,k;} S6;
typedef struct {u8 p[12];s16 a;u8 p1[0x46-14];u8 b,c,d;u8 p2[7];s16 e,f;u8 p3[0x6b-0x54];u8 g;} T6;
extern S6 scenario_session;extern T6 game_runtime_flags;extern void *asset_shared_scratch;
void scenario_init_saved_substructures(void);void scenario_reset_saved_record_list(void);void script_clear_label_stack(void);void system_save_apply_options(s32,s32);
void *libc_copy_bytes(void*,const void*,u32);void *memset(void*,s32,u32);
#define F(base,type,off) (*(type*)((u8*)(base)+(off)))
void scenario_reset_session(u8 a){void *backup=asset_shared_scratch;if(a)libc_copy_bytes(backup,&scenario_session,0xdfc);memset(&scenario_session,0,0xdfc);scenario_init_saved_substructures();scenario_reset_saved_record_list();script_clear_label_stack();system_save_apply_options(0,0);
scenario_session.a=0;scenario_session.b=0;scenario_session.c=0;scenario_session.d=0;scenario_session.e=3;scenario_session.f=3;scenario_session.g=255;scenario_session.h=0;scenario_session.i=0;scenario_session.j=0;scenario_session.k=0;
scenario_set_launch_parameters(65535,0,0,0);game_runtime_flags.a=0;game_runtime_flags.b=0;game_runtime_flags.d=0;game_runtime_flags.c=0;game_runtime_flags.e=0;game_runtime_flags.f=0;game_runtime_flags.g=255;game_reset_scenario_and_font();}