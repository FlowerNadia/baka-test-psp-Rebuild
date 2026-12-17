typedef struct{u8 pad[0x2b0];s16 alpha;u8 q[2];u16 time;u8 active,count;s16 x;u16 fade;} S78;
typedef struct{u8 p[0x40];s32 value;u8 q[3];u8 alpha;s16 x;} Draw78;
extern S78 dialogue_script_state;extern Draw78 dialogue_tile_draw_params;extern u8 dialogue_texture_slots[],dialogue_tile_sizes[],D_00FFFFFF;extern s32 sprite_resource_table[];
s32 msg_is_fast_forward(void);void dialogue_reset_sliding_label(s32);void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);void sprite_draw_id_at(s32,s16,s32,s32,s32);void draw_textured_tile(void*,void*,s32,s32);
void dialogue_draw_sliding_label7(void){u8 skip=msg_is_fast_forward();S78*p=&dialogue_script_state;if(p->active&&p->count){s16 target=462-(u16)(p->count*18+12);s32 step,fade;u16 alpha;
if(skip){p->x=target;fade=255;step=180;}else{fade=16;step=1;}
{ s32 n=p->x-10;p->x=n;if((s16)n<target){s32 t;p->x=target;t=p->time+step;p->time=t;if((u16)t>=181){s32 f=p->fade-fade;p->time=180;p->fade=f;if((u16)f>=255){dialogue_reset_sliding_label(0);return;}}}}
alpha=p->fade*p->alpha/255;sprite_set_active_resource(6);texture_bind_with_offsets((void*)(sprite_resource_table[24]+12),1,1);sprite_draw_id_at(29,p->x,34,65535,(alpha<<24)|(s32)&D_00FFFFFF);texture_bind_with_offsets(dialogue_texture_slots+12,1,1);
{ s16 x=p->x+(((7-p->count)*18)>>1)+6;dialogue_tile_draw_params.value=0x5a0000;dialogue_tile_draw_params.alpha=alpha;dialogue_tile_draw_params.x=x;draw_textured_tile((u8*)&dialogue_tile_draw_params+64,dialogue_tile_sizes+32,0,0);}
}}