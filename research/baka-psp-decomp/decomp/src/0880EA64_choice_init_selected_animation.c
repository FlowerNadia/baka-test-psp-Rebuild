extern s32 script_test_local_flag(u16);extern s32 script_read_tagged_value(s32);
typedef struct {s32 unk; u16 *p; u8 pad[0xE8];s16 n;} G;
extern G dialogue_script_state;
extern void choice_anim_set_amplitude(s32);extern void choice_items_init_wave(void *,s32,s32,s32,s32);
u16 script_select_operand_by_flag(void){s32 n=script_test_local_flag(*(u16*)((s32)dialogue_script_state.p+2));return *(u16*)((s32)dialogue_script_state.p+n*2+2);}
s32 script_compare_u16(s32 a,s32 b,s32 c){s32 x=a&65535;u32 op=b&65535;s32 y=c&65535;switch(op){case 0:if(x<y)return 1;break;case 1:if(y>=x)return 1;break;case 2:if(x==y)return 1;break;case 3:if(x!=y)return 1;break;case 4:if(y<x)return 1;break;case 5:if(x>=y)return 1;break;}return 0;}
s32 script_read_condition_operand(s32 a){a&=65535;if((a&0xf000)==0x3000)return script_test_local_flag(a&0xfff);return script_read_tagged_value(a);}
void choice_init_selected_animation(void){s32 n;choice_anim_set_amplitude(0x88);n=dialogue_script_state.n;choice_items_init_wave((void*)(n*12+((s32)&dialogue_script_state+0x118)),1,4,1,0);n=dialogue_script_state.n;*(u16*)((s32)n*20+(s32)&dialogue_script_state+0x5e)=*(u16*)(n*12+(s32)&dialogue_script_state+0x122);}