extern u8 dialogue_script_state[]; extern s8 choice_row_order[]; extern void (*choice_phase_handlers[])(void);
extern void *memset(void*,s32,u32); extern void *shuffle_byte_list(void*,const void*,u32); extern void choice_clear_texture(void);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void choice_init_order(u16 a){s8 buf[8];s32 i;memset(buf,0,8);for(i=0;i<5;i++){choice_row_order[i]=i;buf[i]=i;}if(a==0xff5e)shuffle_byte_list(choice_row_order,buf,5);}
s32 choice_get_source_index(u8 a){if(a<F(dialogue_script_state,s8,0xfc))return F(dialogue_script_state+a*20,s32,0x58)&255;return 0;}
void choice_reset_rows(u8 a){s32 i;u8*p=dialogue_script_state;for(i=0;i<5;i++,p+=20){F(p,u16,0x56)=65535;F(p,s32,0x58)=0;F(p,u16,0x5e)=255;F(p,u16,0x62)=0;}if(a){F(dialogue_script_state,u16,0xf0)=0;dialogue_script_state[0xfc]=0;dialogue_script_state[0xfd]=0;for(i=0,p=dialogue_script_state;i<5;i++,p+=20){F(p,u16,0x54)=0;F(p,u16,0x5c)=0;}choice_clear_texture();}dialogue_script_state[0xf4]=0;F(dialogue_script_state,u16,0xf6)=0;F(dialogue_script_state,u16,0xfe)=0;}
void choice_tick(void){if(dialogue_script_state[0xf4]>=5)dialogue_script_state[0xf4]=4;choice_phase_handlers[dialogue_script_state[0xf4]]();}
