typedef struct {u8 p[8];s16 alpha;u8 q[0x284];s16 height,factor;} Effect607;
extern Effect607 D_08B0FEF8;
extern s32 sprite_resource_table[];
void sprite_set_active_resource(s32);void texture_bind_direct(s32,s32,s32);void battle_draw_portrait(s32);void sprite_draw_resized_at(s32,s32,s32,s32,s32,s32);extern u8 D_00FFFFFF;
void battle_draw_portrait_strip(void){Effect607*p=&D_08B0FEF8;if(p->height>0){s32 c=((u16)((p->factor*p->alpha)/255))<<24;c|=(s32)&D_00FFFFFF;sprite_set_active_resource(66);texture_bind_direct(sprite_resource_table[0x420/4]+12,0,0);{s16 y=((((s32)((u32)((40-p->height)>>1)>>31)-p->height+40)>>1)+34);u16 zero=0;sprite_draw_resized_at(364,480,(u16)p->height,zero,(u16)y,c);}}battle_draw_portrait(0);battle_draw_portrait(1);}