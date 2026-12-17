typedef struct Panel5 {u8 pad[0x134];s32 phase;u8 pad2[0x10];u8 entering,leaving,shown,finished;s8 tick;} Panel5;
extern u8 extras_menu_state[];
extern struct {u8 pad[0x1C0];u8 *obj;} sprite_resource_table;
void sprite_set_active_resource(s32);
void sprite_draw_id_at(s32,s32,s32,u16,s32);
void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,u16,s32);
void texture_bind_with_offsets(void*,s32,s32);
void extras_draw_track_playback_effect(s32 arg0){
Panel5*p=(Panel5*)(extras_menu_state+0x154);
s32 next,offset;
u16 color=65535;
if(p->entering){
p->shown=1;
if(++p->tick>=16){p->tick=0;p->entering=0;}
}else if(p->leaving){
if(++p->tick>=16){p->tick=0;p->leaving=0;p->finished=1;}
}
sprite_set_active_resource(28);
texture_bind_with_offsets(sprite_resource_table.obj+12,0,0);
sprite_draw_id_at(0x51,0x18C,0xA1,color,arg0);
offset=p->phase*40;
if(p->shown)sprite_draw_id_uv_offset_at(0x52,offset,0x19E,0xC3,color,arg0);
else sprite_draw_id_uv_offset_at(0x53,offset,0x19E,0xC3,color,arg0);
if(p->shown)sprite_draw_id_uv_offset_at(0x55,p->phase*24,0x1C0,0xE3,color,arg0);
else sprite_draw_id_at(0x55,0x1C0,0xE3,color,arg0);
if(p->shown)sprite_draw_id_uv_offset_at(0x56,p->phase*28,0x17C,0xC1,color,arg0);
else if(p->finished)sprite_draw_id_uv_offset_at(0x57,p->phase*28,0x17C,0xC1,color,arg0);
}