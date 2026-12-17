typedef struct {u8 pad[0x650];u8 *renderer;} Render79;
typedef struct {u8 pad[0x48];void(*pulse)(s16*,s32,s32);} Ops79;
typedef struct {s16 x,y;} Point79;
typedef struct {u8 pad[0x3c];s16 pulse[4];u8 current;u8 pad45[0x37];s32 timer;} UI79;
extern u8 D_00FFFFFF[];
extern Render79 sprite_resource_table;
extern Ops79 D_0893C00C;
extern Point79 setup_character_cell_positions[3][3];
extern u8 system_save_live[];
extern UI79 setup_scene_state;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(u16,s32,s32,u16,u32);
extern void sprite_draw_horizontal_strip_at(u16,u16,u16,u16,u16,u32);
extern s32 setup_character_is_selected(s32),setup_character_selection_index(s32),blc_entry_has_anim_result(s32),character_unlock_requirements_met(s32,void*);
extern void setup_step_character_animation(s32),setup_draw_animated_character(s32,s16,s16,u32),setup_step_character_sprite_frame(s32),setup_draw_character_sprite(u16,s32,s16,s16,u32),ui_counter_step_wrap_or_bounce(void*);
void setup_draw_character_cell(s32 a,s32 b,s32 mode,s32 id,s32 alpha){
 s32 i=a&255,j=b&255,m=mode&255,k=id&255,opacity=alpha&255;
 u8 on=0;
 s32 x,y;u32 color,overlay,mark;s32 tex,index;s16 bottom,other;
 if(i<3&&j<3&&m<3&&k<9&&opacity){
 color=(opacity<<24)|(u32)D_00FFFFFF;
 sprite_set_active_resource(101);texture_bind_with_offsets(sprite_resource_table.renderer+12,1,1);
 x=setup_character_cell_positions[i][j].x;y=setup_character_cell_positions[i][j].y;
 if(m==0)tex=3;else if(m==1)tex=4;else tex=5;
 sprite_draw_id_at((u16)tex,x,y,65535,color);
 if(setup_character_is_selected(k)){
 setup_step_character_animation(k);
 setup_draw_animated_character(k,(s16)(x-34),(s16)(y-110),color);
 if(blc_entry_has_anim_result(k))on=1;
 }else{
 overlay=0;
 setup_step_character_sprite_frame(k);
 if(character_unlock_requirements_met(k,system_save_live+0x15d8)){
 setup_draw_character_sprite(104,k,(s16)(x+2),(s16)(y-82),color);
 if(m)overlay=((opacity>>1)<<24)|(u32)D_00FFFFFF;
 }else overlay=color;
 if(overlay)setup_draw_character_sprite(105,k,(s16)(x+2),(s16)(y-82),overlay);
 }
 if(m==0){
 sprite_set_active_resource(101);texture_bind_with_offsets(sprite_resource_table.renderer+12,1,1);
 ui_counter_step_wrap_or_bounce(&setup_scene_state.timer);
 sprite_draw_id_at(12,(s16)(x+18),(s16)(y+setup_scene_state.timer-66),65535,color);
 sprite_draw_id_at(2,(s16)x,(s16)(y-36),65535,color);
 }
 if(on){
 sprite_set_active_resource(101);texture_bind_with_offsets(sprite_resource_table.renderer+12,1,1);
 index=(s16)(setup_character_selection_index(k)&255);
 D_0893C00C.pulse(&setup_scene_state.pulse[index],32,255);
 mark=((opacity*setup_scene_state.pulse[index]/255)<<24)|(u32)D_00FFFFFF;
 sprite_draw_horizontal_strip_at(50,(x-8)&65535,(y-14)&65535,48,65535,mark);
 if(k==setup_scene_state.current)sprite_draw_id_at(49,(s16)(x+3),(s16)(y-12),65535,mark);
 else{
 other=(s16)(setup_character_selection_index(k)+45);
 sprite_draw_id_at(45,(s16)(x+7),(s16)(y-12),65535,mark);
 sprite_draw_id_at((u16)other,(s16)(x+38),(s16)(y-12),65535,mark);
 }
 }
 }
}