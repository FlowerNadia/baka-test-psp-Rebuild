extern s32 D_0895B478;extern void savedata_free_buffers(void);extern void savedata_reset_work(void);extern void savedata_alloc_buffers(s32);extern void asset_reset_load_steps(void);
extern void (*scene_api[])(void);extern void (*fade_api[])(void);extern u8 savedata_work[];
extern s32 sprite_resource_table[];extern void sprite_set_active_resource(s32);extern void texture_bind_with_offsets(s32,s32,s32);extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern void(*D_0893C00C[])(s32,s32,s32);
void savedata_finish_load_flow(void){D_0895B478=1;savedata_free_buffers();}
void savedata_init_load_flow(void){volatile u8 saved;u8 status; s32 r;scene_api[9]();savedata_reset_work();savedata_alloc_buffers(0);asset_reset_load_steps();fade_api[7]();saved=1;r=((s32(*)(void))scene_api[18])();status=saved;if(r==9)status=2;savedata_work[0x864]=status;}
void board_sidebar_draw_selection(s32 unused,s16 x,s16 y,s32 z){sprite_set_active_resource(0x37);texture_bind_with_offsets(sprite_resource_table[0x370/4]+12,0,0);sprite_draw_id_at(0x93,x,y,65535,z);}
void board_sidebar_step_by(s32 a,u8 b,s16 c){if(b){D_0893C00C[18](a,c,100);return;}D_0893C00C[19](a,c,0);}