/* identical to script_branch_stat_zero (matched), with its names changed by decompdecomp */
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern s32 dialogue_script_state,scenario_session;
extern void *script_lookup_text_with_hook(u16);
extern s32 script_is_current_id(u16),script_valid_stat_index(s32);
void script_branch_other_id(void){F(&dialogue_script_state,s8,12)=1;F(&dialogue_script_state,s8,14)=0;if(script_is_current_id(F(F(&dialogue_script_state,void*,4),u16,2))==0){F(&dialogue_script_state,void*,4)=script_lookup_text_with_hook(F(F(&dialogue_script_state,void*,4),u16,4));return;}F(&dialogue_script_state,void*,4)=(u8*)F(&dialogue_script_state,void*,4)+6;}
void script_wait_counter_or_confirm(void){u32 n;F(&dialogue_script_state,s8,12)=0;F(&dialogue_script_state,s8,14)=0;n=F(&dialogue_script_state,u32,0xc80)+1;F(&dialogue_script_state,u32,0xc80)=n;if(F(F(&dialogue_script_state,void*,4),u16,2)<n || (F(&dialogue_script_state,s32,0x40)&0x2000)){F(&dialogue_script_state,void*,4)=(u8*)F(&dialogue_script_state,void*,4)+4;}}
void script_branch_on_session_id(void){s32 n;F(&dialogue_script_state,s8,12)=1;n=F(F(&dialogue_script_state,void*,4),u16,2)&0xfff;F(&dialogue_script_state,s8,14)=0;if(script_valid_stat_index(n)!=0 && n==F(&scenario_session,u8,0xaf)){F(&dialogue_script_state,void*,4)=script_lookup_text_with_hook(F(F(&dialogue_script_state,void*,4),u16,4));}else F(&dialogue_script_state,void*,4)=(u8*)F(&dialogue_script_state,void*,4)+6;}
s32 script_read_register(u16 a){if(a<8)return *(s16*)((u8*)&scenario_session+a*2+0x4c);return 0;}