extern s32 script_test_global_flag(s32);
s32 script_global_flag_list_step(void*a){u16*p=(u16*)((u8*)a+4);u16 v=*p;u8 sum=0,count=0;if((s16)v!=-1){do{sum=(sum+script_test_global_flag(v))&255;p++;v=*p;count=(count+1)&255;}while((s16)v!=-1);}s32 r=1;if(sum!=count)r=(count+3)&255;return r;}extern void scenario_init_saved_substructures(void),scenario_reset_saved_record_list(void),scenario_clear_modes_and_free_work(void);
extern void (*scene_api[22])(s32);
typedef struct{u8 bytes[112];} Rec39;extern Rec39 game_runtime_flags;
typedef struct{s32 value;u8 bytes[3580];} State39;extern State39 scenario_session;
void scenario_reset_and_switch_scene(s32 a,s32 b){s32 x=(u8)a,y=(u8)b;scenario_init_saved_substructures();scenario_reset_saved_record_list();scenario_clear_modes_and_free_work();scene_api[16](x);scene_api[5](3);s32 v=0;if(y<2)v=y;game_runtime_flags.bytes[14]=v;}
extern void scenario_init_record_block(void*,s32);
void scenario_start_with_record(s32 a,s32 b,s32 c){s32 x=(u16)b,y=(u8)c;scenario_reset_and_switch_scene((u8)a,0);scenario_init_record_block((u8*)&scenario_session+0x5C,x);scenario_session.value=x;s32 v=0;if(y<2)v=y;game_runtime_flags.bytes[14]=v;}
typedef struct{u8 bytes[5680];} Flags39;extern Flags39 system_save_live;
extern s32 voice_clamp_character_index(s32);
s32 voice_enabled_for_character(s32 a){s32 v=voice_clamp_character_index(a&255);if(v>=13)v=13;if(v<14&&system_save_live.bytes[0x15F6]&&(system_save_live.bytes[0x15F8]==0||(system_save_live.bytes[0x15F8]==2&&system_save_live.bytes[0x1600+v])))return 1;return 0;}