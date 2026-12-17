typedef struct {u8 pad[12];s16 alpha;u8 padE[15];u8 index,left,right;s32 offset;} D718;
typedef struct {u8 pad[0x650];u32 a;u8 pad654[0x6c];u32 b;} T718;
typedef struct {s16 x,y;} XY718;
extern D718 setup_scene_state;extern T718 sprite_resource_table;
extern XY718 setup_player_count_frame_xy[];extern u16 setup_player_count_frame_widths[],setup_player_count_frame_heights[];extern u8 D_FFFFFF[];
void render_set_vertex_depth(u16);void solid_rect_begin(u32,u16);void solid_rect_draw_xywh(s32,s32,s32,s32,s32);void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_resized_at(u16,u16,u16,s16,u16,u32);void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,u16,u32);void sprite_draw_id_at(u16,s32,s32,u16,u32);void sprite_draw_id_uv_offset_at(s32,s32,s16,s32,u16,u32);void ui_counter_step_wrap_or_bounce(void*);void setup_draw_help_rows(s32,s32,s32,s32,s32,u32,s32,s32);
void setup_draw_player_count_panel(void){
 s32 color,i,mode,m,x;u16 *a,*b;XY718 *xy;D718 *p;
 if(setup_scene_state.alpha){
 render_set_vertex_depth(5);
 color=(setup_scene_state.alpha*100/255)<<7;
 solid_rect_begin(((color/100)&65535)<<24,65535);
 solid_rect_draw_xywh(0,0,480,272,5);
 color=(setup_scene_state.alpha<<24)|(s32)D_FFFFFF;
 render_set_vertex_depth(5);sprite_set_active_resource(101);texture_bind_with_offsets((void*)(sprite_resource_table.a+12),0,0);
 i=0;a=setup_player_count_frame_widths;b=setup_player_count_frame_heights;xy=setup_player_count_frame_xy;
 do{sprite_draw_resized_at((i+56)&65535,*a,*b,xy->x,xy->y&65535,color);i++;a++;b++;xy++;}while(i<9);
 sprite_draw_horizontal_strip_at(65,126,132,220,65535,color);
 sprite_draw_id_at((setup_scene_state.index+7)&65535,220,136,65535,color);
 sprite_draw_id_at(16,242,142,65535,color);
 ui_counter_step_wrap_or_bounce(&setup_scene_state.offset);
 if(setup_scene_state.index>0){
 mode=28;if(setup_scene_state.left>0)mode=0;
 p=&setup_scene_state;
 m=mode;
 x=(s16)-p->offset;x+=188;
 sprite_draw_id_uv_offset_at(13,m,(s16)x,142,65535,color);
 }
 if(setup_scene_state.index<2){
 mode=28;if(setup_scene_state.right>0)mode=0;
 p=&setup_scene_state;
 m=mode;
 x=(s16)p->offset;x+=278;
 sprite_draw_id_uv_offset_at(14,m,(s16)x,142,65535,color);
 }
 if(setup_scene_state.left>0)setup_scene_state.left--;
 if(setup_scene_state.right>0)setup_scene_state.right--;
 sprite_draw_horizontal_strip_at(53,122,104,228,65535,color);
 render_set_vertex_depth(8);sprite_set_active_resource(108);texture_bind_with_offsets((void*)(sprite_resource_table.b+12),1,1);
 setup_draw_help_rows(124,106,18,18,0,color,0,255);
 }
}