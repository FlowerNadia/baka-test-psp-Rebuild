typedef struct {u8 pad[3];u8 phase;u8 pad4[4];f32 angle;} Effect;
typedef struct {s16 pad,alpha;u8 pad4[4];Effect e;} Obj;
typedef struct {u8 pad[0x370];u8 *texture;} Assets;extern u8 D_00FFFFFF[];extern Assets sprite_resource_table;
typedef struct {u8 pad[12];f32 (*wave)(s32);} API;extern API D_0893C00C;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),board_draw_rotating_picker_quad(s16,s16,u32,f32,f32);
void board_draw_picker_effect(Obj *o){Effect *p=&o->e;f32 wave,half,fade,a,b,af,c;u16 alpha;s16 originalAlpha;s16 x,y;s32 phase,raw;f32 angle;
angle=p->angle+0.1f;p->angle=angle;if(!(angle<6.2831855f))p->angle=((volatile Effect*)p)->angle-6.2831855f;
raw=p->phase+4;phase=raw&255;p->phase=raw;if(phase>=128)p->phase=0;
sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.texture+12,1,1);
x=240;wave=D_0893C00C.wave(p->phase);originalAlpha=o->alpha;af=(f32)originalAlpha;half=wave*0.5f;y=160;fade=af*(1.0f-half);a=p->angle;b=wave*0.1f;alpha=(s32)fade;
board_draw_rotating_picker_quad(x,y,(originalAlpha<<24)|(u32)D_00FFFFFF,a,b);
a=p->angle;c=half*0.3f;board_draw_rotating_picker_quad(x,y,(alpha<<24)|(u32)D_00FFFFFF,a,c);
}