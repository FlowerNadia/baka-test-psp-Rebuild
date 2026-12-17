extern u8 scenario_session[],system_save_live[];
extern void *memset(void*,s32,u32);
void script_clear_label_stack(void){memset(scenario_session+0x7d4,0,0x30);}
void script_push_label(s32 a){if(*(s32*)(scenario_session+0x7f4)<16){s32 n=(*(s32*)(scenario_session+0x7f4))++;*(u16*)(scenario_session+0x7d4+n*2)=a&65535;}}
u16 script_pop_label(void){s32 n=*(s32*)(scenario_session+0x7f4)-1;u16 v;if(n<0)return 65535;*(s32*)(scenario_session+0x7f4)=n;v=*(u16*)(scenario_session+0x7d4+n*2);*(u16*)(scenario_session+0x7d4+n*2)=0;return v;}
void script_reset_global_flags(void){s32 i;for(i=0;i<1;i++)system_save_live[0x13b0+i]=0;}