typedef struct {u8 active,ready; u8 pad2[10];u8 flags;u8 padD[7];s16 a,b,c,d,e,f;} StateBF;
typedef struct {u8 pad[0x4c0];u8 *obj;} TableBF;
extern StateBF board_reaction_state;extern TableBF sprite_resource_table;
void slot_set_rgb_override(s32,s32);void slot_set_depth_override(s32,s32);void sprite_set_active_resource(s32);void render_set_vertex_depth(u16);void texture_bind_with_offsets(void*,s32,s32);
void scene_compute_side_colors(s32,s32*,s32*);void scene_draw_sliding_strip(s32,s32);void scene_draw_slot_portrait(s32);void scene_draw_label_plate(s32,s32);void scene_draw_speaker_label(s32,s32);void scene_draw_dialogue_rows(s32,s32);void scene_draw_black_overlay(s32);void scene_draw_speech_bubble(s32,s32);
void board_dialogue_draw(s32 arg0,s32 arg1){
 s32 x,y;u16 alpha;
 if((arg0&0xff000000)&&board_reaction_state.ready){
 scene_compute_side_colors(arg0,&x,&y);scene_draw_black_overlay(arg1);
 sprite_set_active_resource(0x4c);texture_bind_with_offsets(sprite_resource_table.obj+12,0,0);
 alpha=arg1;render_set_vertex_depth(alpha);
 if(board_reaction_state.c)scene_draw_sliding_strip(0,x);
 if(board_reaction_state.d)scene_draw_sliding_strip(5,y);
 slot_set_depth_override(0,arg1);slot_set_rgb_override(0,x);scene_draw_slot_portrait(0);
 slot_set_depth_override(5,arg1);slot_set_rgb_override(5,y);scene_draw_slot_portrait(5);
 sprite_set_active_resource(0x4c);texture_bind_with_offsets(sprite_resource_table.obj+12,0,0);render_set_vertex_depth(alpha);
 if(board_reaction_state.e)scene_draw_label_plate(0,x);
 if(board_reaction_state.f)scene_draw_label_plate(5,y);
 if(board_reaction_state.a)scene_draw_speech_bubble(0,x);
 if(board_reaction_state.b)scene_draw_speech_bubble(5,y);
 if(board_reaction_state.flags&1)scene_draw_speaker_label(0,x);
 if(board_reaction_state.flags&2)scene_draw_speaker_label(5,y);
 if(board_reaction_state.flags&1)scene_draw_dialogue_rows(0,x);
 if(board_reaction_state.flags&2)scene_draw_dialogue_rows(5,y);
 }
}