#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern void asset_reset_load_steps(void);extern void (*fade_api[])(void);extern s32 boot_splash_state;
extern u8 title_scene_state[];extern void ui_counter_step_wrap_or_bounce(void*);extern void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,u32);
extern void memset(void*,s32,s32);extern void libc_copy_bytes(void*,void*,s32);extern s32 sjis_to_utf8(void*,s32,void*);extern void libc_printf(char*,...);extern char D_08947970[];
void boot_init_splash(u8 a){asset_reset_load_steps();fade_api[7]();boot_splash_state=a?5:0;}
void title_draw_animated_cursor(void){if(F(title_scene_state,s16,0x74)){ui_counter_step_wrap_or_bounce(title_scene_state+0x7c);sprite_draw_id_uv_offset_at(17,F(title_scene_state,s32,0x7c)*28,246,122,65535,((u32)F(title_scene_state,s16,0x74)<<24)|0xffffff);}}
s32 sjis_word_to_utf8(void*p,s16 a){u32 out; s32 r;memset(&out,0,4);libc_copy_bytes(&out,&a,2);r=sjis_to_utf8(p,3,&out);if(r<=0){libc_printf(D_08947970,r);return 65535;}return 1;}
s32 title_scroll_lock_tick(void){u8 n;if(title_scene_state[0x73]){n=title_scene_state[0x7a]+1;title_scene_state[0x7a]=n;if(n>=12){title_scene_state[0x73]=0;title_scene_state[0x72]=0;title_scene_state[0x7a]=0;return 1;}return 0;}return 1;}