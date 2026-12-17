extern void dialogue_draw_label(s32,s32,s32,s32);
extern void dialogue_draw_grid(s32,s32,s32,s32,s32,s32);
extern void sprite_set_active_resource(s32);
extern void sprite_draw_tile_at(s32,void*,s16,s16,u16,s32);
extern void sprite_anim_step_counter(s32);
extern void sprite_anim_draw_at(s32,s16,s16,u16,s32);
extern s32 audio_channel_get_current_id(s32);
extern s32 audio_channel_is_playing(s32);
extern void render_set_vertex_depth(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
typedef struct {u8 p[0x18c];u16 id;u8 p2[0x90];u8 slot;u8 p3[0xa39];s16 x,y;} State3;
typedef struct {u16 id,slot,a,b;} Slot3;
extern State3 dialogue_script_state;
extern u32 sprite_resource_table[];
extern u8 D_3001B0[];
s32 backlog_draw_entry(s32 unused,u8 index,s16 x,s16 y,s32 arg){
 s16 oldx,oldy,xx,yy; s32 next,ok=0; Slot3 *p;
 render_set_vertex_depth(7);
 p=(Slot3*)(index*8+(u32)&dialogue_script_state);
 if(*(u16*)((u8*)p+0x910)<0xac3){
 sprite_set_active_resource(6);texture_bind_with_offsets((void*)(sprite_resource_table[24]+12),1,1);
 {s32 active=audio_channel_is_playing(2);xx=x+167;yy=y+177;
 if(active){
 if(dialogue_script_state.id!=65535 && audio_channel_get_current_id(2)==dialogue_script_state.id+*(u16*)((u8*)p+0x910)){
 ok=1;sprite_anim_step_counter(3);sprite_anim_draw_at(3,xx,yy,65535,arg);
 }else goto fallback;
 }else{
 fallback:sprite_draw_tile_at(11,D_3001B0,xx,yy,65535,arg);}}
 }
 dialogue_script_state.slot=*(u16*)((u8*)p+0x912);
 oldx=dialogue_script_state.x;oldy=dialogue_script_state.y;
 dialogue_script_state.x=oldx-6;dialogue_script_state.y=oldy+5;next=(index+1)&255;
 dialogue_draw_label(next,arg,0,0);
 dialogue_script_state.x=oldx;dialogue_script_state.y=oldy;
 dialogue_draw_grid(next,arg,-1,0,1,0);return ok;
}