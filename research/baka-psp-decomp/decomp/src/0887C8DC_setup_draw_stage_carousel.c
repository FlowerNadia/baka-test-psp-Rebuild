typedef struct {s16 x,y;} Pos16;
typedef struct {s32 value,max,min,step;s8 direction;u8 timer,delay,wrap;} Counter;
typedef struct {u8 pad00[0x10];s16 unk10;u8 pad12[0x7F];u8 unk91;u8 pad92[8];s16 unk9A;u8 unk9C,unk9D,unk9E;s8 unk9F;s16 unkA0[5];s16 unkAA;u16 unkAC,unkAE;f32 unkB0,unkB4;u8 padB8[0xE];u16 unkC6;u8 padC8[0x510];Counter unk5D8;u8 pad5EC[0x1C];s16 unk608;} StructB13178;
extern s32 sprite_resource_table[];extern s16 setup_stage_thumbnail_x[];extern Pos16 setup_stage_selection_frame_xy[];extern u16 setup_stage_selection_frame_widths[],setup_stage_selection_frame_heights[];extern StructB13178 setup_scene_state;
extern void sprite_set_active_resource(s32);extern void texture_bind_with_offsets(s32,s32,s32);extern u8 ui_counter_step_wrap_or_bounce(Counter*);extern void sprite_draw_resized_at(u16,u16,u16,s16,u16,u32);extern u8 setup_wrap_stage_index(u8,s8,u8);extern void setup_draw_stage_thumbnail(s16,s16,u8,u8,u32,f32);extern void sprite_draw_id_at(u16,s16,s16,u16,u32);
static __inline u8 step_idx(StructB13178 *s, s8 d, u8 m) { return setup_wrap_stage_index(s->unk91, d, m); }
void setup_draw_stage_carousel(void) {
s16 baseX=setup_scene_state.unk608; s16 y=0x36; u8 alpha=setup_scene_state.unk10;u32 frameColor,c0,color,drawColor;s32 i;u8 idx;
sprite_set_active_resource(0x65);texture_bind_with_offsets(sprite_resource_table[0x65*4]+12,0,0);
frameColor=((alpha*setup_scene_state.unkC6/255)<<24)|0xFFFFFF;
ui_counter_step_wrap_or_bounce(&setup_scene_state.unk5D8);
for(i=0;i<9;i++){s8 v=setup_scene_state.unk5D8.value;s8 ox=(i%3==2)?(v>>2):-(v>>2);s8 oy=(i/3==2)?(v>>2):-(v>>2);s8 ow=(i%3==1)?(v>>1):0;s8 oh=(i/3==1)?(v>>1):0;
sprite_draw_resized_at(i+0x1A,setup_stage_selection_frame_widths[i]+ow,setup_stage_selection_frame_heights[i]+oh,setup_stage_selection_frame_xy[i].x+baseX+ox,setup_stage_selection_frame_xy[i].y+oy,frameColor);
c0=(alpha<<24)|0xFFFFFF;}
drawColor=c0;idx=step_idx(&setup_scene_state,-2,8);
for(i=0;i<5;i++){if(i!=2)setup_draw_stage_thumbnail(setup_stage_thumbnail_x[i]+baseX+setup_scene_state.unkA0[i],y,idx,0,drawColor,0.74f);idx=setup_wrap_stage_index(idx,1,8);}
color=c0;
if(setup_scene_state.unk9C!=0){s16 cx,px;u8 cur,prev;f32 s;
setup_draw_stage_thumbnail(setup_scene_state.unk9A+setup_scene_state.unkAA,y,setup_scene_state.unk9E,0,drawColor,0.74f);
cx=setup_scene_state.unkA0[2]+0xB8;s=setup_scene_state.unkB4;cur=setup_scene_state.unk91;
setup_draw_stage_thumbnail(cx,y,cur,0,drawColor,s);setup_draw_stage_thumbnail(cx,y,cur,1,((alpha*setup_scene_state.unkAC/255)<<24)|0xFFFFFF,s);
px=cx-setup_scene_state.unk9F*110;s=setup_scene_state.unkB0;prev=setup_scene_state.unk9D;
setup_draw_stage_thumbnail(px,y,prev,0,color,s);setup_draw_stage_thumbnail(px,y,prev,1,((alpha*setup_scene_state.unkAE/255)<<24)|0xFFFFFF,s);
}else setup_draw_stage_thumbnail(baseX+0xB8,y,setup_scene_state.unk91,1,drawColor,1.0f);
sprite_set_active_resource(0x65);texture_bind_with_offsets(sprite_resource_table[0x65*4]+12,1,1);sprite_draw_id_at(0x5B,0x22,0x3E,0xFFFF,color);sprite_draw_id_at(0x5C,0x192,0x3E,0xFFFF,color);
}