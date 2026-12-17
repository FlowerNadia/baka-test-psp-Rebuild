#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern s32 sprite_resource_table,D_FFFFFF;
typedef struct {u8 pad[0x13c];u16 alpha;u8 flag;} Fade;
typedef struct {u8 pad[0x1fc];u16 limit,pad1;u32 frame;} Anim;
typedef struct {u8 pad[3];u8 flag;} Tick;
extern Fade scenario_session;extern Anim dialogue_script_state;extern Tick scenario_modes;
extern void ui_counter_step_wrap_or_bounce(void*),render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32),sprite_draw_tile_at(s32,s32,s16,u16,s32,u32);
void screen_effect_draw_animated_tiles(void){s32 y;s32 i;s32 n;s32 narrowed,z;u32 frame;
if(!scenario_session.flag){n=scenario_session.alpha+16;narrowed=n&65535;scenario_session.alpha=n;if(dialogue_script_state.limit<narrowed)scenario_session.alpha=dialogue_script_state.limit;}
if(!scenario_modes.flag)ui_counter_step_wrap_or_bounce(&dialogue_script_state.frame);
frame=dialogue_script_state.frame;y=0;render_set_vertex_depth(4);sprite_set_active_resource(7);texture_bind_direct((u8*)F(&sprite_resource_table,void*,0x70)+12,1,1);i=0;
do{z=0;sprite_draw_tile_at(0,frame<<6,(s16)y,z,65535,(scenario_session.alpha<<24)|(u32)&D_FFFFFF);y=(y+64)&65535;frame++;if(frame>=4)frame=0;i++;}while(i<10);}