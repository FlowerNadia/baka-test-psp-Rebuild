extern u8 dialogue_script_state[],sprite_resource_table[],D_00FFFFFF[];
#define F(p,o,t) (((struct {u8 pad[o];t value;}*)(p))->value)
extern void choice_anim_set_amplitude(s32),choice_items_init_wave(void*,u8,s32,s32,s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_horizontal_strip_at(u16,u16,u16,s32,u16,u32),msg_clear_page(s32),msg_clear_speaker(s32);
extern s32 msg_step_alpha(s32,s32),msg_scaled_step(s32);
void choice_init_row_animation(void){u8 *p,*q;s32 i,n;choice_anim_set_amplitude(0x88);p=dialogue_script_state;choice_items_init_wave(p+0x118,F(p,0xfc,s8)&255,4,0,0);n=F(dialogue_script_state,0xfc,s8);i=0;q=dialogue_script_state;if(i<n)do{i++;F(p,0x5e,u16)=F(q,0x122,u16);q+=12;p+=20;}while(i<n);}
void choice_draw_row_frame(s32 unused,u16 a,s16 b,s16 c,u16 d){sprite_set_active_resource(6);texture_bind_with_offsets(F(sprite_resource_table,0x60,u8*)+12,0,0);sprite_draw_horizontal_strip_at(a,b&65535,c&65535,0x1a0,65535,((u32)d<<24)|(u32)D_00FFFFFF);}
s32 msg_delayed_fade_in_step(void){s8 t;if(F(dialogue_script_state,0xc7a,u8)==1){F(dialogue_script_state,0x262,s8)=0;return 1;}t=F(dialogue_script_state,0x262,s8)-1;F(dialogue_script_state,0x262,s8)=t;if(t>0)return 0;F(dialogue_script_state,0x262,s8)=0;if(msg_step_alpha(msg_scaled_step(16),1)==0)return 0;return 1;}
void dialogue_clear_text_for_slot_fade(u8 a,u32 b){if(F(dialogue_script_state,0x261,u8)!=0&&a==1&&F(dialogue_script_state,0x249,u8)==1){msg_clear_page(1);msg_clear_speaker(0);if(b>=255)F(dialogue_script_state,0x262,s8)>>=1;}}
