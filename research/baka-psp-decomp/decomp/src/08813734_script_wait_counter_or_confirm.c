#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
typedef struct {s32 head;u8 *pc;s32 p8;s8 active,pD,flag,pF;u8 pad[0x30];s32 flags;u8 pad44[0xc3c];u32 count;} ScriptState;
extern volatile ScriptState dialogue_script_state;extern s32 scenario_session;
extern void *script_lookup_text_with_hook(u16);
extern s32 script_stat_is_nonzero(u16),script_valid_stat_index(s32);
void script_branch_stat_zero(void){F(&dialogue_script_state,s8,12)=1;F(&dialogue_script_state,s8,14)=0;if(script_stat_is_nonzero(F(F(&dialogue_script_state,void*,4),u16,2))==0){F(&dialogue_script_state,void*,4)=script_lookup_text_with_hook(F(F(&dialogue_script_state,void*,4),u16,4));return;}F(&dialogue_script_state,void*,4)=(u8*)F(&dialogue_script_state,void*,4)+6;}
void script_wait_counter_or_confirm(void){u32 n;u16 limit;void*p;dialogue_script_state.active=0;dialogue_script_state.flag=0;n=dialogue_script_state.count;p=dialogue_script_state.pc;n++;limit=F(p,u16,2);dialogue_script_state.count=n;if(limit<n || (dialogue_script_state.flags&0x2000))dialogue_script_state.pc=(u8*)p+4;}
void script_branch_on_session_id(void){s32 n;n=F(F(&dialogue_script_state,void*,4),u16,2)&0xfff;F(&dialogue_script_state,s8,12)=1;F(&dialogue_script_state,s8,14)=0;if(script_valid_stat_index(n)!=0 && n==F(&scenario_session,u8,0xaf)){F(&dialogue_script_state,void*,4)=script_lookup_text_with_hook(F(F(&dialogue_script_state,void*,4),u16,4));}else F(&dialogue_script_state,void*,4)=(u8*)F(&dialogue_script_state,void*,4)+6;}
s16 script_read_register(u16 a){if(a<8)return *(s16*)(a*2+(u8*)&scenario_session+0x4c);return 0;}