typedef struct{u8 a,b;u16 c;} State;extern State D_0895B9B8;
typedef struct{void(*fn[22])(void);} Table;extern Table scene_api;
extern s32 audio_transition_to_runtime_ids(s32);extern void scenario_draw_edge_sprites(s32,s32);extern s32 resource_get_slice_ptr(s32);
typedef struct{u8 pad[32];s32 v;} Obj;typedef struct{u8 pad[48];Obj*a;u8 pad2[12];Obj*b;} Root;extern Root sprite_resource_table;
void system_menu_reset_screenshot(void){D_0895B9B8.a=0;D_0895B9B8.b=0;D_0895B9B8.c=0;}
s32 system_menu_restore_scene_step(void){scene_api.fn[9]();if(audio_transition_to_runtime_ids(2)==0){scene_api.fn[9]();return 0;}scene_api.fn[8]();return 1;}
void system_menu_draw_screenshot_edges(s32 a,s32 b){if(D_0895B9B8.b)scenario_draw_edge_sprites(a,b);}
void dialog_bind_palette_slice(void){sprite_resource_table.a->v=resource_get_slice_ptr(21);sprite_resource_table.b->v=resource_get_slice_ptr(21);}