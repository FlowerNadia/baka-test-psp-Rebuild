typedef struct {u8 pad[8];s16 alpha;u8 gap[0x2A6];u8 active,pad2,mode,pad3;f32 scale;s16 x,y;} Ui23;
extern Ui23 D_08B0FEF8;
typedef struct {u8 pad[0x420];u8 *obj;} Res23;
extern Res23 sprite_resource_table;
extern u8 D_00FFFFFF[];
extern void sprite_set_active_resource(s32);
extern void texture_bind_direct(void*,s32,s32);
extern void sprite_draw_centered_scale(s32,s32,s32,s32,u32,f32);
void battle_draw_hit_popup(void) {
s16 pos[2]; f32 scale; u32 alpha,color;
if(D_08B0FEF8.active) {
scale=D_08B0FEF8.scale;
pos[0]=D_08B0FEF8.x; pos[1]=D_08B0FEF8.y;
alpha=255;
if(!(scale<1.6f)) {f32 divisor=0.6f;alpha=(u32)(255.0f-((scale-1.6f)/divisor)*255.0f);}
color=(((u32)(D_08B0FEF8.alpha*alpha)/255)<<24)|(u32)D_00FFFFFF;
sprite_set_active_resource(0x42);
texture_bind_direct(sprite_resource_table.obj+12,0,0);
if(D_08B0FEF8.mode==1) {sprite_draw_centered_scale(0x166,(pos[0]&0xFFFF),(pos[1]&0xFFFF),0xFFFF,color,scale);} else if(D_08B0FEF8.mode==4) { s32 x=pos[0]&0xFFFF; s32 y=pos[1]; sprite_draw_centered_scale(0x167,x,(y&0xFFFF),0xFFFF,color,scale);
sprite_draw_centered_scale(0x16D,x,((y-10)&0xFFFF),0xFFFF,color,scale);
}
}}
