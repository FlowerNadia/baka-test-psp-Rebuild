typedef struct{u8 pad[8];s16 alpha;u8 gap[0x20];s16 factor;} Effect1434;
extern Effect1434 D_08B0FEF8;
extern struct{u8 pad[12];f32(*scale)(u8);} D_0893C00C;
extern s32 sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_direct(s32,s32,s32),sprite_draw_id_at(s32,s32,s32,s32,u32);
void battle_draw_pulsing_emblem(void){u32 a=(u32)(D_0893C00C.scale((u8)D_08B0FEF8.factor)*255.0f);u32 c=((u32)(D_08B0FEF8.alpha*a)/255U)<<24;c|=0xFFFFFF;sprite_set_active_resource(0x42);texture_bind_direct(sprite_resource_table[0x420/4]+12,0,0);sprite_draw_id_at(0x185,0xA6,0xE,0xFFFF,c);}