typedef struct {u8 pad[8];s16 scale;u8 pad2[0x280];s16 alpha;} Data609;
typedef struct {u8 pad[0x420];u8 *resource;} Res609;
extern Data609 D_08B0FEF8;
extern Res609 sprite_resource_table;
extern u8 D_FFFFFF;
extern void sprite_set_active_resource(s32,s32);
extern void texture_bind_direct(void*,s32,s32),sprite_draw_id_at(s32,s32,s32,s32,u32);
extern s32 battle_get_result(void);
void battle_draw_result_banner(void){
 if(D_08B0FEF8.alpha){
 s32 a=((D_08B0FEF8.alpha*D_08B0FEF8.scale/255)&65535)<<24;
 u32 color=a|(u32)&D_FFFFFF; s32 state;
 sprite_set_active_resource(0x42,a);
 texture_bind_direct(sprite_resource_table.resource+12,0,0);
 state=battle_get_result();
 if(state==1){sprite_draw_id_at(0x16A,0x92,0x28,65535,color);sprite_draw_id_at(0x16B,0x100,0x28,65535,color);}
 else if(state==2){sprite_draw_id_at(0x16B,0x92,0x28,65535,color);sprite_draw_id_at(0x16A,0x100,0x28,65535,color);}
 else if(state==3){sprite_draw_id_at(0x176,0xAF,0x28,65535,color);}
 }
}